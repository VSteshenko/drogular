#include "admin_page.hpp"
#include "auth_service.hpp"
#include "home_page.hpp"
#include "dashboard_page.hpp"
#include "demo_authentication_adapter.hpp"
#include "principal_page.hpp"
#include "staff_page.hpp"
#include "reports_page.hpp"
#include "login_action.hpp"
#include "login_page.hpp"
#include "logout_action.hpp"

#include <drogular/app.hpp>
#include <drogular/security/http_security_policy.hpp>

#include <memory>

#include <drogon/drogon.h>

int main()
{
    drogular::App app;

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
    app.authenticationPipeline(authPipeline);

    app.templateRoot("examples/auth_sample/templates")
        .templateCache(false);

    app.page<HomePage>("/");
    app.page<LoginPage>("/login");
    app.page<DashboardPage>("/dashboard");
    app.page<AdminPage>("/admin"); // Legacy session-based example

    using drogular::security::HttpSecurityPolicy;
    app.securePage<PrincipalPage>("/principal", HttpSecurityPolicy::authenticated());
    app.securePage<StaffPage>("/staff", HttpSecurityPolicy::role("admin"));
    app.securePage<ReportsPage>("/reports", HttpSecurityPolicy::permission("reports:read"));

    app.action<LoginAction>("/login");
    app.action<LogoutAction>("/logout");

    app.run(8081);

    return 0;
}