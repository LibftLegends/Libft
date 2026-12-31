"""Standalone project integration and failure checks. Never launches a display."""
import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "Modules/Development/Project/project.py"
SPEC = importlib.util.spec_from_file_location("project", SCRIPT)
project = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(project)


class ProjectTests(unittest.TestCase):
    def setUp(self):
        (ROOT / "build").mkdir(exist_ok=True)
        work = tempfile.TemporaryDirectory(dir=ROOT / "build")
        self.addCleanup(work.cleanup)
        self.root = Path(work.name)
        self.game = self.root / "Test game"
        self.art = self.root / "hero.ppm"
        self.art.write_bytes(b"P6\n2 1\n255\n\x11\x22\x33\x44\x55\x66")

    def empty_game(self):
        (self.game / "assets").mkdir(parents=True)
        (self.game / "game.json").write_text(json.dumps({"format": 1, "platform": sys.platform}))

    def test_existing_destination(self):
        self.empty_game()
        with self.assertRaises(ValueError):
            project.create(self.game, "")
        self.assertTrue((self.game / "game.json").is_file())

    def test_bad_suffix(self):
        with self.assertRaises(ValueError):
            project.create(self.game, "../")
        self.assertFalse(self.game.exists())

    def test_install_failure(self):
        with patch.object(subprocess, "run", side_effect=OSError("unavailable")):
            with self.assertRaises(OSError):
                project.create(self.game, "")
        self.assertEqual(list(self.root.iterdir()), [self.art])

    def test_bad_names(self):
        self.empty_game()
        for name in ("", "A", "1a", "foo.bar", "../test", "x/y", "x\\y", "x" * 64):
            with self.subTest(name=name), self.assertRaises(ValueError):
                project.import_sprite(self.game, self.art, name)
        self.assertEqual(list((self.game / "assets").iterdir()), [])

    def test_exclusive_header(self):
        self.empty_game()
        path = project.import_sprite(self.game, self.art, "tile_1")
        original = path.read_bytes()
        self.assertIn(b"0xff112233U,0xff445566U", original)
        with self.assertRaises(ValueError):
            project.import_sprite(self.game, self.art, "tile_1")
        self.assertEqual(path.read_bytes(), original)

    def test_corrupt_image(self):
        self.empty_game()
        self.art.write_bytes(b"not an image")
        with self.assertRaises(OSError):
            project.import_sprite(self.game, self.art, "tile")
        self.assertEqual(list((self.game / "assets").iterdir()), [])

    def test_pixel_limit(self):
        self.empty_game()
        with patch.object(project, "MAX_PIXELS", 1), self.assertRaises(ValueError):
            project.import_sprite(self.game, self.art, "hero")
        self.assertEqual(list((self.game / "assets").iterdir()), [])

    def test_bad_format(self):
        self.empty_game()
        (self.game / "game.json").write_text('{"format": 99}')
        with self.assertRaises(ValueError):
            project.import_sprite(self.game, self.art, "tile")

    def test_invalid_archive(self):
        self.empty_game()
        (self.game / "kit").mkdir()
        for name in ("../escape.a", "/bad.a", "-fplugin=bad", "foo/no.a", 3):
            (self.game / "kit/kit.json").write_text(json.dumps({"archives": [name]}))
            with self.subTest(name=name), self.assertRaises(ValueError):
                project.build(self.game, False)
        self.assertFalse((self.game / "build").exists())

    def test_failed_compile_preserves_previous_program(self):
        self.empty_game()
        (self.game / "kit/lib").mkdir(parents=True)
        (self.game / "kit/lib/a.a").write_bytes(b"")
        (self.game / "kit/kit.json").write_text('{"archives": ["lib/a.a"]}')
        (self.game / "build").mkdir()
        exe = self.game / "build" / ("game.exe" if os.name == "nt" else "game")
        exe.write_bytes(b"previous")
        with patch.object(subprocess, "run", side_effect=OSError("compiler")):
            with self.assertRaises(OSError):
                project.build(self.game, False)
        self.assertEqual(exe.read_bytes(), b"previous")
        self.assertEqual(list(exe.parent.iterdir()), [exe])

    def test_standalone(self):
        command = [sys.executable, "-B"]
        env = dict(os.environ)
        for key in ("CPATH", "CPLUS_INCLUDE_PATH", "C_INCLUDE_PATH", "LIBRARY_PATH"):
            env.pop(key, None)
        subprocess.run([*command, SCRIPT, "new", self.game, "--suffix",
                        env.get("LIBFT_ARCHIVE_SUFFIX", "")], cwd=self.root, env=env, check=True)
        game = self.root / "Relocated"
        self.game.rename(game)
        script = game / "project.py"
        for size in ("4x4", "2x1"):
            if size == "2x1":
                subprocess.run([*command, script, "import", self.art], cwd=self.root, env=env, check=True)
            result = subprocess.run([*command, script, "check"], cwd=self.root,
                                    env=env, check=True, text=True, stdout=subprocess.PIPE)
            self.assertIn(f"Headless check passed for {size}", result.stdout)


if __name__ == "__main__":
    unittest.main()
