#pragma once

#include <drogular/page.hpp>
#include <drogular/render_context.hpp>

#include <string>

// Educational, public comparison page. Real access control is enforced on
// /principal, /staff and /reports by Drogular's server-side route policies.
class AuthorizationPlaygroundPage final : public drogular::TemplatePage {
public:
    void onInit(drogular::RenderContext& context) override {
        context.set("pageTitle", std::string{"Authorization Playground"});
    }

    std::string templatePath() const override {
        return "authorization-playground.html";
    }

    std::string layoutPath() const override {
        return "layouts/main.html";
    }
};