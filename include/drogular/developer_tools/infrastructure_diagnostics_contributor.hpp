#pragma once

#include <drogular/developer_tools/application_inspection.hpp>

namespace drogular {

/**
 * Read-only configuration summary. Never serializes credentials or identities.
 * Readiness itself is queried asynchronously through /health/ready by the UI,
 * rather than running dependency checks inside the inspection HTTP callback.
 */
class InfrastructureDiagnosticsContributor final : public DeveloperToolsContributor {
public:
    InfrastructureDiagnosticsContributor(bool healthEnabled,
                                         bool authenticationConfigured) noexcept
        : healthEnabled_(healthEnabled),
          authenticationConfigured_(authenticationConfigured) {}

    void contribute(ApplicationInspection& inspection) const override {
        Json::Value health(Json::objectValue);
        health["enabled"] = healthEnabled_;
        if (healthEnabled_) {
            health["livenessEndpoint"] = "/health/live";
            health["readinessEndpoint"] = "/health/ready";
        }
        inspection.addSection({
            "health",
            "Health",
            "drogular.health",
            std::move(health)
        });

        Json::Value authentication(Json::objectValue);
        authentication["pipelineConfigured"] = authenticationConfigured_;
        authentication["credentialsExposed"] = false;
        inspection.addSection({
            "authentication",
            "Authentication",
            "drogular.authentication",
            std::move(authentication)
        });
    }

private:
    bool healthEnabled_;
    bool authenticationConfigured_;
};

} // namespace drogular