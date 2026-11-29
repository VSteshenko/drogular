# AuthSample Authorization Playground

The optional AuthSample walkthrough at `/authorization-playground` demonstrates
how **authentication methods** and **authorization policies** are separate. It
extends the session, API Key and JWT examples without changing Drogular Core.

## Run the sample

Build `auth_sample`, launch it on port 8081, and open
`http://localhost:8081/authorization-playground`. The page is intentionally
public and does not ask for or collect credentials. Optional API Key and JWT
authentication still require the environment variables and commands described
in [Multi-Method Authentication](auth-sample-multi-method-demo.md).

Choose a fixed demonstration identity and a protected route:

| Demo identity | `/principal` | `/staff` | `/reports` |
| --- | --- | --- | --- |
| Anonymous | 401 | 401 | 401 |
| Session user | 200 | 403 | 403 |
| Session admin | 200 | 200 | 200 |
| API Key service | 200 | 403 | 200 |
| JWT user | 200 | 403 | 403 |
| JWT admin | 200 | 200 | 200 |

The `Invalid credentials` switch previews authentication rejection with HTTP
401 for any authenticated profile; it does **not** make a request or alter the
current browser session. These expectations mirror the **demo-only** trusted
identity directory and the route policies configured in `main.cpp`:
`authenticated()`, `role("admin")`, and `permission("reports:read")`.

## Browser preview vs. server enforcement

The browser calculates its preview from fixed, non-secret profile data in
`public/authorization-playground.js`. **It is not a security boundary.** It
cannot create a session, mint a JWT, grant a permission, or override the
server. The "Open the real protected route" link uses only the credentials
actually present in the browser's request (normally the current session).
Use the curl instructions at `/authentication-methods` to exercise API Key or
JWT authentication. Never paste secrets into the playground UI.

Real authentication still runs through `AuthenticationPipeline`; the resulting
immutable `Principal` and `SecurityContext` are evaluated by server-side
`HttpSecurityPolicy`. For requests with rejected credentials, there is no
fallback to another adapter. The demo API Key service gets only
`reports:read`, whereas the admin user has the `admin` role and
`reports:read`. Roles and permissions are obtained from trusted demo
configuration, not from arbitrary cookie or token claims.

## Regression checks

The C++ test `AuthSampleAuthorizationPlaygroundTests` verifies the rendered
page and asset reference. The standalone Node.js check exercises the browser
preview model and is run from the repository root with:

```bash
node examples/auth_sample/scripts/test_authorization_playground.js
```

This educational comparison does not replace real HTTP integration tests or
make the sample appropriate for production authentication without additional
hardening such as CSRF mitigation, key rotation and session invalidation.
