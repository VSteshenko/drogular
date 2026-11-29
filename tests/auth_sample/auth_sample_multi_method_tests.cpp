#include "demo_authentication_adapter.hpp"
#include "demo_api_key_adapter.hpp"
#include "demo_jwt_adapter.hpp"

#include <drogular/security/authorization.hpp>

#include <gtest/gtest.h>

#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace {

class CredentialRequest final : public drogular::security::AuthenticationRequest {
public:
    std::optional<std::string> apiKey;
    std::optional<std::string> authorization;
    std::optional<std::string> sessionUser;

    std::optional<std::string_view> header(std::string_view name) const override {
        if (name == "X-API-Key" && apiKey) {
            return *apiKey;
        }
        if (name == "Authorization" && authorization) {
            return *authorization;
        }

        return std::nullopt;
    }

    std::optional<std::string_view> sessionValue(std::string_view key) const override {
        if (key == "username" && sessionUser) {
            return *sessionUser;
        }

        return std::nullopt;
    }
};

} // namespace

TEST(AuthSampleMultiMethodTests, ApiKeyIsOptionalAndMissingHeaderDoesNotApply) {
    DemoApiKeyAdapter adapter(std::string(40, 'x'));
    CredentialRequest request;
    const auto result = adapter.authenticate(request);
    ASSERT_TRUE(result);
    EXPECT_FALSE(result->has_value());
}

TEST(AuthSampleMultiMethodTests, ApiKeyCreatesLimitedServiceIdentity) {
    const std::string key(48, 'k');
    DemoApiKeyAdapter adapter(key);
    CredentialRequest request;
    request.apiKey = key;
    const auto result = adapter.authenticate(request);
    ASSERT_TRUE(result);
    ASSERT_TRUE(result->has_value());
    const auto& context = **result;
    ASSERT_TRUE(context.principal());
    EXPECT_EQ(context.principal()->id().subject, "demo-service");
    EXPECT_EQ(drogular::security::Authorization::requirePermission(context, "reports:read"),
              drogular::security::AuthorizationDecision::Allowed);
    EXPECT_EQ(drogular::security::Authorization::requireRole(context, "admin"),
              drogular::security::AuthorizationDecision::Forbidden);
}

TEST(AuthSampleMultiMethodTests, InvalidApiKeyFailsClosed) {
    DemoApiKeyAdapter adapter(std::string(48, 'k'));
    CredentialRequest request;
    request.apiKey = std::string(48, 'x');
    auto result = adapter.authenticate(request);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().code,
              drogular::security::AuthenticationErrorCode::InvalidCredentials);
}

TEST(AuthSampleMultiMethodTests, JwtRejectsUnsignedAndMalformedTokens) {
    DemoJwtAdapter adapter(std::make_shared<AuthService>(), std::string(64, 's'));
    CredentialRequest request;
    request.authorization = "Bearer eyJhbGciOiJub25lIn0.e30.";
    auto result = adapter.authenticate(request);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().code,
              drogular::security::AuthenticationErrorCode::InvalidCredentials);
    request.authorization = "Bearer not-a-jwt";
    EXPECT_FALSE(adapter.authenticate(request));
}

TEST(AuthSampleMultiMethodTests, JwtWithoutHeaderDoesNotApply) {
    DemoJwtAdapter adapter(std::make_shared<AuthService>(), std::string(64, 's'));
    auto result = adapter.authenticate(CredentialRequest{});
    ASSERT_TRUE(result);
    EXPECT_FALSE(result->has_value());
}

TEST(AuthSampleMultiMethodTests, InvalidJwtDoesNotFallBackToApiKey) {
    auto pipeline = drogular::security::AuthenticationPipeline{};
    pipeline.add(std::make_shared<DemoJwtAdapter>(
        std::make_shared<AuthService>(), std::string(64, 's')));
    pipeline.add(std::make_shared<DemoApiKeyAdapter>(std::string(48, 'k')));
    CredentialRequest request;
    request.authorization = "Bearer invalid";
    request.apiKey = std::string(48, 'k');
    auto result = pipeline.authenticate(request);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().code,
              drogular::security::AuthenticationErrorCode::InvalidCredentials);
}

TEST(AuthSampleMultiMethodTests, InvalidBearerCannotBeMaskedByValidSession) {
    drogular::security::AuthenticationPipeline pipeline;
    auto users = std::make_shared<AuthService>();
    pipeline.add(std::make_shared<DemoAuthenticationAdapter>(users));
    pipeline.add(std::make_shared<DemoApiKeyAdapter>(std::string(48, 'k')));
    pipeline.add(std::make_shared<DemoJwtAdapter>(users, std::string(64, 's')));

    CredentialRequest request;
    request.sessionUser = "admin";
    request.authorization = "Bearer invalid";
    auto result = pipeline.authenticate(request);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().code,
              drogular::security::AuthenticationErrorCode::InvalidCredentials);
}

TEST(AuthSampleMultiMethodTests, InvalidApiKeyCannotBeMaskedByValidSession) {
    drogular::security::AuthenticationPipeline pipeline;
    pipeline.add(std::make_shared<DemoAuthenticationAdapter>(
        std::make_shared<AuthService>()));
    pipeline.add(std::make_shared<DemoApiKeyAdapter>(std::string(48, 'k')));
    CredentialRequest request;
    request.sessionUser = "admin";
    request.apiKey = std::string(48, 'x');
    auto result = pipeline.authenticate(request);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().code,
              drogular::security::AuthenticationErrorCode::InvalidCredentials);
}

TEST(AuthSampleMultiMethodTests, ValidApiKeyUsesServicePrincipalEvenWithSession) {
    const std::string key(48, 'k');
    drogular::security::AuthenticationPipeline pipeline;
    pipeline.add(std::make_shared<DemoAuthenticationAdapter>(
        std::make_shared<AuthService>()));
    pipeline.add(std::make_shared<DemoApiKeyAdapter>(key));
    CredentialRequest request;
    request.sessionUser = "admin";
    request.apiKey = key;
    auto result = pipeline.authenticate(request);
    ASSERT_TRUE(result);
    ASSERT_TRUE(result->principal());
    EXPECT_EQ(result->principal()->id().subject, "demo-service");
    EXPECT_EQ(drogular::security::Authorization::requireRole(*result, "admin"),
              drogular::security::AuthorizationDecision::Forbidden);
}

TEST(AuthSampleMultiMethodTests, AmbiguousExplicitHeadersAreRejected) {
    drogular::security::AuthenticationPipeline pipeline;
    auto users = std::make_shared<AuthService>();
    pipeline.add(std::make_shared<DemoAuthenticationAdapter>(users));
    pipeline.add(std::make_shared<DemoApiKeyAdapter>(std::string(48, 'k')));
    pipeline.add(std::make_shared<DemoJwtAdapter>(users, std::string(64, 's')));
    CredentialRequest request;
    request.sessionUser = "admin";
    request.apiKey = std::string(48, 'k');
    request.authorization = "Bearer invalid";
    auto result = pipeline.authenticate(request);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().code,
              drogular::security::AuthenticationErrorCode::InvalidCredentials);
}

TEST(AuthSampleMultiMethodTests, ExistingSessionWorksWithoutExplicitHeaders) {
    drogular::security::AuthenticationPipeline pipeline;
    pipeline.add(std::make_shared<DemoAuthenticationAdapter>(
        std::make_shared<AuthService>()));
    CredentialRequest request;
    request.sessionUser = "admin";
    const auto result = pipeline.authenticate(request);
    ASSERT_TRUE(result);
    ASSERT_TRUE(result->principal());
    EXPECT_EQ(result->principal()->id().subject, "admin");
}