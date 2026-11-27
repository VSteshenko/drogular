# AuthSample: Principal, roles, and permissions

The sample retains its original session-based `/dashboard` and `/admin` pages.
It additionally installs an opt-in `AuthenticationPipeline` with a **demo-only**
`DemoAuthenticationAdapter`. The HTTP request resolves `session_id` through
`SessionStore`; the adapter reads the verified session username and looks up
roles/permissions in the sample's trusted `AuthService` account table.
It deliberately ignores `session["role"]` for the new authorization policies.

| Route | Policy | Guest | user/password | admin/password |
| --- | --- | --- | --- | --- |
| `/login` | public | 200 | 200 | 200 |
| `/dashboard` | legacy session page | login prompt | accessible | accessible |
| `/admin` | legacy session page | login prompt | access denied | accessible |
| `/principal` | authenticated | 401 | accessible | accessible |
| `/staff` | role `admin` | 401 | 403 | accessible |
| `/reports` | permission `reports:read` | 401 | 403 | accessible |

Log in with `user` / `password` or `admin` / `password` from the demo login
form. These are intentionally hard-coded demonstration credentials; never use
this service as production authentication or store passwords in this manner.

The new protected routes return plain HTTP 401/403 responses rather than an
HTML login redirect. The sample's existing legacy page flow remains intact.
In production, add CSRF protection to session-backed state-changing routes,
set Secure cookies over HTTPS, and use real credential storage and session
expiration/rotation policies. The sample deliberately does not implement these.
