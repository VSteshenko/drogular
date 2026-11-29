# Drogular 0.27 security review

This review covers framework features introduced or extended in 0.27. It is a
**release checklist**, not a claim that the framework alone makes an application
production-secure. Verify application-level protections independently.

## Trust boundaries

| Surface | Framework contract | Responsibility outside this contract |
|---|---|---|
| Recursive static files | Explicit opt-in; resolver restricts paths to the configured root and rejects escape attempts | Do not put secrets under the public root; verify deployment symlink policy and route precedence |
| Health endpoints | Opt-in `/health/live` and `/health/ready`; public JSON omits probe error messages | Restrict network exposure; check names must not contain sensitive data |
| Developer Tools | Inspection publishes aggregate/configuration state without credentials or Principal values | Do not expose inspection endpoints to untrusted clients; `secure*` policies do not cover them |
| Authentication Pipeline | Rejected credentials stop the adapter chain; exceptions fail closed | Adapters must actually validate credentials and must avoid blocking the event loop |
| Session adapter | Session is looked up server-side; arbitrary session roles do not become Principal roles | Cookie security, session rotation/revocation, CSRF defenses, and the session store's trust model |
| HTTP route policies | Opt-in `securePage`, `secureAction` and `secureGet`; anonymous 401, insufficient rights 403 | Apply guards to every sensitive route; static files and raw Drogon handlers need separate protection |
| Async Jobs | Explicit immutable initiator snapshot | Reauthorize protected operations; old identity does not grant durable permission |

## Required regression scenarios

- Anonymous requests to protected routes yield 401; missing permissions from an authenticated Principal yield 403.
- Invalid credentials, malformed adapter results, exceptions, and provider failures cannot fall through to a less strict adapter.
- In a multi-method application, explicit invalid bearer/API key credentials cannot be bypassed by a valid cookie session; ambiguous simultaneous credentials are rejected.
- Reauthentication clears any previously bound Principal before evaluating new credentials, including when a previously authenticated request state is deliberately reused.
- An unverified session cookie cannot create a Principal; session attributes cannot silently elevate permissions.
- Request identity never crosses into a separate request; passing a Principal to a background Job is explicit and preserves only identity, not authorization.
- Static file traversal and symlink escape cases remain covered, as do recursive and nonrecursive mappings.
- Health probes respect timeout/reporting boundaries and do not run synchronously inside inspection.
- Developer Tools show only configuration and aggregate information; sensitive resources remain disabled or independently access-controlled in production.

## Release qualification

Run the full C++20 test suite and the AuthSample browser scenarios on supported
platforms. Review real HTTP request handling, not only helper-level tests.
Additionally verify: cookie flags and CSRF protections for state-changing routes;
session rotation and invalidation; network restrictions for Health and Developer
Tools; nonblocking adapter behavior; policy coverage for raw Drogon handlers,
static files and special routes; whether any custom probe or contributor includes
sensitive data. These are **not** automatically provided by Stage G.

For exact interfaces see [HTTP Authentication Integration](http-authentication-integration.md),
[Health and Readiness](health-readiness.md), and
[Developer Tools Infrastructure](developer-tools-infrastructure.md).
