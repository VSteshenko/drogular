<p align="center">
    <img src="assets/logo.png" width="200" alt="Drogular Logo">
</p>

# Drogular

**Language:** **English** | [Deutsch](README.de.md)

> **Modern C++ application framework for Drogon with server-driven UI, GraphQL, PWA and extensible Developer Tools.**

Build modern web applications in C++ using a unified architecture for components, dependency injection, state management, GraphQL and Developer Tools.

**A cohesive application framework — not a collection of unrelated libraries.**

---

## Why Drogular?

Building modern web applications in C++ often requires combining independent libraries for routing, templates, dependency injection, state management, GraphQL clients and development tooling.

Drogular takes a different approach.

It provides these capabilities as parts of a single application framework with a consistent programming model. Pages, components, services, actions, state management, GraphQL integration and Developer Tools are designed to work together instead of being assembled from unrelated libraries.

---

## Core Principles

- 🧩 Component-based architecture
- ⚡ Server-rendered UI with progressive enhancement where needed
- 💉 Dependency Injection everywhere
- 🔄 Reactive State Management
- 🌐 Native GraphQL integration
- 🌍 Built-in Localization
- 📱 Progressive Web Apps
- 🛠 Developer Tools built on public APIs
- 🔌 Extensible architecture
- 🚀 Built-in project generator and developer CLI

---

## Architecture

```text
Application
    ├── Pages
    ├── Components
    ├── Services
    ├── Actions
    ├── State
    ├── GraphQL
    ├── Localization
    └── Developer Tools
```

Every subsystem follows the same architectural principles, creating a consistent programming model throughout the application.

---

## Developer Tools

Developer Tools are a first-class part of Drogular rather than an external utility.

```text
             Application

                   │
                   ▼
       Application Inspection

                   │
                   ▼
          Inspection JSON API

        ┌──────────┴──────────┐
        ▼                     ▼
 Diagnostics Page      External Tools
```

Developer Tools include:

- Development Profile
- Built-in Diagnostics with aggregate runtime metrics
- Application Inspection
- Extensible Inspection Contributors
- Custom Developer Components
- Public JSON contract for external tools
- IDE-ready architecture

Applications and libraries can contribute their own inspection sections and custom visualizations without modifying Drogular itself.

---

## Reference Application

**PortalDemo** is the reference application for Drogular.

It demonstrates the recommended architecture, including:

- Authentication
- Dependency Injection
- Components
- Reactive State Management
- GraphQL
- Localization
- Developer Tools

Rather than being a collection of isolated examples, PortalDemo shows how these features work together in a complete application.

---

## Examples

| Example | Demonstrates |
|----------|--------------|
| TodoPWA | Components, State Management, Forms & Validation |
| Auth Sample | Sessions, Principal, role/permission policies, optional API Key/JWT, Authorization Playground |
| Developer Tools | Extending the Developer Tools platform |
| Repository Sample | Repository pattern and data access |
| System Monitor PWA | Live server-rendered fragments, PWA behavior, and remote/system hardware monitoring |
| PortalDemo | Complete reference application architecture |
| Mini Store | Localized storefront and staff workflows, cart/checkout, order lifecycle, Interactions, and PWA behavior |
| JobsDemo | Job Registry, progress, resumable pause/requeue, SSE and resource diagnostics |

---

## Quick Start

The fastest way to start a Drogular application is with the CLI:

```bash
drogular new hello_drogular
cd hello_drogular
cmake -S . -B build
cmake --build build
./build/hello_drogular
```

The generated project is pinned to the matching Drogular release and includes a Page, reusable Component, templates, 
public assets, and the recommended startup structure.

The CLI also supports explicit output paths and multiple embedded starters:

```bash
drogular templates
drogular new examples/admin --template minimal
drogular new apps/MyPWA --template pwa
```

`minimal` is the smallest recommended Drogular application. `pwa` is a ready-to-run installable starter with a manifest
, service worker, offline fallback, responsive UI, and short `Tip:` comments that explain the important extension points.

A complete minimal route needs only a Page and `drogular::App`:

```cpp
#include <drogular/app.hpp>
#include <drogular/page.hpp>
#include <drogular/render_context.hpp>

#include <string>

class HomePage final : public drogular::Page
{
public:
    std::string render(drogular::RenderContext&) override
    {
        return "<h1>Hello Drogular</h1>";
    }
};

int main()
{
    drogular::App app;

    app.page<HomePage>("/");
    app.run(8080);

    return 0;
}
```

The [Getting Started](docs/getting-started/README.md) guide adds the required CMake setup, templates, Components, services, dependency injection, CLI workflow, and project organization.

---

## Feature Overview

| Feature | Status |
|----------|:------:|
| Components | ✅ |
| Routing | ✅ |
| Dependency Injection | ✅ |
| State Management | ✅ |
| Forms & Validation | ✅ |
| GraphQL Integration | ✅ |
| Localization | ✅ |
| Progressive Web Apps | ✅ |
| Developer Tools | ✅ |

---

## What's New in 0.27

Drogular 0.27 adds recursive static file registrations; opt-in liveness and
readiness endpoints; immutable Principal and typed claims; request and job
identity context; composable Authentication Adapters, HTTP route policies,
and role/permission authorization; plus health/authentication inspection.
AuthSample demonstrates cookie sessions, optional API Key and HS256 JWT
credentials, and an interactive Authorization Playground. API Key/JWT
adapters are educational examples, not production identity providers.

See [RELEASE_NOTES_0.27.md](RELEASE_NOTES_0.27.md) for highlights, compatibility and security limitations.

## 0.27.1 — Static Files Hotfix

Recursive static mappings now serve both direct children (including root-level
assets) and nested files. Non-recursive mappings are unchanged.
See [release notes](RELEASE_NOTES_0.27.md).

### 0.27.1 Example startup and health

All eight examples support command-line startup (including HTTP port selection) and expose opt-in `/health/live` 
and `/health/ready`. See [Example startup and health](docs/cookbook/examples-cli-health.md). The static files HTTP regression test is retained;
temporary diagnostics have been removed.

Startup banners in the eight examples show the configured HTTP port and browser URL. See [Example startup and health](docs/cookbook/examples-cli-health.md).

---

## Documentation

- 📖 [Getting Started](docs/getting-started/README.md)
- 🍳 [Cookbook](docs/cookbook/README.md)
- 🏗 [Architecture](docs/architecture/README.md)
- 📚 [API Reference](docs/reference/README.md)
- 🧩 [Examples](examples/)
- 🚀 [PortalDemo Reference Application](examples/portal_demo/)
- 🛍 [Mini Store Reference Application](examples/mini_store/)
- ⚙️ [JobsDemo Reference Application](examples/jobs_demo/README.md)
- 🔐 [AuthSample Authentication Methods](docs/cookbook/authentication/auth-sample-multi-method-demo.md)

---

## Roadmap

### 0.28 — Audit & Metrics

Add framework-level observability extension points so applications can integrate Drogular activity with operational, compliance, and monitoring infrastructure.

- Add Audit hooks for security-sensitive and application-defined operations without coupling the framework to a specific audit backend
- Add a Metrics exporter abstraction for exposing framework and application metrics to external monitoring systems

### 0.29 — Windows Platform Support & Cross-Platform Hardening

Extend the supported platform matrix without changing the planned scope of 0.25–0.28.

- Support Windows x64 builds with MSVC and Visual Studio
- Add Windows CI with the complete test suite
- Audit and harden portability across Linux, macOS, and Windows
- Keep MinGW outside the initial 0.29 scope

### 1.0

- Stable Public API
- Production Ready
- Long-term API Compatibility

## Design Philosophy

Drogular is designed around one simple idea:

> **Every subsystem should feel like a natural part of the framework.**

Components, dependency injection, state management, GraphQL integration, localization and Developer Tools all follow the same architectural principles, creating a consistent programming model across the entire application.

The goal of Drogular is not simply to provide more features, but to provide a cohesive framework where those features naturally work together.

### Drogular 0.26 — Process Metrics

The independent `ProcessMetricsProvider` and bounded `ProcessMetricsHistory` supply process CPU, RSS/peak RSS, 
thread count, uptime, and five-minute CPU/RSS charts to Developer Tools via `drogular.process`. JobsDemo can 
allocate 0–2 MiB per job to demonstrate memory behavior. See [Process Metrics](docs/architecture/process-metrics.md).
