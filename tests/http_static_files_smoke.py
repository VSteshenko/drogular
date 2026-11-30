"""Exercise Drogular static mappings through real Drogon HTTP routing."""

import argparse
import pathlib
import socket
import subprocess
import tempfile
import time
import urllib.error
import urllib.request


def request(port, path):
    try:
        with urllib.request.urlopen(
            f"http://127.0.0.1:{port}{path}", timeout=1.5
        ) as response:
            return response.status, response.read()
    except urllib.error.HTTPError as error:
        return error.code, error.read()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("server", type=pathlib.Path)
    args = parser.parse_args()

    with tempfile.TemporaryDirectory(prefix="drogular-static-http-") as temp:
        root = pathlib.Path(temp)
        (root / "css").mkdir()
        (root / "manifest.webmanifest").write_bytes(b'{"name":"http-smoke"}')
        (root / "favicon.ico").write_bytes(b"icon-test")
        (root / "css" / "site.css").write_bytes(b"body { color: black; }")

        with socket.socket() as sock:
            sock.bind(("127.0.0.1", 0))
            port = sock.getsockname()[1]

        server = subprocess.Popen(
            [str(args.server.resolve()), str(root), str(port)],
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
        )
        try:
            deadline = time.monotonic() + 10
            while True:
                if server.poll() is not None:
                    raise AssertionError(f"HTTP fixture exited: {server.returncode}")
                try:
                    with socket.create_connection(("127.0.0.1", port), timeout=0.2):
                        break
                except OSError:
                    if time.monotonic() >= deadline:
                        raise AssertionError("HTTP fixture did not start")
                    time.sleep(0.05)

            cases = [

                ("/assets/manifest.webmanifest", 200, b'{"name":"http-smoke"}'),
                ("/assets/favicon.ico", 200, b"icon-test"),
                ("/assets/css/site.css", 200, b"body { color: black; }"),
                ("/flat/manifest.webmanifest", 200, b'{"name":"http-smoke"}'),
                ("/flat/favicon.ico", 200, b"icon-test"),
                ("/flat/css/site.css", 404, None),
                ("/assets/missing.file", 404, None),
                ("/assets/css/missing.file", 404, None),
            ]
            for health_path in ("/health/live", "/health/ready"):
                status, body = request(port, health_path)
                assert status == 200 and b'"status"' in body, (
                    f"GET {health_path}: expected healthy JSON, got {status}: {body[:200]!r}"
                )
            for path, expected_status, expected_body in cases:
                status, body = request(port, path)
                assert status == expected_status, (
                    f"GET {path}: expected HTTP {expected_status}, got {status}; "
                    f"body={body[:200]!r}"
                )
                if expected_body is not None:
                    assert body == expected_body, (
                        f"GET {path}: unexpected body {body[:200]!r}"
                    )
                print(f"HTTP {status}: {path}", flush=True)
        finally:
            server.terminate()
            try:
                server.wait(timeout=3)
            except subprocess.TimeoutExpired:
                server.kill()
                server.wait()


if __name__ == "__main__":
    main()
