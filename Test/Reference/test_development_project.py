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

    def test_data_headers(self):
        import wave
        self.empty_game()
        tiles = self.root / "floor.csv"
        tiles.write_text("0,1\n2,65535\n")
        project.import_data(self.game, tiles, "floor", "tiles")
        with self.assertRaises(ValueError):
            project.import_data(self.game, tiles, "floor", "tiles")
        sound = self.root / "samples.wav"
        with wave.open(str(sound), "wb") as stream:
            stream.setparams((1, 2, 44100, 0, "NONE", ""))
            stream.writeframes(b"\x00\x80\xff\x7f")
        project.import_data(self.game, sound, "probe", "pcm")
        source = self.game / "test.cpp"
        source.write_text('#include "assets/pcm_probe.hpp"\n#include "assets/tiles_floor.hpp"\n'
                          'static_assert(tiles_floor_width == 2 && tiles_floor_height == 2);\n'
                          'static_assert(tiles_floor[3] == 65535 && pcm_probe_rate == 44100);\n'
                          'static_assert(pcm_probe[1] == -32768 && pcm_probe[3] == 32767);\n')
        subprocess.run([os.environ.get("CXX", "g++"), "-std=c++17", "-fsyntax-only",
                        str(source)], check=True)

    def test_corrupt_data_no_output(self):
        self.empty_game()
        source = self.root / "broken.csv"
        for text in ("", "1,2\n3", "-1", "65536", "x"):
            source.write_text(text)
            with self.assertRaises(ValueError):
                project.import_data(self.game, source, "bad", "tiles")
        with self.assertRaises(ValueError):
            project.import_data(self.game, source, "bad", "pcm")
        self.assertFalse(list((self.game / "assets").iterdir()))

    def test_headless_kit(self):
        project.create(self.game, os.environ.get("LIBFT_ARCHIVE_SUFFIX", ""), headless=True)
        relocated = self.root / "Moved headless game"
        self.game.rename(relocated)
        result = subprocess.run([sys.executable, "-B", relocated / "project.py", "check"],
                                cwd=self.root, text=True, capture_output=True, check=True)
        self.assertIn("Headless check passed for four ticks", result.stdout)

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
