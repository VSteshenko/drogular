#include "demo_authentication_adapter.hpp"

#include <drogular/security/authorization.hpp>

#include <gtest/gtest.h>

#include <optional>
#include <string>
#include <string_view>

namespace {

class DemoRequest final : public drogular::security::AuthenticationRequest {
public:
    explicit DemoRequest(std::optional<std::string> name) : name_(std::move(name)) {}

    std::optional<std::string_view> header(std::string_view) const override {
        return std::nullopt;
    }

    std::optional<std::string_view> sessionValue(std::string_view key) const override {
        if (key == "username" && name_) {
            return std::string_view{*name_};
        }
        // A forged session role must not change authorization decisions.
        if (key == "role") {
            return std::string_view{"admin"};
        }

        return std::nullopt;
    }

private:
    std::optional<std::string> name_;
};

} // namespace

TEST(AuthSampleDemoAuthenticationTests, GuestIsAnonymous) {
    DemoAuthenticationAdapter adapter(std::make_shared<AuthService>());
    auto result = adapter.authenticate(DemoRequest{std::nullopt});
    ASSERT_TRUE(result.has_value());
    EXPECT_FALSE(result.value().has_value());
}

TEST(AuthSampleDemoAuthenticationTests, ValidUserHasNoAdminPrivilegesEvenWithForgedRole) {
    DemoAuthenticationAdapter adapter(std::make_shared<AuthService>());
    auto result = adapter.authenticate(DemoRequest{std::string{"user"}});
    ASSERT_TRUE(result.has_value());
    ASSERT_TRUE(result.value().has_value());

    const auto context = *result.value();
    ASSERT_TRUE(context.principal());
    EXPECT_EQ(context.principal()->id().subject, "user");
    EXPECT_EQ(drogular::security::Authorization::requireRole(context, "admin"),
              drogular::security::AuthorizationDecision::Forbidden);
    EXPECT_EQ(drogular::security::Authorization::requirePermission(context, "reports:read"),
              drogular::security::AuthorizationDecision::Forbidden);
}

TEST(AuthSampleDemoAuthenticationTests, AdminHasRoleAndPermission) {
    DemoAuthenticationAdapter adapter(std::make_shared<AuthService>());
    auto result = adapter.authenticate(DemoRequest{std::string{"admin"}});
    ASSERT_TRUE(result.has_value());
    ASSERT_TRUE(result.value().has_value());

    const auto context = *result.value();
    ASSERT_TRUE(context.principal());
    EXPECT_EQ(context.principal()->id().issuer, "auth-sample");
    EXPECT_EQ(drogular::security::Authorization::requireRole(context, "admin"),
              drogular::security::AuthorizationDecision::Allowed);
    EXPECT_EQ(drogular::security::Authorization::requirePermission(context, "reports:read"),
              drogular::security::AuthorizationDecision::Allowed);
}

TEST(AuthSampleDemoAuthenticationTests, UnknownAccountFailsClosed) {
    DemoAuthenticationAdapter adapter(std::make_shared<AuthService>());
    auto result = adapter.authenticate(DemoRequest{std::string{"other"}});
    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().code,
              drogular::security::AuthenticationErrorCode::InvalidCredentials);
}