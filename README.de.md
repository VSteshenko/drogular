<p align="center">
    <img src="assets/logo.png" width="200" alt="Drogular-Logo">
</p>

# Drogular

**Sprache:** [English](README.md) | **Deutsch**

> **Modernes C++-Anwendungsframework auf Basis von Drogon mit servergesteuerter Benutzeroberfläche, GraphQL, PWA und erweiterbaren Entwicklerwerkzeugen.**

Mit Drogular lassen sich moderne Webanwendungen in C++ entwickeln – auf Grundlage einer einheitlichen Architektur für Komponenten, Dependency Injection, Zustandsverwaltung, GraphQL und Entwicklerwerkzeuge.

**Ein zusammenhängendes Anwendungsframework – keine Sammlung voneinander unabhängiger Bibliotheken.**

---

## Warum Drogular?

Für moderne Webanwendungen in C++ müssen häufig separate Bibliotheken für Routing, Templates, Dependency Injection, Zustandsverwaltung, GraphQL-Clients und Entwicklungswerkzeuge kombiniert werden.

Drogular verfolgt einen anderen Ansatz.

Diese Funktionen sind Bestandteile eines einheitlichen Anwendungsframeworks mit einem konsistenten Programmiermodell. Seiten, Komponenten, Dienste, Aktionen, Zustandsverwaltung, GraphQL-Integration und Entwicklerwerkzeuge sind darauf ausgelegt, zusammenzuarbeiten, statt aus unabhängigen Bibliotheken zusammengesetzt zu werden.

---

## Grundprinzipien

- 🧩 Komponentenbasierte Architektur
- ⚡ Serverseitig gerenderte Benutzeroberfläche mit gezielter progressiver Erweiterung
- 💉 Durchgängige Dependency Injection
- 🔄 Reaktive Zustandsverwaltung
- 🌐 Native GraphQL-Integration
- 🌍 Integrierte Lokalisierung
- 📱 Progressive Web Apps
- 🛠 Entwicklerwerkzeuge auf Basis öffentlicher APIs
- 🔌 Erweiterbare Architektur
- 🚀 Integrierter Projektgenerator und Entwickler-CLI

---

## Architektur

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

Alle Teilsysteme folgen denselben Architekturprinzipien und ermöglichen so ein konsistentes Programmiermodell innerhalb der gesamten Anwendung.

---

## Entwicklerwerkzeuge

Die Entwicklerwerkzeuge sind ein fester Bestandteil von Drogular und kein externes Hilfsprogramm.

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

Die Entwicklerwerkzeuge umfassen:

- Entwicklungsprofil
- Integrierte Diagnosefunktionen mit aggregierten Laufzeitmetriken
- Anwendungsinspektion
- Erweiterbare Inspektionsbeiträge
- Benutzerdefinierte Entwicklerkomponenten
- Öffentliche JSON-Schnittstelle für externe Werkzeuge
- Für IDE-Integration ausgelegte Architektur

Anwendungen und Bibliotheken können eigene Inspektionsbereiche und Visualisierungen beisteuern, ohne Drogular selbst verändern zu müssen.

---

## Referenzanwendung

**PortalDemo** ist die Referenzanwendung von Drogular.

Sie demonstriert die empfohlene Architektur, einschließlich:

- Authentifizierung
- Dependency Injection
- Komponenten
- Reaktiver Zustandsverwaltung
- GraphQL
- Lokalisierung
- Entwicklerwerkzeugen

PortalDemo ist keine Sammlung isolierter Beispiele, sondern zeigt, wie diese Funktionen in einer vollständigen Anwendung zusammenspielen.

---

## Beispiele

| Beispiel | Demonstrierte Funktionen |
|----------|--------------------------|
| TodoPWA | Komponenten, Zustandsverwaltung, Formulare und Validierung |
| Auth Sample | Sessions, Principal, Rollen/Berechtigungen, optionale API-Schlüssel/JWTs und Authorization Playground |
| Developer Tools | Erweiterung der Entwicklerwerkzeug-Plattform |
| Repository Sample | Repository-Muster und Datenzugriff |
| System Monitor PWA | Serverseitig gerenderte Live-Fragmente, PWA-Verhalten und Fernüberwachung von System und Hardware |
| PortalDemo | Vollständige Architektur einer Referenzanwendung |
| Mini Store | Lokalisierter Storefront- und Staff-Workflow, Warenkorb/Checkout, Bestelllebenszyklus, Interactions und PWA-Verhalten |
| JobsDemo | Job Registry, Fortschritt, fortsetzbare Pause, SSE und Ressourcendiagnostik |

---

## Schnellstart

Am schnellsten erstellen Sie eine Drogular-Anwendung mit der CLI:

```bash
drogular new hello_drogular
cd hello_drogular
cmake -S . -B build
cmake --build build
./build/hello_drogular
```

Das generierte Projekt ist auf die passende Drogular-Version abgestimmt und enthält eine Page, eine wiederverwendbare Component, Templates, öffentliche Assets und die empfohlene Startstruktur.

Die CLI unterstützt außerdem explizite Ausgabepfade und mehrere integrierte Projektvorlagen:

```bash
drogular templates
drogular new examples/admin --template minimal
drogular new apps/MyPWA --template pwa
```

`minimal` ist die kleinste empfohlene Drogular-Anwendung. `pwa` ist eine direkt ausführbare, installierbare Projektvorlage mit Manifest, Service Worker, Offline-Fallback, responsiver Benutzeroberfläche und kurzen `Tip:`-Kommentaren zu wichtigen Erweiterungspunkten.

Für eine minimale Route genügen eine Page und `drogular::App`:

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

Die Anleitung [Getting Started](docs/getting-started/README.md) erläutert die erforderliche CMake-Konfiguration, Templates, Components, Dienste, Dependency Injection, den CLI-Workflow und die Projektorganisation.

---

## Funktionsübersicht

| Funktion | Status |
|----------|:------:|
| Komponenten | ✅ |
| Routing | ✅ |
| Dependency Injection | ✅ |
| Zustandsverwaltung | ✅ |
| Formulare und Validierung | ✅ |
| GraphQL-Integration | ✅ |
| Lokalisierung | ✅ |
| Progressive Web Apps | ✅ |
| Entwicklerwerkzeuge | ✅ |

---

## Neu in Version 0.27

Drogular 0.27 ergänzt rekursive statische Dateiregistrierungen, optionale
Liveness-/Readiness-Endpunkte, unveränderliche Principal-Identitäten,
typisierte Claims, einen Identitätskontext für Requests und Jobs sowie
Authentication Adapter, HTTP-Zugriffsrichtlinien und Rollen-/Berechtigungsprüfungen.
Die Entwicklerwerkzeuge zeigen Health- und Authentifizierungskonfigurationen.
AuthSample demonstriert Sessions, optionale API-Schlüssel und HS256-JWTs
sowie einen interaktiven Authorization Playground. API-Key- und JWT-Adapter
sind Lernbeispiele und keine produktionsreifen Identity Provider.

Weitere Hinweise zu Kompatibilität und Sicherheit stehen in [RELEASE_NOTES_0.27.md](RELEASE_NOTES_0.27.md).

## 0.27.1 — Hotfix für statische Dateien

Rekursive Zuordnungen liefern wieder sowohl direkt enthaltene Dateien
(einschließlich Dateien im Stammverzeichnis) als auch verschachtelte Dateien aus.
Nicht rekursive Zuordnungen bleiben unverändert.
Siehe [Release Notes](RELEASE_NOTES_0.27.md).

### 0.27.1 Beispielstart und Health

Alle acht Beispiele bieten Kommandozeilenoptionen (einschließlich HTTP-Port) sowie `/health/live` und `/health/ready`. 
Siehe [Startoptionen und Health](docs/cookbook/examples-cli-health.md). Der HTTP-Regressionstest für statische Dateien 
bleibt erhalten; temporäre Diagnostik wurde entfernt.

Startbanner in allen acht Beispielen zeigen den konfigurierten HTTP-Port und die Browser-URL. 
Siehe [Startoptionen und Health](docs/cookbook/examples-cli-health.md).

---

## Dokumentation

- 📖 [Getting Started](docs/getting-started/README.md)
- 🍳 [Cookbook](docs/cookbook/README.md)
- 🏗 [Architecture](docs/architecture/README.md)
- 📚 [API Reference](docs/reference/README.md)
- 🧩 [Examples](examples/)
- 🚀 [PortalDemo – Referenzanwendung](examples/portal_demo/)
- 🛍 [Mini Store – Referenzanwendung](examples/mini_store/)
- ⚙️ [JobsDemo – Referenzanwendung](examples/jobs_demo/README.md)
- 🔐 [AuthSample – Authentifizierungsmethoden](docs/cookbook/authentication/auth-sample-multi-method-demo.md)

---

## Roadmap

### 0.28 — Audit und Metriken

Framework-weite Erweiterungspunkte für Observability einführen, damit Anwendungen Drogular-Aktivitäten mit Betriebs-, Compliance- und Monitoring-Infrastrukturen verbinden können.

- Audit-Hooks für sicherheitsrelevante und anwendungsspezifische Vorgänge hinzufügen, ohne das Framework an ein bestimmtes Audit-Backend zu koppeln
- Eine Metrics-Exporter-Abstraktion bereitstellen, um Framework- und Anwendungsmetriken an externe Monitoringsysteme zu übergeben

### 0.29 — Windows-Unterstützung und plattformübergreifende Stabilisierung

Die unterstützten Plattformen erweitern, ohne den geplanten Umfang von 0.25–0.28 zu verändern.

- Windows-x64-Builds mit MSVC und Visual Studio unterstützen
- Windows-CI mit vollständiger Testsuite hinzufügen
- Die Portabilität zwischen Linux, macOS und Windows prüfen und verbessern
- MinGW zunächst außerhalb des Umfangs von 0.29 belassen

### 1.0

- Stabile öffentliche API
- Produktionsreife
- Langfristige API-Kompatibilität

---

## Designphilosophie

Drogular basiert auf einer einfachen Idee:

> **Jedes Teilsystem soll sich wie ein natürlicher Bestandteil des Frameworks anfühlen.**

Komponenten, Dependency Injection, Zustandsverwaltung, GraphQL-Integration, Lokalisierung und Entwicklerwerkzeuge folgen denselben Architekturprinzipien und schaffen ein konsistentes Programmiermodell für die gesamte Anwendung.

Das Ziel von Drogular besteht nicht nur darin, mehr Funktionen bereitzustellen, sondern ein zusammenhängendes Framework zu schaffen, in dem diese Funktionen selbstverständlich zusammenspielen.
