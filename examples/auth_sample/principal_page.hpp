#pragma once

#include <drogular/page.hpp>
#include <drogular/render_context.hpp>

#include <string>

// The router enforces HTTP policies before calling onInit(). The same
// immutable Principal is available to the page via RenderContext.
class PrincipalPage final : public drogular::TemplatePage {
public:
    void onInit(drogular::RenderContext& context) override {
        context.set("pageTitle", std::string{"Principal"});
        const auto principal = context.principal();
        if (!principal) {
            return;
        }
        context.set("subject", principal->id().subject);
        context.set("issuer", principal->id().issuer);
        context.set("isAdmin", principal->hasRole("admin"));
        context.set("canReadReports", principal->claims()
            .get<std::vector<std::string>>("permissions")
            .has_value());
    }

    std::string templatePath() const override {
        return "principal.html";
    }

    std::string layoutPath() const override {
        return "layouts/main.html";
    }
};