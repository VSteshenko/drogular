#include "../common/demo_startup.hpp"
#include "todo_page.hpp"
#include "todo_item_component.hpp"
#include "todo_pagination_component.hpp"
#include "create_todo_action.hpp"
#include "todo_store.hpp"
#include "toggle_todo_action.hpp"
#include "delete_todo_action.hpp"
#include "offline_page.hpp"

#include <drogular/app.hpp>
#include <drogular/static_file_cache_profile.hpp>

#include <drogon/drogon.h>

#include <exception>
#include <iostream>
#include <memory>

int main(int argc, char* argv[]) {
    drogular::examples::DemoStartupOptions startup{8080, false};
    try {
        startup = drogular::examples::parseDemoOptions(argc, argv, 8080);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        drogular::examples::printDemoHelp(std::cerr, "todo_pwa", 8080);
        return 1;
    }
    if (startup.showHelp) {
        drogular::examples::printDemoHelp(std::cout, "todo_pwa", 8080);
        return 0;
    }
    drogular::App app;
    app.enableHealthEndpoints();

    app.templateRoot(
           "examples/todo_pwa/templates"
       )
       .templateCache(false);

    app.staticFiles(
       "/assets",
       "examples/todo_pwa/public"
    )
    .staticFileCacheProfile(
        drogular::StaticFileCacheProfile::Development
    )
    .serviceWorker(
        "examples/todo_pwa/public/service-worker.js"
    )
    .profile(drogular::ApplicationProfile::Development);

    app.services().add<TodoStore>(
        drogular::ServiceLifetime::Singleton
    );

    app.component<TodoItemComponent>();
    app.component<TodoPaginationComponent>();

    app.page<TodoPage>("/");
    app.action<CreateTodoAction>("/todos/create");
    app.action<ToggleTodoAction>("/todos/toggle");
    app.action<DeleteTodoAction>("/todos/delete");
    app.offlinePage<TodoPwaOfflinePage>();

    drogular::examples::printDemoBanner(std::cout, "Todo PWA", startup.port, "");
    app.run(startup.port);
}