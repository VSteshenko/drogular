#include "../common/demo_startup.hpp"
#include "admin_page.hpp"
#include "authentication_methods_page.hpp"
#include "authorization_playground_page.hpp"
#include "auth_service.hpp"
#include "home_page.hpp"
#include "dashboard_page.hpp"
#include "demo_authentication_adapter.hpp"
#include "demo_api_key_adapter.hpp"
#include "demo_jwt_adapter.hpp"
#include "principal_page.hpp"
#include "staff_page.hpp"
#include "reports_page.hpp"
#include "login_action.hpp"
#include "login_page.hpp"
#include "logout_action.hpp"

#include <drogular/app.hpp>
#include <drogular/security/http_security_policy.hpp>

#include <memory>
#include <cstdlib>
#include <string>
#include <exception>
#include <iostream>

#include <drogon/drogon.h>

int main(int argc, char* argv[]) {
    drogular::examples::DemoStartupOptions startup{8081, false};
    try {
        startup = drogular::examples::parseDemoOptions(argc, argv, 8081);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        drogular::examples::printDemoHelp(std::cerr, "auth_sample", 8081);
        return 1;
    }
    if (startup.showHelp) {
        drogular::examples::printDemoHelp(std::cout, "auth_sample", 8081);
        return 0;
    }

    drogular::App app;
    app.enableHealthEndpoints();

    app.staticFiles(
        "/assets",
        "examples/auth_sample/public"
    )
    .staticFileCacheProfile(
        drogular::StaticFileCacheProfile::Development
    )
    .profile(drogular::ApplicationProfile::Development);

    app.services().add<AuthService>(
        drogular::ServiceLifetime::Singleton
    );

    app.services().add<drogular::SessionStore>(
        drogular::ServiceLifetime::Singleton
    );

    // Explicit, opt-in security pipeline. DemoAuthenticationAdapter gets roles
    // from AuthService's trusted demo accounts, not from session role strings.
    auto authPipeline = std::make_shared<drogular::security::AuthenticationPipeline>();
    authPipeline->add(std::make_shared<DemoAuthenticationAdapter>(
        std::make_shared<AuthService>()));
    // These optional methods are enabled only when configured via environment.
    // Never ship working keys or signing secrets in a public demo.
    if (const char* key = std::getenv("DG_AUTH_SAMPLE_API_KEY")) {
        authPipeline->add(std::make_shared<DemoApiKeyAdapter>(std::string{key}));
    }
    if (const char* secret = std::getenv("DG_AUTH_SAMPLE_JWT_SECRET")) {
        authPipeline->add(std::make_shared<DemoJwtAdapter>(
            std::make_shared<AuthService>(), std::string{secret}));
    }
    app.authenticationPipeline(authPipeline);

    app.templateRoot("examples/auth_sample/templates")
        .templateCache(false);

    app.page<HomePage>("/");
    app.page<AuthenticationMethodsPage>("/authentication-methods");
    app.page<AuthorizationPlaygroundPage>("/authorization-playground");
    app.page<LoginPage>("/login");
    app.page<DashboardPage>("/dashboard");
    app.page<AdminPage>("/admin"); // Legacy session-based example

    using drogular::security::HttpSecurityPolicy;
    app.securePage<PrincipalPage>("/principal", HttpSecurityPolicy::authenticated());
    app.securePage<StaffPage>("/staff", HttpSecurityPolicy::role("admin"));
    app.securePage<ReportsPage>("/reports", HttpSecurityPolicy::permission("reports:read"));

    app.action<LoginAction>("/login");
    app.action<LogoutAction>("/logout");

    drogular::examples::printDemoBanner(std::cout, "AuthSample", startup.port, "/authentication-methods");
    app.run(startup.port);

    return 0;
}