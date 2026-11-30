#include "../common/demo_startup.hpp"
#include "home_page.hpp"
#include "system_info_contributor.hpp"

#include <drogular/app.hpp>

#include <memory>
#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    drogular::examples::DemoStartupOptions startup{8082, false};
    try {
        startup = drogular::examples::parseDemoOptions(argc, argv, 8082);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        drogular::examples::printDemoHelp(std::cerr, "developer_tools", 8082);
        return 1;
    }
    if (startup.showHelp) {
        drogular::examples::printDemoHelp(std::cout, "developer_tools", 8082);
        return 0;
    }

    drogular::App app;
    app.enableHealthEndpoints();

    app.profile(drogular::ApplicationProfile::Development)
        .staticFiles(
            "/assets",
            "examples/developer_tools/public"
        )
        .page<DeveloperToolsExamplePage>("/")
        .developerToolsContributor(
            std::make_shared<SystemInfoContributor>()
        )
        .developerToolsComponent(
            "example.system-info",
            "/assets/system-info.js"
        );

    drogular::examples::printDemoBanner(std::cout, "Developer Tools", startup.port, "/__drogular");
    app.run(startup.port);
    return 0;
}
