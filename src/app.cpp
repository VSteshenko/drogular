#include <drogular/app.hpp>
#include <drogular/developer_tools_component_registry.hpp>
#include <drogular/developer_tools/diagnostics_page.hpp>
#include <drogular/developer_tools/diagnostics_resources.hpp>
#include <drogular/developer_tools/runtime_diagnostics_contributor.hpp>
#include <drogular/developer_tools/infrastructure_diagnostics_contributor.hpp>
#include <drogular/interactions_resources.hpp>
#include <drogular/localization_resources.hpp>
#include <drogular/job_client_resources.hpp>
#include <drogular/ui_resources.hpp>

#include <drogon/drogon.h>

#include <stdexcept>
#include <thread>

namespace drogular {

App::App() {
    services_.setOptions(&options_);
}

App& App::enableHealthEndpoints() {
    if (healthEndpointsEnabled_) {
        return *this;
    }

    drogon::app().registerHandler(
        "/health/live",
        [](const drogon::HttpRequestPtr&,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
            Json::Value body(Json::objectValue);
            body["status"] = "healthy";
            auto response = drogon::HttpResponse::newHttpJsonResponse(body);
            response->addHeader("Cache-Control", "no-store");
            callback(response);
        }, {drogon::Get});

    auto registry = healthRegistry_;
    drogon::app().registerHandler(
        "/health/ready",
        [registry](const drogon::HttpRequestPtr&,
                   std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
            // Execute dependency probes outside Drogon's event loop.
            std::thread([registry, callback = std::move(callback)]() mutable {
            const auto report = registry->readiness();
            Json::Value body(Json::objectValue);
            body["status"] = healthStatusName(report.status);
            Json::Value checks(Json::arrayValue);
            for (const auto& check : report.checks) {
                Json::Value item(Json::objectValue);
                item["name"] = check.name;
                item["status"] = healthStatusName(check.result.status);
                item["durationMs"] = static_cast<Json::UInt64>(check.duration.count());
                // Intentionally omit internal error messages from public endpoints.
                checks.append(std::move(item));
            }
            body["checks"] = std::move(checks);
            auto response = drogon::HttpResponse::newHttpJsonResponse(body);
            if (report.status != HealthStatus::Healthy) {
                response->setStatusCode(drogon::k503ServiceUnavailable);
            }
            response->addHeader("Cache-Control", "no-store");
            callback(response);
            }).detach();
        }, {drogon::Get});

    healthEndpointsEnabled_ = true;
    return *this;
}

App& App::profile(ApplicationProfile profile) {
    if (developerToolsEnabled_ && profile != ApplicationProfile::Development) {
        throw std::logic_error(
            "Developer Tools are already registered and cannot be disabled by changing the application profile"
        );
    }

    profile_ = profile;

    if (profile_ == ApplicationProfile::Development &&
        developerToolsOverride_.value_or(true)) {
        enableDeveloperTools();
    }

    return *this;
}

App& App::enableDeveloperTools() {
    developerToolsOverride_ = true;

    if (developerToolsEnabled_) {
        return *this;
    }

    enableDiagnosticsPage();
    developerToolsEnabled_ = true;

    return *this;
}

App& App::disableDeveloperTools() {
    if (developerToolsEnabled_ || inspectionEnabled_ || diagnosticsPageEnabled_) {
        throw std::logic_error(
            "Developer Tools are already registered and cannot be disabled"
        );
    }

    developerToolsOverride_ = false;

    return *this;
}

ApplicationInspection App::inspect() const {
    ApplicationInspection result;
    result.routes = router_.routes();

    for (const auto& mapping : options_.staticFiles()) {
        result.routes.push_back({
            mapping.routePrefix,
            RouteKind::StaticFiles,
            "GET",
            mapping.directory.string()
        });
    }

    if (options_.serviceWorkerPath().has_value()) {
        result.routes.push_back({
            "/service-worker.js",
            RouteKind::ServiceWorker,
            "GET",
            options_.serviceWorkerPath()->string()
        });
    }

    if (offlinePageRoute_.has_value()) {
        result.routes.push_back({
            *offlinePageRoute_,
            RouteKind::OfflinePage,
            "GET",
            {}
        });
    }

    for (const auto& tag : services_.components().tags()) {
        result.components.push_back({
            tag
        });
    }

    result.services =
        services_.registrations();

    const auto& componentDiagnostics =
        services_.components().diagnostics().entries();
    result.diagnostics.insert(
        result.diagnostics.end(),
        componentDiagnostics.begin(),
        componentDiagnostics.end()
    );

    if (inspectionEnabled_) {
        result.routes.push_back({
            ApplicationInspectionController::Path,
            RouteKind::Inspection,
            "GET",
            "ApplicationInspectionController"
        });
    }

    if (diagnosticsPageEnabled_) {
        result.routes.push_back({
            DeveloperToolsComponentRegistry::Path,
            RouteKind::Inspection,
            "GET",
            "DeveloperToolsComponentRegistry"
        });
    }

    RuntimeDiagnosticsContributor(
        runtimeDiagnostics_,
        &processMetrics_,
        &processMetricsHistory_)
    .contribute(result);

    InfrastructureDiagnosticsContributor(
        healthEndpointsEnabled_, router_.authenticationConfigured())
    .contribute(result);

    const auto contributors =
        services_.service<DeveloperToolsContributors>();
    if (contributors != nullptr) {
        contributors->contribute(result);
    }

    return result;
}

App& App::enableInspection() {
    if (inspectionEnabled_) {
        return *this;
    }

    if (!services_.hasService(
            std::type_index(typeid(DeveloperToolsContributors))
    )) {
        services_.registerService<DeveloperToolsContributors>(
            std::make_shared<DeveloperToolsContributors>()
        );
    }

    if (!services_.hasService(
            std::type_index(typeid(ApplicationInspectionProvider))
        )) {
        services_.registerService<ApplicationInspectionProvider>(
            std::make_shared<ApplicationInspectionProvider>(
                [this] {
                    return inspect();
                }
            )
        );
    }

    inspectionController_ =
        std::make_shared<ApplicationInspectionController>(&services_);

    auto controller = inspectionController_;
    drogon::app().registerHandler(
        ApplicationInspectionController::Path,
        [controller](
            const drogon::HttpRequestPtr& request,
            std::function<void(const drogon::HttpResponsePtr&)>&& callback
        ) {
            controller->handle(request, std::move(callback));
        },
        {drogon::Get}
    );

    inspectionEnabled_ = true;
    return *this;
}

App& App::interactions() {
    if (interactionsEnabled_) {
        return *this;
    }

    drogon::app().registerHandler(
        std::string(interactions_resources::ScriptPath),
        [this](
            const drogon::HttpRequestPtr&,
            std::function<void(const drogon::HttpResponsePtr&)>&& callback
        ) {
            auto response = drogon::HttpResponse::newHttpResponse();
            response->setContentTypeString("text/javascript; charset=utf-8");
            const auto offlineEnabled =
                options_.offlineReadModelsEnabled() ? "true" : "false";
            response->setBody(
                "globalThis.__drogularOfflineReadModelsEnabled = " +
                std::string(offlineEnabled) + ";\n" +
                std::string(interactions_resources::script())
            );
            callback(response);
        },
        {drogon::Get}
    );

    interactionsEnabled_ = true;
    return *this;
}

App& App::offlineReadModels() {
    options_.setOfflineReadModelsEnabled(true);
    return interactions();
}

App& App::clientLocalization() {
    if (clientLocalizationEnabled_) {
        return *this;
    }

    drogon::app().registerHandler(
        std::string(localization_resources::ScriptPath),
        [](
            const drogon::HttpRequestPtr&,
            std::function<void(const drogon::HttpResponsePtr&)>&& callback
        ) {
            auto response = drogon::HttpResponse::newHttpResponse();
            response->setContentTypeString("text/javascript; charset=utf-8");
            response->setBody(
                std::string(localization_resources::script())
            );
            callback(response);
        },
        {drogon::Get}
    );

    clientLocalizationEnabled_ = true;
    return *this;
}

App& App::jobClient() {
    if (jobClientEnabled_) {
        return *this;
    }

    drogon::app().registerHandler(
        std::string(job_client_resources::ScriptPath),
        [](
            const drogon::HttpRequestPtr&,
            std::function<void(const drogon::HttpResponsePtr&)>&& callback
        ) {
            auto response = drogon::HttpResponse::newHttpResponse();
            response->setContentTypeString("text/javascript; charset=utf-8");
            response->setBody(std::string(job_client_resources::script()));
            response->setExpiredTime(-1);
            response->addHeader("Cache-Control", "no-store");
            callback(response);
        },
        {drogon::Get}
    );

    jobClientEnabled_ = true;
    return *this;
}

App& App::ui() {
    if (uiEnabled_) {
        return *this;
    }

    drogon::app().registerHandler(
        std::string(ui_resources::StylesheetPath),
        [](
            const drogon::HttpRequestPtr&,
            std::function<void(const drogon::HttpResponsePtr&)>&& callback
        ) {
            auto response = drogon::HttpResponse::newHttpResponse();
            response->setContentTypeString("text/css; charset=utf-8");
            response->setBody(
                std::string(ui_resources::stylesheet())
            );
            callback(response);
        },
        {drogon::Get}
    );

    drogon::app().registerHandler(
        std::string(ui_resources::ScriptPath),
        [](
            const drogon::HttpRequestPtr&,
            std::function<void(const drogon::HttpResponsePtr&)>&& callback
        ) {
            auto response = drogon::HttpResponse::newHttpResponse();
            response->setContentTypeString("text/javascript; charset=utf-8");
            response->setBody(
                std::string(ui_resources::script())
            );
            callback(response);
        },
        {drogon::Get}
    );

    uiEnabled_ = true;
    return *this;
}

App& App::enableDiagnosticsPage() {
    if (diagnosticsPageEnabled_) {
        return *this;
    }

    enableInspection();

    auto componentRegistry =
        services_.service<DeveloperToolsComponentRegistry>();
    if (componentRegistry == nullptr) {
        componentRegistry =
            std::make_shared<DeveloperToolsComponentRegistry>();
        services_.registerService<DeveloperToolsComponentRegistry>(
            componentRegistry
        );
    }

    router_.page(
        DiagnosticsPage::Path,
        [] {
            return std::make_shared<DiagnosticsPage>();
        },
        typeid(DiagnosticsPage).name()
    );

    drogon::app().registerHandler(
        DeveloperToolsComponentRegistry::Path,
        [componentRegistry](
            const drogon::HttpRequestPtr&,
            std::function<void(const drogon::HttpResponsePtr&)>&& callback
        ) {
            callback(
                drogon::HttpResponse::newHttpJsonResponse(
                    componentRegistry->toJson()
                )
            );
        },
        {drogon::Get}
    );

    drogon::app().registerHandler(
        std::string(DiagnosticsPage::AssetsPath) + "/diagnostics.css",
        [](
            const drogon::HttpRequestPtr&,
            std::function<void(const drogon::HttpResponsePtr&)>&& callback
        ) {
            auto response = drogon::HttpResponse::newHttpResponse();
            response->setContentTypeString("text/css; charset=utf-8");
            response->setBody(
                std::string(diagnostics_resources::stylesheet())
            );

            callback(response);
        },
        {drogon::Get}
    );

    drogon::app().registerHandler(
        std::string(DiagnosticsPage::AssetsPath) + "/diagnostics.js",
        [](
            const drogon::HttpRequestPtr&,
            std::function<void(const drogon::HttpResponsePtr&)>&& callback
        ) {
            auto response = drogon::HttpResponse::newHttpResponse();
            response->setContentTypeString("text/javascript; charset=utf-8");
            response->setBody(
                std::string(diagnostics_resources::script())
            );

            callback(response);
        },
        {drogon::Get}
    );

    diagnosticsPageEnabled_ = true;
    developerToolsEnabled_ = true;

    return *this;
}

App& App::developerToolsContributor(
    std::shared_ptr<DeveloperToolsContributor> contributor
) {
    auto contributors =
        services_.service<DeveloperToolsContributors>();
    if (contributors == nullptr) {
        contributors = std::make_shared<DeveloperToolsContributors>();
        services_.registerService<DeveloperToolsContributors>(contributors);
    }

    contributors->add(std::move(contributor));

    return *this;
}

App& App::developerToolsComponent(
    std::string name,
    std::string module
) {
    auto registry =
        services_.service<DeveloperToolsComponentRegistry>();
    if (registry == nullptr) {
        registry = std::make_shared<DeveloperToolsComponentRegistry>();
        services_.registerService<DeveloperToolsComponentRegistry>(registry);
    }

    registry->add(std::move(name), std::move(module));

    return *this;
}

App& App::expressionFunction(
    std::string name,
    template_expression::ExpressionFunctionCallback callback
) {
    if (template_expression::builtinFunctionRegistry().findFunction(name) ||
        template_expression::builtinFunctionRegistry().findMethod(name) ||
        !services_.expressionFunctions().registerFunction(
            std::move(name),
            std::move(callback)
        )
    ) {
        throw std::invalid_argument(
            "Expression function name is already registered or registry is frozen"
        );
    }

    return *this;
}

App& App::expressionMethod(
    std::string name,
    template_expression::ExpressionMethodCallback callback
) {
    if (template_expression::builtinFunctionRegistry().findFunction(name) ||
        template_expression::builtinFunctionRegistry().findMethod(name) ||
        !services_.expressionFunctions().registerMethod(
            std::move(name),
            std::move(callback)
        )
    ) {
        throw std::invalid_argument(
            "Expression method name is already registered or registry is frozen"
        );
    }

    return *this;
}

void App::run(unsigned short port) {
    services_.expressionFunctions().freeze();
    for (const auto& mapping : options_.staticFiles()) {
        router_.staticFiles(
            mapping.routePrefix,
            mapping.directory,
            mapping.recursive
        );
    }

    if (options_.serviceWorkerPath().has_value()) {
        router_.serviceWorker(
            *options_.serviceWorkerPath()
        );
    }

    if (offlinePageRoute_.has_value() &&
        offlinePageFactory_) {
        router_.page(
            *offlinePageRoute_,
            offlinePageFactory_,
            "offline-page"
        );
    }

    processMetricsHistory_.start();
    try {
        drogon::app()
            .addListener("0.0.0.0", port)
            .run();
    } catch (...) {
        processMetricsHistory_.stop();
        throw;
    }
    processMetricsHistory_.stop();
}

} // namespace drogular