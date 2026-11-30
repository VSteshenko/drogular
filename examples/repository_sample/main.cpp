#include "../common/demo_startup.hpp"
#include "create_user_action.hpp"
#include "user_repository.hpp"
#include "users_page.hpp"

#include <drogular/app.hpp>

#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    drogular::examples::DemoStartupOptions startup{8081, false};
    try {
        startup = drogular::examples::parseDemoOptions(argc, argv, 8081);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        drogular::examples::printDemoHelp(std::cerr, "repository_sample", 8081);
        return 1;
    }
    if (startup.showHelp) {
        drogular::examples::printDemoHelp(std::cout, "repository_sample", 8081);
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
        );

    app.templateRoot(
        "examples/repository_sample/templates"
    );

    app.templateCache(false);

    app.services().add<RepositorySampleUserRepository>(
        drogular::ServiceLifetime::Singleton
    );

    app.page<RepositorySampleUsersPage>("/users");

    app.action<RepositorySampleCreateUserAction>("/users/create");

    drogular::examples::printDemoBanner(std::cout, "Repository Sample", startup.port, "");
    app.run(startup.port);

    return 0;
}