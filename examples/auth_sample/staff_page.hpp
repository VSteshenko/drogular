#pragma once

#include <drogular/page.hpp>
#include <drogular/render_context.hpp>

#include <string>

class StaffPage final : public drogular::TemplatePage {
public:
    void onInit(drogular::RenderContext& context) override {
        context.set("pageTitle", std::string{"Staff (role protected)"});
        if (auto principal = context.principal()) {
            context.set("subject", principal->id().subject);
        }
    }

    std::string templatePath() const override {
        return "staff.html";
    }

    std::string layoutPath() const override {
        return "layouts/main.html";
    }
};