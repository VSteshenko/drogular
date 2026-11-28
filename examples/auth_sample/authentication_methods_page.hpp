#pragma once

#include <drogular/page.hpp>

#include <string>

class AuthenticationMethodsPage final : public drogular::TemplatePage {
public:
    void onInit(drogular::RenderContext& context) override {
        context.set("pageTitle", std::string{"Authentication methods"});
    }

    std::string templatePath() const override {
        return "authentication-methods.html";
    }

    std::string layoutPath() const override {
        return "layouts/main.html";
    }
};