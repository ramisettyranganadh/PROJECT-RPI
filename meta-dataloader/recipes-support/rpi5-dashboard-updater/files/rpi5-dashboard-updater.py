#!/usr/bin/python3

import grp
import http.client
import hashlib
import json
import os
import re
import socketserver
import ssl
import stat
import subprocess
import tempfile
import threading
import time
import urllib.error
import urllib.request
from urllib.parse import urlsplit


SOCKET_PATH = "/run/rpi5-dashboard-updater/control.sock"
STATE_PATH = "/var/lib/rpi5-dashboard-updater/status.json"
CONFIG_PATH = "/etc/rpi5-dataloader.conf"
CACHE_DIR = "/var/cache/rpi5-dashboard-updater"
MAX_MANIFEST_SIZE = 64 * 1024
MAX_ARTIFACT_SIZE = 128 * 1024 * 1024
PACKAGE_NAME = "rpi5-gui"

STATUS_LOCK = threading.Lock()
OPERATION_LOCK = threading.Lock()
STATUS = {
    "state": "idle",
    "message": "Configure the HTTPS manifest URL to enable updates.",
    "installed_version": "unknown",
    "latest_version": "",
    "update_available": False,
    "updated_at": int(time.time()),
}


class SameOriginRedirectHandler(urllib.request.HTTPRedirectHandler):
    def redirect_request(self, request, file_pointer, code, message, headers, new_url):
        source = urlsplit(request.full_url)
        target = urlsplit(new_url)
        if origin(source) != origin(target):
            raise urllib.error.URLError("redirect to a different HTTPS origin refused")
        return super().redirect_request(request, file_pointer, code, message, headers, new_url)


def origin(parts):
    return parts.scheme.lower(), (parts.hostname or "").lower(), parts.port or 443


def validate_https_url(url):
    parts = urlsplit(url)
    if (parts.scheme.lower() != "https" or not parts.hostname
            or parts.username is not None or parts.password is not None
            or parts.query or parts.fragment):
        raise ValueError("update URLs must be HTTPS URLs without credentials, query, or fragment")
    try:
        parts.port
    except ValueError as error:
        raise ValueError("update URL has an invalid port") from error
    return parts


def open_https(url):
    opener = urllib.request.build_opener(
        SameOriginRedirectHandler(),
        urllib.request.HTTPSHandler(context=ssl.create_default_context()),
    )
    return opener.open(url, timeout=20)


def configured_manifest_url():
    try:
        with open(CONFIG_PATH, "r", encoding="utf-8") as config_file:
            for line in config_file:
                key, separator, value = line.partition("=")
                if separator and key.strip() == "MANIFEST_URL":
                    url = value.strip()
                    if not url:
                        break
                    validate_https_url(url)
                    return url
    except OSError as error:
        raise ValueError("Cannot read " + CONFIG_PATH + ": " + str(error)) from error
    raise ValueError("Set MANIFEST_URL in " + CONFIG_PATH)


def read_limited(response, limit):
    content = response.read(limit + 1)
    if len(content) > limit:
        raise ValueError("server response exceeds the permitted size")
    return content


def load_manifest():
    manifest_url = configured_manifest_url()
    with open_https(manifest_url) as response:
        data = json.loads(read_limited(response, MAX_MANIFEST_SIZE).decode("utf-8"))

    if not isinstance(data, dict):
        raise ValueError("manifest must be a JSON object")
    if data.get("package") != PACKAGE_NAME:
        raise ValueError("manifest package must be " + PACKAGE_NAME)

    version = data.get("version")
    if not isinstance(version, str) or not re.fullmatch(r"[A-Za-z0-9._+~-]+", version):
        raise ValueError("manifest has an invalid package version")

    digest = data.get("sha256")
    if not isinstance(digest, str) or not re.fullmatch(r"[0-9a-fA-F]{64}", digest):
        raise ValueError("manifest has an invalid SHA-256 digest")

    artifact_url = data.get("url")
    if not isinstance(artifact_url, str):
        raise ValueError("manifest is missing the package URL")
    artifact_parts = validate_https_url(artifact_url)
    manifest_parts = validate_https_url(manifest_url)
    if origin(artifact_parts) != origin(manifest_parts):
        raise ValueError("package URL must use the manifest HTTPS origin")

    return {
        "version": version,
        "sha256": digest.lower(),
        "url": artifact_url,
    }


def rpm_query(arguments):
    result = subprocess.run(
        arguments,
        check=True,
        capture_output=True,
        text=True,
        timeout=30,
    )
    return result.stdout.strip()


def installed_version():
    try:
        return rpm_query(["rpm", "-q", "--queryformat", "%{VERSION}-%{RELEASE}", PACKAGE_NAME])
    except subprocess.CalledProcessError as error:
        detail = error.stderr.strip() or "installed GUI package could not be queried"
        raise ValueError(detail) from error


def package_metadata(path):
    try:
        metadata = rpm_query([
            "rpm", "-qp", "--queryformat", "%{NAME}|%{VERSION}-%{RELEASE}", path
        ])
    except subprocess.CalledProcessError as error:
        detail = error.stderr.strip() or "downloaded file is not a readable RPM"
        raise ValueError(detail) from error
    name, separator, version = metadata.partition("|")
    if not separator or name != PACKAGE_NAME:
        raise ValueError("downloaded RPM is not the " + PACKAGE_NAME + " package")
    return version


def write_status(state, message, current=None, latest=None, update_available=None):
    with STATUS_LOCK:
        STATUS["state"] = state
        STATUS["message"] = message
        STATUS["updated_at"] = int(time.time())
        if current is not None:
            STATUS["installed_version"] = current
        if latest is not None:
            STATUS["latest_version"] = latest
        if update_available is not None:
            STATUS["update_available"] = update_available

        temporary_path = STATE_PATH + ".tmp"
        os.makedirs(os.path.dirname(STATE_PATH), mode=0o755, exist_ok=True)
        with open(temporary_path, "w", encoding="utf-8") as state_file:
            json.dump(STATUS, state_file)
            state_file.write("\n")
            state_file.flush()
            os.fsync(state_file.fileno())
        os.chmod(temporary_path, 0o644)
        os.replace(temporary_path, STATE_PATH)
        return dict(STATUS)


def current_status():
    with STATUS_LOCK:
        return dict(STATUS)


def check_for_updates():
    write_status("checking", "Checking the HTTPS update manifest.")
    current = installed_version()
    manifest = load_manifest()
    available = manifest["version"] != current
    state = "available" if available else "up-to-date"
    message = ("Dashboard update " + manifest["version"] + " is available."
               if available else "Dashboard is up to date.")
    return write_status(
        state,
        message,
        current=current,
        latest=manifest["version"],
        update_available=available,
    )


def download_artifact(manifest):
    os.makedirs(CACHE_DIR, mode=0o700, exist_ok=True)
    descriptor, path = tempfile.mkstemp(prefix="rpi5-gui-", suffix=".rpm", dir=CACHE_DIR)
    digest = hashlib.sha256()
    total = 0
    try:
        with os.fdopen(descriptor, "wb") as package_file, open_https(manifest["url"]) as response:
            content_length = response.headers.get("Content-Length")
            if content_length and int(content_length) > MAX_ARTIFACT_SIZE:
                raise ValueError("update package exceeds the permitted size")

            while True:
                chunk = response.read(64 * 1024)
                if not chunk:
                    break
                total += len(chunk)
                if total > MAX_ARTIFACT_SIZE:
                    raise ValueError("update package exceeds the permitted size")
                digest.update(chunk)
                package_file.write(chunk)
            package_file.flush()
            os.fsync(package_file.fileno())

        if total == 0:
            raise ValueError("downloaded update package is empty")
        if digest.hexdigest() != manifest["sha256"]:
            raise ValueError("downloaded package SHA-256 does not match the manifest")
        return path
    except (OSError, ValueError, urllib.error.URLError, TimeoutError, http.client.HTTPException):
        try:
            os.unlink(path)
        except FileNotFoundError:
            pass
        raise


def install_update():
    package_path = None
    current = installed_version()
    manifest = load_manifest()
    available = manifest["version"] != current
    if not available:
        write_status(
            "up-to-date",
            "Dashboard is up to date.",
            current=current,
            latest=manifest["version"],
            update_available=False,
        )
        return

    write_status(
        "downloading",
        "Downloading dashboard update " + manifest["version"] + ".",
        current=current,
        latest=manifest["version"],
        update_available=True,
    )
    package_path = download_artifact(manifest)
    try:
        write_status("verifying", "Verifying the downloaded RPM metadata.")
        if package_metadata(package_path) != manifest["version"]:
            raise ValueError("RPM version does not match the manifest version")

        write_status("installing", "Installing the verified dashboard RPM.")
        try:
            subprocess.run(
                ["rpm", "-U", "--replacepkgs", package_path],
                check=True,
                capture_output=True,
                text=True,
                timeout=300,
            )
        except subprocess.CalledProcessError as error:
            detail = error.stderr.strip() or "RPM installation failed"
            raise ValueError(detail) from error

        current = installed_version()
        if current != manifest["version"]:
            raise ValueError("installed RPM version does not match the manifest")

        write_status("restarting", "Restarting the dashboard services.", current=current)
        try:
            subprocess.run(
                ["systemctl", "try-restart", "rpi5-gui.service", "rpi5-gui-tft.service"],
                check=True,
                capture_output=True,
                text=True,
                timeout=60,
            )
        except subprocess.CalledProcessError as error:
            detail = error.stderr.strip() or "dashboard services could not be restarted"
            raise ValueError("Package installed, but " + detail) from error

        write_status(
            "complete",
            "Dashboard update installed successfully.",
            current=current,
            latest=manifest["version"],
            update_available=False,
        )
    finally:
        if package_path:
            try:
                os.unlink(package_path)
            except FileNotFoundError:
                pass


class UpdateRequestHandler(socketserver.StreamRequestHandler):
    def handle(self):
        request_line = self.rfile.readline(4097)
        if len(request_line) > 4096:
            self.send_response({"state": "error", "message": "Request is too large."})
            return
        try:
            request = json.loads(request_line.decode("utf-8"))
            action = request.get("action") if isinstance(request, dict) else None
            if action == "status":
                response = current_status()
            elif action == "check":
                response = self.run_check()
            elif action == "install":
                response = self.start_install()
            else:
                response = {"state": "error", "message": "Unsupported updater action."}
        except (UnicodeDecodeError, json.JSONDecodeError, ValueError, OSError,
                urllib.error.URLError, TimeoutError, http.client.HTTPException) as error:
            response = write_status("error", str(error))
        self.send_response(response)

    def run_check(self):
        if not OPERATION_LOCK.acquire(blocking=False):
            return current_status()
        try:
            return check_for_updates()
        except (ValueError, OSError, urllib.error.URLError, TimeoutError,
                http.client.HTTPException) as error:
            return write_status("error", str(error))
        except subprocess.TimeoutExpired as error:
            return write_status("error", str(error))
        finally:
            OPERATION_LOCK.release()

    def start_install(self):
        if not OPERATION_LOCK.acquire(blocking=False):
            return current_status()

        def worker():
            try:
                install_update()
            except (ValueError, OSError, urllib.error.URLError, TimeoutError,
                    http.client.HTTPException, subprocess.CalledProcessError,
                    subprocess.TimeoutExpired) as error:
                write_status("error", str(error))
            finally:
                OPERATION_LOCK.release()

        response = write_status("downloading", "Preparing dashboard update.")
        thread = threading.Thread(target=worker, daemon=True)
        thread.start()
        return response

    def send_response(self, response):
        self.wfile.write(json.dumps(response).encode("utf-8") + b"\n")


class UpdateServer(socketserver.ThreadingMixIn, socketserver.UnixStreamServer):
    daemon_threads = True


def main():
    os.makedirs(os.path.dirname(SOCKET_PATH), mode=0o755, exist_ok=True)
    if os.path.lexists(SOCKET_PATH):
        if not stat.S_ISSOCK(os.stat(SOCKET_PATH).st_mode):
            raise RuntimeError("refusing to replace non-socket updater path")
        os.unlink(SOCKET_PATH)

    server = UpdateServer(SOCKET_PATH, UpdateRequestHandler)
    weston_gid = grp.getgrnam("weston").gr_gid
    os.chown(SOCKET_PATH, 0, weston_gid)
    os.chmod(SOCKET_PATH, 0o660)
    try:
        try:
            STATUS["installed_version"] = installed_version()
        except ValueError as error:
            STATUS["message"] = str(error)
        server.serve_forever()
    finally:
        server.server_close()
        try:
            os.unlink(SOCKET_PATH)
        except FileNotFoundError:
            pass


if __name__ == "__main__":
    main()
