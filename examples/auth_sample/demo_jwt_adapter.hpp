#pragma once

#include "auth_service.hpp"

#include <drogular/security/authentication_adapter.hpp>
#include <drogular/security/principal_builder.hpp>

#include <json/json.h>
#include <openssl/crypto.h>
#include <openssl/hmac.h>

#include <chrono>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Demonstrates locally-issued HS256 JWTs, NOT OIDC/JWKS/RS256 verification.
// A real provider integration needs pinned algorithms, key rotation and more.
class DemoJwtAdapter final : public drogular::security::AuthenticationAdapter {
public:
    DemoJwtAdapter(std::shared_ptr<const AuthService> users,
                   std::string secret,
                   std::string issuer = "auth-sample",
                   std::string audience = "auth-sample-api")
        : users_(std::move(users)), secret_(std::move(secret)),
          issuer_(std::move(issuer)), audience_(std::move(audience)) {}

    drogular::security::AuthenticationResult authenticate(
        const drogular::security::AuthenticationRequest& request) const override {
        namespace sec = drogular::security;
        auto authorization = request.header("Authorization");
        if (!authorization) {
            return std::optional<sec::SecurityContext>{};
        }
        if (request.header("X-API-Key")) {
            return drogular::Unexpected{sec::AuthenticationError{
                sec::AuthenticationErrorCode::InvalidCredentials}};
        }
        constexpr std::string_view prefix = "Bearer ";
        if (authorization->size() < prefix.size() ||
            authorization->substr(0, prefix.size()) != prefix
        ) {
            return drogular::Unexpected{
                sec::AuthenticationError{
                    sec::AuthenticationErrorCode::InvalidCredentials
                }
            };
        }

        auto token = authorization->substr(prefix.size());
        auto invalid = []() -> sec::AuthenticationResult {
            return drogular::Unexpected{
                sec::AuthenticationError{
                    sec::AuthenticationErrorCode::InvalidCredentials
                }
            };
        };
        if (secret_.size() < 32 || token.size() > 8192) {
            return invalid();
        }

        const auto first = token.find('.');
        if (first == std::string_view::npos) {
            return invalid();
        }

        const auto second = token.find('.', first + 1);
        if (second == std::string_view::npos || token.find('.', second + 1) != std::string_view::npos) {
            return invalid();
        }

        const auto headerPart = token.substr(0, first);
        const auto payloadPart = token.substr(first + 1, second - first - 1);
        const auto signaturePart = token.substr(second + 1);
        const auto headerJson = decodeBase64Url(headerPart);
        const auto payloadJson = decodeBase64Url(payloadPart);
        const auto signature = decodeBase64Url(signaturePart);
        if (!headerJson || !payloadJson || !signature || signature->size() != 32) {
            return invalid();
        }

        Json::Value header, payload;
        if (!parseObject(*headerJson, header) || !parseObject(*payloadJson, payload)) {
            return invalid();
        }
        if (!header.isMember("alg") || !header["alg"].isString() || header["alg"].asString() != "HS256") {
            return invalid();
        }
        if (header.isMember("crit") || header.isMember("b64")) {
            return invalid();
        }

        unsigned int macSize = 0;
        unsigned char mac[EVP_MAX_MD_SIZE] = {};
        if (!HMAC(EVP_sha256(), secret_.data(), static_cast<int>(secret_.size()),
                  reinterpret_cast<const unsigned char*>(token.data()),
                  second, mac, &macSize) || macSize != signature->size() ||
            CRYPTO_memcmp(mac, signature->data(), signature->size()) != 0
        ) {
            return invalid();
        }
        if (!payload.isMember("iss") || !payload["iss"].isString() ||
            payload["iss"].asString() != issuer_ ||
            !payload.isMember("aud") || !payload["aud"].isString() ||
            payload["aud"].asString() != audience_ ||
            !payload.isMember("sub") || !payload["sub"].isString() ||
            payload["sub"].asString().empty() ||
            !payload.isMember("exp") || !payload["exp"].isInt64()
        ) {
            return invalid();
        }

        const auto now = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        if (payload["exp"].asInt64() <= now || payload["exp"].asInt64() > now + 3600) {
            return invalid();
        }
        if (payload.isMember("nbf") && (!payload["nbf"].isInt64() || payload["nbf"].asInt64() > now)) {
            return invalid();
        }
        if (payload.isMember("iat") && (!payload["iat"].isInt64() || payload["iat"].asInt64() > now)) {
            return invalid();
        }
        if (!users_) {
            return invalid();
        }

        const auto user = users_->findUser(payload["sub"].asString());
        if (!user) {
            return invalid();
        }

        auto builder = sec::PrincipalBuilder{}
            .issuer(issuer_).subject(user->username)
            .type(sec::PrincipalType::User).displayName(user->username)
            .role(user->role);
        if (user->role == "admin") {
            builder.claim("permissions", std::vector<std::string>{"reports:read"});
        }

        auto principal = std::move(builder).build();
        if (!principal) {
            return invalid();
        }
        return std::optional<sec::SecurityContext>{
            sec::SecurityContext::forPrincipal(std::move(principal.value()), "jwt-bearer")
        };
    }

private:
    static std::optional<std::string> decodeBase64Url(std::string_view input) {
        if (input.empty() || input.size() > 8192 || input.size() % 4 == 1) {
            return std::nullopt;
        }

        std::string result;
        result.reserve(input.size() * 3 / 4);
        std::uint32_t acc = 0;
        unsigned bits = 0;
        for (char c : input) {
            unsigned value = 0;
            if (c >= 'A' && c <= 'Z') {
                value = c - 'A';
            } else if (c >= 'a' && c <= 'z') {
                value = c - 'a' + 26;
            } else if (c >= '0' && c <= '9') {
                value = c - '0' + 52;
            } else if (c == '-') {
                value = 62;
            } else if (c == '_') {
                value = 63;
            } else {
                return std::nullopt;
            }
            acc = (acc << 6) | value;
            bits += 6;
            if (bits >= 8) {
                bits -= 8;
                result.push_back(static_cast<char>((acc >> bits) & 0xFF));
            }
        }
        if (bits != 0 && (acc & ((1u << bits) - 1u)) != 0) {
            return std::nullopt;
        }

        return result;
    }

    static bool parseObject(const std::string& data, Json::Value& out) {
        Json::CharReaderBuilder builder;
        builder["collectComments"] = false;
        std::string errors;
        std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
        return reader->parse(data.data(), data.data() + data.size(), &out, &errors) && out.isObject();
    }

    std::shared_ptr<const AuthService> users_;
    std::string secret_;
    std::string issuer_;
    std::string audience_;
};