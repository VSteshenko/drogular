# Example applications: startup and health endpoints

The examples expose explicit HTTP startup options and opt in to health/readiness endpoints.

| Application | HTTP port | Startup options |
| --- | ---: | --- |
| Todo PWA | 8080 | `--port`, `--help` |
| AuthSample | 8081 | `--port`, `--help` |
| RepositorySample | 8081 | `--port`, `--help` |
| Developer Tools | 8082 | `--port`, `--help` |
| Mini Store | 8083 | `--port`, `--help` |
| PortalDemo | 8083 | Existing `--port`, `--help` |
| JobsDemo | 8084 | Existing `--port`, `--help` |
| System Monitor PWA | 8080 | `--port` plus existing target/SSH options; `--help` |

For example, from the project root:

```sh
./cmake-build-debug/examples/auth_sample/auth_sample --port 8091
curl -i http://127.0.0.1:8091/health/live
curl -i http://127.0.0.1:8091/health/ready
```

Both endpoints are opt-in per app (`App::enableHealthEndpoints()`), public, and return no-store JSON responses. 
Liveness does not execute dependency probes. Readiness reports healthy when no checks are registered; **it does 
not automatically verify databases, queues, remote SSH providers, or external services**. Add critical dependency 
checks with `app.health().add(...)` as required for real deployments. Restrict monitoring endpoints by network 
policy when needed.

System Monitor PWA additionally accepts `SYSTEM_MONITOR_HTTP_PORT`; this is separate from SSH `--ssh-port`. 
CLI options override environment settings. Existing CLI options for PortalDemo and JobsDemo are unchanged.

The `drogular_static_files_http_smoke` test exercises real HTTP routes for flat and recursive static files, 
including root `manifest.webmanifest`, nested `css/site.css`, missing paths, and health endpoints. It is 
not replaced by resolver-only unit tests.

## Startup banner

All eight examples print an HTTP startup banner immediately before starting the server. PortalDemo and JobsDemo retain
their existing banners, including their application-specific links. The other six examples share 
`examples/common/demo_startup.hpp` and print the selected HTTP port, browser URL, liveness and readiness URLs, 
and the Ctrl+C shutdown hint. AuthSample and Developer Tools additionally display a useful application-specific route. 
`--help` and invalid CLI arguments do not print the startup banner.
