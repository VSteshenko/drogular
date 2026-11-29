#pragma once

#include <drogular/security/authentication_adapter.hpp>
#include <drogular/security/principal_builder.hpp>

#include <openssl/crypto.h>
#include <openssl/sha.h>

#include <array>
#include <cstdlib>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Educational demo only. A production key registry needs hashed, revocable,
// scoped keys with rotation, expiry, audit trails and rate limiting.
class DemoApiKeyAdapter final : public drogular::security::AuthenticationAdapter {
public:
    explicit DemoApiKeyAdapter(std::string configuredKey) {
        if (configuredKey.size() >= 32) {
            SHA256(reinterpret_cast<const unsigned char*>(configuredKey.data()),
                   configuredKey.size(), digest_.data());
            enabled_ = true;
        }
    }

    drogular::security::AuthenticationResult authenticate(
        const drogular::security::AuthenticationRequest& request) const override {
        namespace sec = drogular::security;
        auto key = request.header("X-API-Key");
        if (!key) {
            return std::optional<sec::SecurityContext>{};
        }
        // Reject ambiguous explicit credentials rather than selecting whichever
        // adapter happens to be registered first.
        if (request.header("Authorization") || !enabled_ || key->empty()) {
            return drogular::Unexpected{
                sec::AuthenticationError{
                    sec::AuthenticationErrorCode::InvalidCredentials
                }
            };
        }
        std::array<unsigned char, SHA256_DIGEST_LENGTH> received{};
        SHA256(reinterpret_cast<const unsigned char*>(key->data()),
               key->size(), received.data());
        if (CRYPTO_memcmp(received.data(), digest_.data(), digest_.size()) != 0) {
            return drogular::Unexpected{
                sec::AuthenticationError{
                    sec::AuthenticationErrorCode::InvalidCredentials
                }
            };
        }
        auto principal = sec::PrincipalBuilder{}
            .issuer("auth-sample-api-key")
            .subject("demo-service")
            .type(sec::PrincipalType::Service)
            .claim("permissions", std::vector<std::string>{"reports:read"})
            .build();
        if (!principal) {
            return drogular::Unexpected{
                sec::AuthenticationError{
                    sec::AuthenticationErrorCode::InternalError
                }
            };
        }
        return std::optional<sec::SecurityContext>{
            sec::SecurityContext::forPrincipal(std::move(principal.value()), "api-key")
        };
    }

private:
    std::array<unsigned char, SHA256_DIGEST_LENGTH> digest_{};
    bool enabled_ = false;
};