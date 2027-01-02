"""Exercise engine kit validation and interrupted installations without a build."""

import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch


ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import install_engine_kit as kit


HEADER = Path("Modules/Graphics/Animation/animation.hpp")


class KitTests(unittest.TestCase):
    def setUp(self):
        (ROOT / "build").mkdir(exist_ok=True)
        work = tempfile.TemporaryDirectory(dir=ROOT / "build", prefix="install test ")
        self.addCleanup(work.cleanup)
        self.destination = Path(work.name) / "new kit"

    def test_device_includes_backend_interface(self):
        backend = Path("Modules/Backends/DUMB/sound_device.hpp")
        self.assertIn(backend, kit.feature_headers("Audio/Device"))
        self.assertNotIn(backend, kit.feature_headers("Audio/Streaming"))

    def test_native_clang_header_paths(self):
        result = subprocess.CompletedProcess([], 0, stdout=(
            "kit: Modules\\Graphics\\Animation\\animation.hpp " + "\\\n"
            " Modules\\Graphics\\Animation\\..\\..\\Core\\Errno\\errno.hpp\n"))
        with patch.object(subprocess, "run", return_value=result):
            self.assertEqual(kit.dependencies({HEADER}),
                             sorted([HEADER, Path("Modules/Core/Errno/errno.hpp")]))

    def test_public_features_compile_together(self):
        headers = set()
        for feature in kit.FEATURES:
            headers.update(kit.feature_headers(feature))
        resolved = kit.dependencies(headers)
        self.assertIn(HEADER, resolved)
        self.assertIn(Path("Modules/Core/Errno/errno_lifecycle.hpp"), resolved)
        self.assertFalse(any("_internal" in path.stem for path in resolved))

    def test_voxel_consumer_flags_survive_install(self):
        headers = kit.dependencies(kit.feature_headers("Voxel/Block"))
        kit.install(self.destination, headers, [])
        manifest = json.loads((self.destination / "kit.json").read_text())
        self.assertEqual(manifest["compile_flags"], ["-DGAME_USE_VOXEL_REGION_BACKEND=1"])
        self.assertIn("Modules/Game/Terrain/voxel_chunk.hpp", manifest["headers"])

    def test_existing_directory_survives(self):
        self.destination.mkdir()
        sentinel = self.destination / "kit.json"
        sentinel.write_text("original")
        with self.assertRaises(FileExistsError):
            kit.install(self.destination, [HEADER], [])
        self.assertEqual(sentinel.read_text(), "original")
        self.assertEqual(list(self.destination.iterdir()), [sentinel])

    def test_existing_file_survives(self):
        self.destination.write_text("original")
        with self.assertRaises(FileExistsError):
            kit.install(self.destination, [], [])
        self.assertEqual(self.destination.read_text(), "original")

    def test_failed_copy_removes_only_new_kit_and_allows_retry(self):
        sibling = self.destination.parent / "other"
        sibling.write_text("keep")
        with self.assertRaises(FileNotFoundError):
            kit.install(self.destination, [HEADER], [Path("missing.a")])
        self.assertFalse(self.destination.exists())
        self.assertEqual(sibling.read_text(), "keep")
        kit.install(self.destination, [HEADER], [])
        self.assertEqual((self.destination / HEADER).read_bytes(), (ROOT / HEADER).read_bytes())

    def test_failed_manifest_rolls_back(self):
        with patch.object(json, "dumps", side_effect=OSError("disk full")):
            with self.assertRaisesRegex(OSError, "disk full"):
                kit.install(self.destination, [HEADER], [])
        self.assertFalse(self.destination.exists())

    def test_invalid_selections(self):
        for args in [([], [], [], ""), (["Graphics/Unknown"], [], [], ""),
                     (["Graphics/Animation"], ["Engine"], [], ""),
                     (["Graphics/Animation"], ["../File"], [], ""),
                     (["Graphics/Animation"], [], [], "/../../other"),
                     (["Graphics/Animation"], [], [], "_test.a")]:
            with self.subTest(args=args), self.assertRaises(ValueError):
                kit.plan(*args)

    def test_unavailable_build(self):
        with self.assertRaisesRegex(ValueError, "Missing .*Animation_missing_kit_test"):
            kit.plan(["Graphics/Animation"], [], [], "_missing_kit_test")

    def test_rejects_private_or_unrelated_paths(self):
        for name in ("Modules/Core/Errno/errno_internal.hpp", "Modules/../FullLibft.hpp",
                     "Modules/Graphics/Animation/graphics_animation.cpp",
                     "Modules/Graphics/Animation/missing.hpp", str(ROOT / HEADER)):
            with self.subTest(name=name), self.assertRaises(ValueError):
                kit.public_header(name)

    def test_dependency_discovery_rejects_incomplete_or_private_rules(self):
        for rule in ("invalid", "kit:", f"kit: {HEADER.as_posix()} ../external.hpp",
                     f"kit: {HEADER.as_posix()} Modules/Core/Errno/errno_internal.hpp"):
            with self.subTest(rule=rule), patch.object(subprocess, "run") as compiler:
                compiler.return_value.stdout = rule
                with self.assertRaises(ValueError):
                    kit.dependencies({HEADER})

    def test_command_error_does_not_create_destination(self):
        result = subprocess.run([sys.executable, "-B", kit.__file__, self.destination,
                                 "Graphics/Missing"], text=True, capture_output=True, timeout=30)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("Unknown feature", result.stderr)
        self.assertNotIn("Traceback", result.stderr)
        self.assertFalse(self.destination.exists())


if __name__ == "__main__":
    unittest.main()
