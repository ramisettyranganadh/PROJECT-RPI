import hashlib
import importlib.util
import io
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch


UPDATER_PATH = (Path(__file__).parents[1] / "recipes-support"
                / "rpi5-dashboard-updater" / "files" / "rpi5-dashboard-updater.py")
SPEC = importlib.util.spec_from_file_location("dashboard_updater", UPDATER_PATH)
updater = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(updater)


class DashboardUpdaterTests(unittest.TestCase):
    def test_manifest_requires_https_and_same_origin(self):
        body = b'{"package":"rpi5-gui","version":"1.2-r0",' \
               b'"url":"https://updates.example.com/gui.rpm","sha256":"' \
               b'0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"}'
        with patch.object(updater, "configured_manifest_url",
                          return_value="https://updates.example.com/latest.json"), \
                patch.object(updater, "open_https", return_value=io.BytesIO(body)):
            manifest = updater.load_manifest()
        self.assertEqual(manifest["version"], "1.2-r0")

    def test_manifest_rejects_artifact_from_different_origin(self):
        body = b'{"package":"rpi5-gui","version":"1.2-r0",' \
               b'"url":"https://other.example.com/gui.rpm","sha256":"' \
               b'0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"}'
        with patch.object(updater, "configured_manifest_url",
                          return_value="https://updates.example.com/latest.json"), \
                patch.object(updater, "open_https", return_value=io.BytesIO(body)):
            with self.assertRaisesRegex(ValueError, "manifest HTTPS origin"):
                updater.load_manifest()

    def test_download_rejects_hash_mismatch(self):
        payload = b"not an rpm"

        class FakeResponse(io.BytesIO):
            headers = {"Content-Length": str(len(payload))}

        manifest = {
            "url": "https://updates.example.com/gui.rpm",
            "sha256": hashlib.sha256(b"different").hexdigest(),
        }
        with tempfile.TemporaryDirectory() as cache_dir, \
                patch.object(updater, "CACHE_DIR", cache_dir), \
                patch.object(updater, "open_https", return_value=FakeResponse(payload)):
            with self.assertRaisesRegex(ValueError, "SHA-256"):
                updater.download_artifact(manifest)
            self.assertEqual(list(Path(cache_dir).iterdir()), [])


if __name__ == "__main__":
    unittest.main()
