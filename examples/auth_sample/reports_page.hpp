#pragma once

#include <drogular/page.hpp>
#include <drogular/render_context.hpp>

#include <string>

class ReportsPage final : public drogular::TemplatePage {
public:
    void onInit(drogular::RenderContext& context) override {
        context.set("pageTitle", std::string{"Reports (permission protected)"});
        if (auto principal = context.principal()) {
            context.set("subject", principal->id().subject);
        }
    }

    std::string templatePath() const override {
        return "reports.html";
    }

    std::string layoutPath() const override {
        return "layouts/main.html";
    }
};