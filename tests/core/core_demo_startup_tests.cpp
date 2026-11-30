#include "../../examples/common/demo_startup.hpp"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

using drogular::examples::parseDemoOptions;

TEST(DemoStartupTests, DefaultsAndHelp) {
    const char* argv[] = {"demo"};
    const auto options = parseDemoOptions(1, argv, 8081);
    EXPECT_EQ(options.port, 8081);
    EXPECT_FALSE(options.showHelp);

    const char* help[] = {"demo", "--help"};
    EXPECT_TRUE(parseDemoOptions(2, help, 8081).showHelp);
}

TEST(DemoStartupTests, AcceptsShortAndLongPort) {
    const char* shortArgs[] = {"demo", "-p", "8087"};
    EXPECT_EQ(parseDemoOptions(3, shortArgs, 8081).port, 8087);

    const char* longArgs[] = {"demo", "--port", "65535"};
    EXPECT_EQ(parseDemoOptions(3, longArgs, 8081).port, 65535);
}

TEST(DemoStartupTests, RejectsInvalidInput) {
    const char* values[] = {"0", "65536", "-1", "12x", "abc", ""};
    for (const char* value : values) {
        const char* argv[] = {"demo", "--port", value};
        EXPECT_THROW(parseDemoOptions(3, argv, 8081), std::invalid_argument);
    }

    const char* missing[] = {"demo", "--port"};
    EXPECT_THROW(parseDemoOptions(2, missing, 8081), std::invalid_argument);

    const char* unknown[] = {"demo", "--verbose"};
    EXPECT_THROW(parseDemoOptions(2, unknown, 8081), std::invalid_argument);
}

TEST(DemoStartupTests, BannerShowsConfiguredPortAndHealth) {
    std::ostringstream out;
    drogular::examples::printDemoBanner(out, "AuthSample", 8091, "/authentication-methods");
    const auto banner = out.str();
    EXPECT_NE(banner.find("Drogular AuthSample"), std::string::npos);
    EXPECT_NE(banner.find("http://localhost:8091/"), std::string::npos);
    EXPECT_NE(banner.find("http://localhost:8091/authentication-methods"), std::string::npos);
    EXPECT_NE(banner.find("http://localhost:8091/health/live"), std::string::npos);
    EXPECT_NE(banner.find("http://localhost:8091/health/ready"), std::string::npos);
    EXPECT_EQ(banner.find("http://localhost:8081/"), std::string::npos);
}

TEST(DemoStartupTests, BannerOmitsOptionalPageWhenNotConfigured) {
    std::ostringstream out;
    drogular::examples::printDemoBanner(out, "Todo PWA", 8080);
    EXPECT_NE(out.str().find("Drogular Todo PWA"), std::string::npos);
    EXPECT_EQ(out.str().find("Additional page:"), std::string::npos);
}