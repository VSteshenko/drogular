# Drogular 0.27.1 — Hotfix Release Notes

**Version:** 0.27.1

## Fix: root-level static files and handler lifetime

- Fix the lifetime of Drogon HTTP handlers registered for static files by passing owned rvalue callables; this prevents corrupted captured root paths and HTTP 404 responses.
- Restore serving direct children (`index.html`, `favicon.ico`, CSS/JS assets)
  when a static file mapping is registered with `recursive=true`.
- Preserve nested paths in recursive mode and preserve the original behavior
  of non-recursive mappings (`recursive=false`).
- Retain real HTTP regression coverage for root-level and nested assets (GET 200/404 and body checks), plus health endpoints.
- Remove temporary `DG_STATIC_FILES_TRACE` logging and `/__probe/*` routes.
- Add consistent HTTP CLI port/help support across the eight examples and enable opt-in health/live and health/ready endpoints in each.
- No automatic external dependency probes: readiness is healthy when no checks are registered.
- No changes to the authentication, health, or diagnostics public APIs.

# Drogular 0.27.0 — Release Notes

**Version:** 0.27.0

## Highlights

- **Recursive Static Files:** explicit recursive file registration with root-bound path validation; existing nonrecursive registrations remain available.
- **Application Health:** opt-in `/health/live` and `/health/ready`, bounded readiness probing, and sanitized external responses.
- **Identity Model:** immutable `Principal`, typed claims, attributes, and `SecurityContext` shared across request-scoped Page/Action rendering; explicit initiator identity snapshots for Jobs.
- **Authentication:** ordered adapter pipeline, server-verified session adapter, and opt-in HTTP authentication integration. Rejected credentials do not silently fall through to anonymous access.
- **Authorization:** explicit authenticated, role, and permission checks with protected Page/Action/GET registrations and HTTP 401/403 semantics.
- **Developer Tools:** health/readiness and authentication configuration diagnostics without displaying credentials or Principal data.
- **AuthSample:** session-based login, Principal/role/permission routes, optional API Key and HS256 JWT demo adapters, and interactive Authorization Playground.

## Compatibility

Drogular continues to use **C++20**. Authentication, health endpoints, recursive static files, and HTTP authorization 
policies are opt-in. Existing unprotected routes and the legacy session-based AuthSample pages retain their previous
behavior. The generic Authentication Pipeline is ordered; applications combining multiple credential types must enforce 
an explicit precedence policy. AuthSample implements demo-specific precedence so a cookie cannot mask invalid explicit 
API Key or Bearer credentials.

## Security and deployment limitations

**0.27 does not automatically make applications production-secure.** Route policies do not cover raw Drogon handlers, 
static files or special inspection routes. DeveloperTool endpoints require independent network or proxy restrictions. 
Health check names and custom diagnostic contributors must not reveal secrets. Session-backed state-changing routes 
need application-level CSRF protection, secure cookie flags, session expiration/rotation and invalidation. External 
authentication providers must not block the HTTP event loop.

The API Key and JWT examples are **development-only**: they do not supply production key lifecycle management, 
full OIDC/JWKS verification, or OAuth2 Authorization Code + PKCE. The Authorization Playground models expected 
authorization decisions; it does not replace server-side enforcement. Do not expose demo credentials or secrets 
to untrusted clients.

## Documentation

- [0.27 Security Review](docs/architecture/security-review-027.md)
- [Health and Readiness](docs/architecture/health-readiness.md)
- [Principal & Identity](docs/architecture/principal-identity.md)
- [Authentication Adapters](docs/architecture/authentication-adapters.md)
- [HTTP Authentication Integration](docs/architecture/http-authentication-integration.md)
- [AuthSample Multi-Method Demo](docs/cookbook/authentication/auth-sample-multi-method-demo.md)
- [Authorization Playground](docs/cookbook/authentication/auth-sample-authorization-playground.md)

## Release qualification

Before tagging: compile and run the complete test suite on macOS and Ubuntu; exercise session, API Key and JWT flows
(valid, invalid, conflicting); verify 401/403 and protected routes; inspect developer endpoints; review CSRF/cookie 
and deployment protections; confirm the tag points to the tested commit. A successful unit-test run alone is not 
a production security certification.

## Roadmap

- **0.28:** Audit hooks and Metrics Exporter.
- **0.29:** Windows x64/MSVC, Windows CI and cross-platform hardening; MinGW outside initial scope.
