#!/usr/bin/env python3
"""Generate a short-lived HS256 token for local AuthSample only.

Usage: DG_AUTH_SAMPLE_JWT_SECRET='<32+ random characters>' python3 make_demo_jwt.py user
Keep the token and secret out of logs, source control and URLs.
"""
import base64
import hashlib
import hmac
import json
import os
import sys
import time

secret = os.environ.get("DG_AUTH_SAMPLE_JWT_SECRET", "")
if len(secret.encode()) < 32 or len(sys.argv) != 2 or sys.argv[1] not in {"user", "admin"}:
    raise SystemExit("Set a strong DG_AUTH_SAMPLE_JWT_SECRET and pass user or admin")

def encode(obj):
    raw = json.dumps(obj, separators=(",", ":"), sort_keys=True).encode()
    return base64.urlsafe_b64encode(raw).rstrip(b"=")

now = int(time.time())
message = b".".join((
    encode({"alg": "HS256", "typ": "JWT"}),
    encode({"iss": "auth-sample", "aud": "auth-sample-api",
            "sub": sys.argv[1], "iat": now, "nbf": now, "exp": now + 300}),
))
signature = hmac.new(secret.encode(), message, hashlib.sha256).digest()
print((message + b"." + base64.urlsafe_b64encode(signature).rstrip(b"=")).decode())
