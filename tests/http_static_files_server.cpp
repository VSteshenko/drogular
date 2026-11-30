#include <drogular/router.hpp>
#include <drogular/app.hpp>
#include <drogon/drogon.h>

#include <filesystem>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: static_files_server <directory> <port>\n";
        return 2;
    }

    const auto port = static_cast<unsigned short>(std::stoi(argv[2]));
    const std::filesystem::path root(argv[1]);

    drogular::App app;
    app.enableHealthEndpoints();
    drogular::Router router{nullptr};
    router.staticFiles("/assets", root, true);
    router.staticFiles("/flat", root, false);

    drogon::app().addListener("127.0.0.1", port);
    drogon::app().setThreadNum(1);
    drogon::app().run();
}