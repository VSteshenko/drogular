#pragma once

#include "auth_service.hpp"

#include <drogular/security/authentication_adapter.hpp>
#include <drogular/security/principal_builder.hpp>

#include <memory>
#include <string>
#include <vector>

// Demo-only identity provider. The HTTP facade has already resolved the
// server-side session; roles/permissions are looked up in trusted user data,
// never read from session "role" or arbitrary client-controlled values.
class DemoAuthenticationAdapter final : public drogular::security::AuthenticationAdapter {
public:
    explicit DemoAuthenticationAdapter(std::shared_ptr<const AuthService> users)
        : users_(std::move(users)) {}

    drogular::security::AuthenticationResult authenticate(
        const drogular::security::AuthenticationRequest& request) const override
    {
        namespace sec = drogular::security;
        // Explicit API credentials take precedence over a browser session.
        // Otherwise an existing cookie could mask an invalid bearer token/key.
        if (request.header("Authorization") || request.header("X-API-Key")) {
            return std::optional<sec::SecurityContext>{};
        }
        const auto subject = request.sessionValue("username");
        if (!subject) {
            return std::optional<sec::SecurityContext>{};
        }
        if (subject->empty() || !users_) {
            return drogular::Unexpected{sec::AuthenticationError{
                sec::AuthenticationErrorCode::InvalidCredentials}};
        }
        const auto user = users_->findUser(std::string(*subject));
        if (!user) {
            return drogular::Unexpected{sec::AuthenticationError{
                sec::AuthenticationErrorCode::InvalidCredentials}};
        }
        auto builder = sec::PrincipalBuilder{}
            .issuer("auth-sample")
            .subject(user->username)
            .type(sec::PrincipalType::User)
            .displayName(user->username)
            .role(user->role);
        if (user->role == "admin") {
            builder.claim("permissions", std::vector<std::string>{"reports:read"});
        }
        auto principal = std::move(builder).build();
        if (!principal) {
            return drogular::Unexpected{sec::AuthenticationError{
                sec::AuthenticationErrorCode::InternalError}};
        }
        return std::optional<sec::SecurityContext>{
            sec::SecurityContext::forPrincipal(std::move(principal.value()),
                                                std::string{"session"})};
    }

private:
    std::shared_ptr<const AuthService> users_;
};