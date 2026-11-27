# Developer Tools: Health and Authentication

The built-in inspection endpoint (`GET /__drogular/inspection`) includes
`health` (`drogular.health`) and `authentication` (`drogular.authentication`)
sections. These are configuration-only snapshots: health endpoints enabled,
fixed endpoint paths, and whether an authentication pipeline was configured.
The inspection endpoint never invokes dependency probes or authentication
adapters, and never includes credentials, Principal, roles, claims, sessions,
or provider details.

When `app.enableHealthEndpoints()` was called, the Developer Tools browser
fetches `/health/ready` **asynchronously**, independently of inspection. It
shows the published status and sanitized check names/status/durations. Readiness
checks can be slow; they are not executed synchronously on the inspection HTTP
event loop. HTTP 503 is an expected readiness result and is displayed, not
mistaken for a transport failure. A disabled endpoint is labelled Disabled.

Existing `drogular.process`, `drogular.jobs`, and `drogular.runtime` sections
remain independent. Stage F does not attach per-job CPU/memory consumption or
per-user counters, and it does not change the public readiness or authentication
APIs.

**Security:** Developer Tools and the inspection endpoint must be restricted in
production with network policy or appropriate access controls. Public Health
endpoints are separately opt-in, and check names must not contain secrets.
