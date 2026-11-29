/* Drogular AuthSample: educational only. The server alone enforces route policies. */
(function (root) {
    "use strict";

    const profiles = Object.freeze({
        "anonymous": Object.freeze({ method: "None", principal: null, roles: [], permissions: [] }),
        "session-user": Object.freeze({ method: "Session cookie", principal: "user", roles: ["user"], permissions: [] }),
        "session-admin": Object.freeze({ method: "Session cookie", principal: "admin", roles: ["admin"], permissions: ["reports:read"] }),
        "api-service": Object.freeze({ method: "API Key", principal: "demo-service", roles: [], permissions: ["reports:read"] }),
        "jwt-user": Object.freeze({ method: "JWT Bearer", principal: "user", roles: ["user"], permissions: [] }),
        "jwt-admin": Object.freeze({ method: "JWT Bearer", principal: "admin", roles: ["admin"], permissions: ["reports:read"] })
    });
    const routes = Object.freeze({
        principal: Object.freeze({ path: "/principal", policy: "authenticated" }),
        staff: Object.freeze({ path: "/staff", policy: "role:admin" }),
        reports: Object.freeze({ path: "/reports", policy: "permission:reports:read" })
    });

    function evaluate(profileId, routeId, invalidCredentials) {
        const profile = profiles[profileId];
        const route = routes[routeId];
        if (!profile || !route) {
            return null;
        }
        const invalid = Boolean(invalidCredentials) && profile.principal !== null;
        let status = 200;
        let reason = "Access granted";
        if (invalid) {
            status = 401;
            reason = "Invalid credentials — authentication fails closed";
        } else if (profile.principal === null) {
            status = 401;
            reason = "Authentication required";
        } else if (route.policy === "role:admin" && !profile.roles.includes("admin")) {
            status = 403;
            reason = "Required role: admin";
        } else if (route.policy === "permission:reports:read" &&
                   !profile.permissions.includes("reports:read")) {
            status = 403;
            reason = "Required permission: reports:read";
        }
        return {
            status: status,
            reason: reason,
            path: route.path,
            method: profile.method,
            principal: invalid ? null : profile.principal,
            roles: invalid ? [] : profile.roles.slice(),
            permissions: invalid ? [] : profile.permissions.slice()
        };
    }

    function initialize(doc) {
        const identity = doc.getElementById("playground-identity");
        const route = doc.getElementById("playground-route");
        const invalid = doc.getElementById("playground-invalid");
        if (!identity || !route || !invalid) {
            return;
        }
        const fields = {
            status: doc.getElementById("playground-status"),
            reason: doc.getElementById("playground-reason"),
            method: doc.getElementById("playground-method"),
            principal: doc.getElementById("playground-principal"),
            roles: doc.getElementById("playground-roles"),
            permissions: doc.getElementById("playground-permissions"),
            link: doc.getElementById("playground-real-route")
        };
        function render() {
            const result = evaluate(identity.value, route.value, invalid.checked);
            if (!result) {
                return;
            }
            invalid.disabled = identity.value === "anonymous";
            fields.status.textContent = result.status + " " +
                (result.status === 200 ? "OK" : result.status === 401 ? "Unauthorized" : "Forbidden");
            fields.reason.textContent = result.reason;
            fields.method.textContent = result.method;
            fields.principal.textContent = result.principal || "None";
            fields.roles.textContent = result.roles.join(", ") || "None";
            fields.permissions.textContent = result.permissions.join(", ") || "None";
            fields.link.setAttribute("href", result.path);
        }
        identity.addEventListener("change", render);
        route.addEventListener("change", render);
        invalid.addEventListener("change", render);
        render();
    }

    if (typeof module !== "undefined" && module.exports) {
        module.exports = { evaluate: evaluate };
    }
    if (root.document) {
        if (root.document.readyState === "loading") {
            root.document.addEventListener("DOMContentLoaded", function () { initialize(root.document); });
        } else {
            initialize(root.document);
        }
    }
})(typeof window !== "undefined" ? window : globalThis);
