#include <drogular/developer_tools/infrastructure_diagnostics_contributor.hpp>

#include <gtest/gtest.h>

namespace {

const Json::Value* section(const Json::Value& root, const std::string& id) {
    for (const auto& entry : root["sections"]) {
        if (entry["id"].asString() == id) {
            return &entry["data"];
        }
    }
    return nullptr;
}

}

TEST(InfrastructureDiagnosticsTests, DisabledByDefaultAndNoSensitiveData) {
    drogular::ApplicationInspection inspection;
    drogular::InfrastructureDiagnosticsContributor(false, false)
        .contribute(inspection);
    const auto json = drogular::toJson(inspection);
    const auto* health = section(json, "health");
    const auto* auth = section(json, "authentication");

    ASSERT_NE(health, nullptr);
    ASSERT_NE(auth, nullptr);
    EXPECT_FALSE((*health)["enabled"].asBool());
    EXPECT_FALSE(health->isMember("readinessEndpoint"));
    EXPECT_FALSE((*auth)["pipelineConfigured"].asBool());
    EXPECT_FALSE((*auth)["credentialsExposed"].asBool());
    EXPECT_EQ(auth->size(), 2u);
}

TEST(InfrastructureDiagnosticsTests, EnabledReportsOnlyFixedEndpointsAndConfiguration) {
    drogular::ApplicationInspection inspection;
    drogular::InfrastructureDiagnosticsContributor(true, true)
        .contribute(inspection);
    const auto json = drogular::toJson(inspection);
    const auto* health = section(json, "health");
    const auto* auth = section(json, "authentication");

    ASSERT_NE(health, nullptr);
    ASSERT_NE(auth, nullptr);
    EXPECT_TRUE((*health)["enabled"].asBool());
    EXPECT_EQ((*health)["livenessEndpoint"].asString(), "/health/live");
    EXPECT_EQ((*health)["readinessEndpoint"].asString(), "/health/ready");
    EXPECT_TRUE((*auth)["pipelineConfigured"].asBool());
    EXPECT_FALSE(auth->isMember("principal"));
    EXPECT_FALSE(auth->isMember("credentials"));
}