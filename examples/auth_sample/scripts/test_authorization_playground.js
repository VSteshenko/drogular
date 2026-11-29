"use strict";

const assert = require("node:assert/strict");
const { evaluate } = require("../public/authorization-playground.js");

const cases = [
    ["anonymous", "principal", false, 401],
    ["anonymous", "staff", false, 401],
    ["anonymous", "reports", false, 401],
    ["session-user", "principal", false, 200],
    ["session-user", "staff", false, 403],
    ["session-user", "reports", false, 403],
    ["session-admin", "staff", false, 200],
    ["session-admin", "reports", false, 200],
    ["api-service", "principal", false, 200],
    ["api-service", "staff", false, 403],
    ["api-service", "reports", false, 200],
    ["jwt-user", "reports", false, 403],
    ["jwt-admin", "reports", false, 200],
    ["session-admin", "staff", true, 401],
    ["api-service", "reports", true, 401],
    ["jwt-admin", "reports", true, 401]
];
for (const [profile, route, invalid, expected] of cases) {
    const result = evaluate(profile, route, invalid);
    assert.equal(result.status, expected, `${profile} -> ${route} invalid=${invalid}`);
}
assert.equal(evaluate("unknown", "staff", false), null);
assert.equal(evaluate("session-admin", "unknown", false), null);
assert.deepEqual(evaluate("session-admin", "reports", true).permissions, []);
assert.equal(evaluate("api-service", "reports", false).principal, "demo-service");
console.log(`Authorization Playground: ${cases.length + 4} assertions passed`);
