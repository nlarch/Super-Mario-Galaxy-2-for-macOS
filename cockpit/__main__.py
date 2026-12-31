from __future__ import annotations

import argparse
import json
import os
from pathlib import Path
import plistlib
import shutil
import subprocess
import sys
import time
import urllib.request

LABEL = "fr.nlarch.galaxy2.cockpit"
PORT = 8766


def defaults():
    root = Path(__file__).resolve().parent.parent
    home = Path.home() / "Library/Application Support/galaxy2-lab/cockpit"
    return root, home


def healthy():
    try:
        with urllib.request.urlopen(f"http://127.0.0.1:{PORT}/health", timeout=1) as response:
            return json.load(response).get("service") == "galaxy2-cockpit"
    except Exception:
        return False


def ensure_service(root, home):
    home.mkdir(parents=True, exist_ok=True)
    agent = Path.home() / "Library/LaunchAgents" / (LABEL + ".plist")
    agent.parent.mkdir(parents=True, exist_ok=True)
    python = root / ".venv/bin/python"
    if not python.exists():
        raise RuntimeError("L’environnement Python du projet est absent.")
    paths = [str(root / ".venv/bin"), str(Path(shutil.which("codex")).parent) if shutil.which("codex") else "",
             str(Path.home() / ".local/bin"), "/opt/homebrew/bin", "/usr/local/bin", "/usr/bin", "/bin", "/usr/sbin", "/sbin"]
    plist = {"Label": LABEL, "ProgramArguments": [str(python), "-S", "-m", "cockpit.server", "--root", str(root), "--home", str(home), "--port", str(PORT)],
             "WorkingDirectory": str(root), "RunAtLoad": True, "KeepAlive": True,
             "ThrottleInterval": 10,
             "AbandonProcessGroup": True,
             "EnvironmentVariables": {"PATH": ":".join(p for p in paths if p), "PYTHONUNBUFFERED": "1"},
             "StandardOutPath": str(home / "server.log"), "StandardErrorPath": str(home / "server-error.log")}
    target = f"gui/{os.getuid()}/{LABEL}"
    raw = plistlib.dumps(plist)
    changed = not agent.exists() or agent.read_bytes() != raw
    if changed:
        agent.write_bytes(raw)
        subprocess.run(["/bin/launchctl", "bootout", target], capture_output=True)
    loaded = subprocess.run(["/bin/launchctl", "print", target], capture_output=True)
    if loaded.returncode:
        result = subprocess.run(["/bin/launchctl", "bootstrap", f"gui/{os.getuid()}", str(agent)], capture_output=True, text=True)
        if result.returncode:
            raise RuntimeError("Impossible d’enregistrer le service : " + result.stderr.strip())
    if not healthy():
        result = subprocess.run(["/bin/launchctl", "kickstart", target], capture_output=True, text=True)
        if result.returncode:
            raise RuntimeError("Impossible de démarrer le service : " + result.stderr.strip())
    for _ in range(40):
        if healthy():
            return
        time.sleep(0.15)
    raise RuntimeError("Le service ne répond pas. Consulter " + str(home / "server-error.log"))


def install_app(root):
    app = root / "Galaxy 2.app"
    contents = app / "Contents"
    executable = contents / "MacOS" / "Galaxy2"
    executable.parent.mkdir(parents=True, exist_ok=True)
    (contents / "Resources").mkdir(exist_ok=True)
    from .icon import build
    build(contents / "Resources" / "Galaxy2.icns")
    # Resolve location relative to the bundle, avoiding absolute shell interpolation.
    executable.write_text('#!/bin/bash\nset -e\nG2_ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"\ncd "$G2_ROOT"\nexec "$G2_ROOT/.venv/bin/python" -S -m cockpit open\n')
    executable.chmod(0o755)
    (contents / "Info.plist").write_bytes(plistlib.dumps({
        "CFBundleIdentifier": LABEL + ".app", "CFBundleName": "Galaxy 2",
        "CFBundleDisplayName": "Galaxy 2", "CFBundleExecutable": "Galaxy2",
        "CFBundlePackageType": "APPL", "CFBundleVersion": "1", "CFBundleShortVersionString": "1.0",
        "CFBundleIconFile": "Galaxy2.icns",
        "LSUIElement": True, "NSHighResolutionCapable": True}))
    launcher = root / "ouvrir-galaxy2.command"
    launcher.write_text('#!/bin/bash\nset -e\nG2_ROOT="$(cd "$(dirname "$0")" && pwd)"\ncd "$G2_ROOT"\nexec "$G2_ROOT/.venv/bin/python" -S -m cockpit open\n')
    launcher.chmod(0o755)
    return app


def pin_dock(app, home):
    """Append only our app, preserving every existing Dock item and a recovery copy."""
    result = subprocess.run(["/usr/bin/defaults", "export", "com.apple.dock", "-"],
                            capture_output=True, check=True)
    preferences = plistlib.loads(result.stdout)
    items = preferences.get("persistent-apps", [])
    for item in items:
        value = item.get("tile-data", {}).get("file-data", {}).get("_CFURLString", "")
        if value.rstrip("/").lower() == app.as_uri().lower():
            return
    backup = home / "dock-before-install.plist"
    if not backup.exists():
        backup.write_bytes(result.stdout)
        backup.chmod(0o600)
    item = {"tile-data": {"file-data": {"_CFURLString": app.as_uri() + "/", "_CFURLStringType": 15},
                          "file-label": "Galaxy 2"}, "tile-type": "file-tile"}
    xml = plistlib.dumps(item, fmt=plistlib.FMT_XML).decode()
    subprocess.run(["/usr/bin/defaults", "write", "com.apple.dock", "persistent-apps", "-array-add", xml], check=True)
    subprocess.run(["/usr/bin/killall", "Dock"], check=True)


def main():
    parser = argparse.ArgumentParser(description="Pilotage quotidien Galaxy 2")
    parser.add_argument("action", choices=["install", "open", "status", "stop-service"])
    args = parser.parse_args()
    root, home = defaults()
    if args.action in {"install", "open"}:
        app = install_app(root)
        ensure_service(root, home)
        if args.action == "install":
            pin_dock(app, home)
        if args.action == "open":
            subprocess.run(["/usr/bin/open", f"http://127.0.0.1:{PORT}"], check=True)
        print(app)
    elif args.action == "status":
        from .control import Controller
        print(json.dumps(Controller(root, home).status(), ensure_ascii=False, indent=2))
    else:
        from .control import Controller
        current = Controller(root, home).store.latest()
        if current and current["state"] in {"starting", "running", "draining"}:
            raise RuntimeError("Arrêter la session depuis le tableau de bord avant de retirer le service.")
        subprocess.run(["/bin/launchctl", "bootout", f"gui/{os.getuid()}/{LABEL}"], check=True)
        print("Service arrêté. Rouvrir Galaxy 2 le réactivera.")


if __name__ == "__main__":
    try:
        main()
    except Exception as exc:
        print(str(exc), file=sys.stderr)
        if sys.platform == "darwin":
            # argv passes the diagnostic as data, never interpolated AppleScript source.
            subprocess.run(["/usr/bin/osascript", "-e", 'on run argv\ndisplay alert "Galaxy 2" message (item 1 of argv)\nend run', str(exc)])
        raise SystemExit(1)
