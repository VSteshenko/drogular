#include "authorization_playground_page.hpp"
#include "auth_sample_test_helpers.hpp"

#include <drogular/testing.hpp>

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

TEST(AuthSampleAuthorizationPlaygroundTests, PublicPageExplainsPreviewAndRealPolicies) {
    drogular::ApplicationServices services;
    drogular::ApplicationOptions options;
    configureAuthSampleTestServices(services, options);

    const auto request = drogon::HttpRequest::newHttpRequest();
    const auto result = drogular::test::renderPage<AuthorizationPlaygroundPage>(
        &services, request);

    EXPECT_TRUE(drogular::test::contains(result.html, "Authorization Playground"));
    EXPECT_TRUE(drogular::test::contains(result.html, "Educational preview"));
    EXPECT_TRUE(drogular::test::contains(result.html, "playground-identity"));
    EXPECT_TRUE(drogular::test::contains(result.html, "playground-route"));
    EXPECT_TRUE(drogular::test::contains(result.html, "playground-status"));
    EXPECT_TRUE(drogular::test::contains(result.html, "/assets/authorization-playground.js"));
    EXPECT_TRUE(drogular::test::contains(result.html, "does not authenticate you or grant access"));
}

TEST(AuthSampleAuthorizationPlaygroundTests, ClientScriptIsProvidedAsAStaticAsset) {
    const auto source = std::filesystem::path(DROGULAR_SOURCE_DIR)
        / "examples/auth_sample/public/authorization-playground.js";
    std::ifstream input(source);
    ASSERT_TRUE(input.is_open());
    const std::string js{std::istreambuf_iterator<char>{input},
                         std::istreambuf_iterator<char>{}};
    EXPECT_NE(js.find("function evaluate("), std::string::npos);
    EXPECT_NE(js.find("invalidCredentials"), std::string::npos);
    EXPECT_NE(js.find("textContent"), std::string::npos);
    EXPECT_EQ(js.find("innerHTML"), std::string::npos);
}