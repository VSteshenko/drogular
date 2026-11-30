#pragma once

#include <charconv>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

namespace drogular::examples {

struct DemoStartupOptions {
    unsigned short port;
    bool showHelp = false;
};

inline DemoStartupOptions parseDemoOptions(
    int argc,
    const char* const argv[],
    unsigned short defaultPort
) {
    DemoStartupOptions options{defaultPort, false};
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg(argv[i]);
        if (arg == "-h" || arg == "--help") {
            options.showHelp = true;
            continue;
        }
        if (arg != "-p" && arg != "--port") {
            throw std::invalid_argument("Unknown option: " + std::string(arg));
        }
        if (++i >= argc) {
            throw std::invalid_argument("Missing value for " + std::string(arg));
        }
        const std::string_view value(argv[i]);
        unsigned int port = 0;
        const auto result = std::from_chars(value.data(), value.data() + value.size(), port);
        if (result.ec != std::errc{} || result.ptr != value.data() + value.size() ||
            port == 0 || port > 65535) {
            throw std::invalid_argument("Invalid HTTP port: " + std::string(value));
        }
        options.port = static_cast<unsigned short>(port);
    }
    return options;
}

inline void printDemoHelp(
    std::ostream& out,
    std::string_view name,
    unsigned short defaultPort
) {
    out << "Usage: " << name << " [options]\n"
        << "  -p, --port <port>  HTTP port (default: " << defaultPort << ")\n"
        << "  -h, --help         Show this help\n"
        << "Health: GET /health/live and GET /health/ready\n";
}

// Console banner shared by the simple examples. Call immediately before app.run().
inline void printDemoBanner(
    std::ostream& out,
    std::string_view title,
    unsigned short port,
    std::string_view extraPath = {}
) {
    const std::string address = "http://localhost:" + std::to_string(port);
    out << "\n========================================\n"
        << " Drogular " << title << "\n"
        << "========================================\n"
        << " Open in browser:\n   " << address << "/\n";
    if (!extraPath.empty()) {
        out << " Additional page:\n   " << address << extraPath << "\n";
    }
    out << " Health:\n   " << address << "/health/live\n"
        << "   " << address << "/health/ready\n"
        << " Press Ctrl+C to stop the server.\n"
        << "========================================\n" << std::endl;
}

} // namespace drogular::examples