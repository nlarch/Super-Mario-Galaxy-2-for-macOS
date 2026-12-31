from __future__ import annotations

import argparse
from http.cookies import SimpleCookie
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
import secrets
import urllib.parse

from .control import Controller


def serve(root: Path, home: Path, port=8766):
    controller = Controller(root, home)
    secret_path = home / "session-token"
    if not secret_path.exists():
        secret_path.write_text(secrets.token_urlsafe(32))
        secret_path.chmod(0o600)
    token = secret_path.read_text().strip()
    origins = {f"http://127.0.0.1:{port}", f"http://localhost:{port}"}
    hosts = {f"127.0.0.1:{port}", f"localhost:{port}"}

    class Handler(BaseHTTPRequestHandler):
        def log_message(self, format, *args):
            # Request paths can contain secrets. Only the response status is useful here.
            pass

        def send(self, status, data, mime="application/json; charset=utf-8", cookie=False):
            content = json.dumps(data, ensure_ascii=False).encode() if mime.startswith("application/json") else data
            self.send_response(status)
            self.send_header("Content-Type", mime)
            self.send_header("Content-Length", str(len(content)))
            self.send_header("Cache-Control", "no-store")
            self.send_header("X-Content-Type-Options", "nosniff")
            self.send_header("X-Frame-Options", "DENY")
            self.send_header("Content-Security-Policy", "default-src 'self'; script-src 'self' 'unsafe-inline'; style-src 'self' 'unsafe-inline'; frame-ancestors 'none'; connect-src 'self'")
            if cookie:
                self.send_header("Set-Cookie", f"galaxy_session={token}; HttpOnly; SameSite=Strict; Path=/")
            self.end_headers()
            self.wfile.write(content)

        def valid_host(self):
            return self.headers.get("Host") in hosts

        def authorized(self):
            try:
                cookie = SimpleCookie(self.headers.get("Cookie", ""))
                return "galaxy_session" in cookie and secrets.compare_digest(cookie["galaxy_session"].value, token)
            except Exception:
                return False

        def do_GET(self):
            if not self.valid_host():
                return self.send(403, {"error": "Hôte refusé."})
            path = urllib.parse.urlsplit(self.path).path
            if path == "/":
                return self.send(200, (Path(__file__).parent / "static" / "index.html").read_bytes(),
                                 "text/html; charset=utf-8", cookie=True)
            if path == "/health":
                return self.send(200, {"service": "galaxy2-cockpit", "version": 1})
            if not self.authorized():
                return self.send(403, {"error": "Ouvre d’abord le tableau de bord."})
            if path == "/api/status":
                return self.send(200, controller.status())
            if path == "/api/log":
                return self.send(200, {"log": controller.log()})
            return self.send(404, {"error": "Introuvable."})

        def do_POST(self):
            if not self.valid_host() or not self.authorized() or self.headers.get("Origin") not in origins:
                return self.send(403, {"error": "Requête locale authentifiée requise."})
            try:
                length = int(self.headers.get("Content-Length", "0"))
                if not 0 <= length <= 8000:
                    raise ValueError("Requête trop volumineuse.")
                data = json.loads(self.rfile.read(length) or b"{}")
                if not isinstance(data, dict):
                    raise ValueError("Objet JSON attendu.")
                if self.path == "/api/start":
                    result = controller.start(data)
                elif self.path == "/api/stop":
                    result = controller.stop()
                elif self.path == "/api/interrupt":
                    result = controller.stop(immediate=True)
                else:
                    return self.send(404, {"error": "Action inconnue."})
                self.send(200, result)
            except (ValueError, OSError, RuntimeError, KeyError) as exc:
                self.send(409, {"error": str(exc)})

    server = ThreadingHTTPServer(("127.0.0.1", port), Handler)
    print(f"Galaxy 2 · http://127.0.0.1:{port}", flush=True)
    server.serve_forever()


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", type=Path, required=True)
    parser.add_argument("--home", type=Path, required=True)
    parser.add_argument("--port", type=int, default=8766)
    args = parser.parse_args()
    serve(args.root, args.home, args.port)
