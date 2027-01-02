"""Standalone project integration and failure checks. Never launches a display."""
import importlib.util
import json
import os
from pathlib import Path
import random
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

    def test_compiler_command(self):
        with patch.dict(os.environ, {"CXX": '"compiler with spaces" --target=example'}):
            self.assertEqual(project.compiler_command(), ["compiler with spaces", "--target=example"])
        with patch.dict(os.environ, {"CXX": str(self.art)}):
            self.assertEqual(project.compiler_command(), [str(self.art)])
        with patch.dict(os.environ, {"CXX": "  "}):
            with self.assertRaises(ValueError):
                project.compiler_command()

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
        subprocess.run([*project.compiler_command(), "-std=c++17", "-fsyntax-only",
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

    def test_invalid_mesh(self):
        self.empty_game()
        source = self.root / "bad.obj"
        for text in ("", "v nan 0 0", "v 1e99 0 0", "f 1 2 3", "v 0 0 0\nf 0 1 1",
                     "v 0 0 0\nf -2 -1 -1", "f 1 2 3 4", "vt 0 0"):
            source.write_text(text)
            with self.assertRaises(ValueError):
                project.import_mesh(self.game, source, "probe")
        self.assertFalse(list((self.game / "assets").iterdir()))

    def test_import_au(self):
        import struct
        self.empty_game()
        source = self.root / "sample.au"
        header = struct.pack(">6I", 0x2e736e64, 24, 4, 1, 8000, 2)
        source.write_bytes(header + bytes([0, 128]))
        with self.assertRaises(ValueError):
            project.import_au(self.game, source, "probe")
        source.write_bytes(header + bytes([0, 128, 127, 255]))
        path = project.import_au(self.game, source, "probe")
        with self.assertRaises(ValueError):
            project.import_au(self.game, source, "probe")
        check = self.game / "test.cpp"
        check.write_text(f'#include "assets/{path.name}"\n'
                         'static_assert(au_probe_rate == 8000 && au_probe_frames == 2);\n'
                         'static_assert(sizeof(au_probe) == 28 && au_probe[27] == 255);\n')
        subprocess.run([*project.compiler_command(), "-std=c++17", "-fsyntax-only",
                        str(check)], check=True)

    def test_invalid_scenario(self):
        self.empty_game()
        source = self.root / "bad.json"
        record = self.root / "out.json"
        for inputs in ([], [False], [-1], [2**64], [3.5], [0] * 100001):
            source.write_text(json.dumps({"inputs": inputs}))
            with self.assertRaises(ValueError):
                project.run_scenario(self.game, source, record)
        self.assertFalse(record.exists())

    def test_invalid_replay(self):
        record = self.root / "invalid.json"
        baseline = {"format": 1, "seed": 0, "inputs": [1], "digests": [1]}
        with patch.object(project, "build") as build:
            for field, value in (("format", True), ("format", 1.0), ("format", 2),
                                 ("seed", False), ("seed", 2**64), ("digests", [True]),
                                 ("digests", []), ("digests", [1, 1]), ("digests", [-1])):
                with self.subTest(field=field, value=value):
                    record.write_text(json.dumps({**baseline, field: value}))
                    with self.assertRaises(ValueError):
                        project.run_scenario(self.game, record)
            build.assert_not_called()

    def check_full_replay(self, root, headless):
        # A portable fixture independent of the C++ simulation and its output.
        maximum = 2**64 - 1
        generator = random.Random(52817)
        inputs = [0, maximum, 1 << 63, 1, 1, 0]
        inputs.extend(generator.getrandbits(64) for _ in range(100000 - len(inputs)))
        expected = []
        previous = 0
        state = 0 if headless else 160 + (90 << 16)
        for mask in inputs:
            if headless:
                state += int(mask % 2 == 1 and previous % 2 == 0)
            elif mask & 1:
                state = (mask // 2 % 512) + (mask // 1024 % 256) * 65536
            expected.append(state)
            previous = mask
        record = self.root / "portable.json"
        record.write_text(json.dumps({"format": 1, "seed": maximum,
                                      "inputs": inputs, "digests": expected}))
        self.assertEqual(project.run_scenario(root, record), len(inputs))

    def check_replay(self, root, expected):
        command = [sys.executable, "-B", root / "project.py"]
        source = self.root / "case.json"
        record = self.root / "baseline.json"
        source.write_text(json.dumps({"seed": 2**64 - 1, "inputs": [1, 1, 0, 3]}))
        subprocess.run([*command, "scenario", source, "--record", record], check=True)
        data = json.loads(record.read_text())
        baseline = {"format": 1, "seed": 2**64 - 1, "inputs": [1, 1, 0, 3], "digests": expected}
        self.assertEqual(record.read_bytes(), json.dumps(baseline).encode("ascii") + b"\n")
        with self.assertRaises(ValueError):
            project.run_scenario(root, source, record)
        subprocess.run([*command, "replay", record], check=True)
        data["digests"][2] += 1
        record.write_text(json.dumps(data))
        with self.assertRaisesRegex(ValueError, "tick 2"):
            project.run_scenario(root, record)

    def test_feature_selection_errors(self):
        for feature in ("--header", "../Audio", "Audio/DoesNotExist"):
            with self.subTest(feature=feature):
                result = subprocess.run([sys.executable, "-B", SCRIPT, "new", self.game,
                                         "--headless", "--feature=" + feature],
                                        text=True, capture_output=True)
                self.assertNotEqual(result.returncode, 0)
                self.assertFalse(self.game.exists())
        self.empty_game()
        (self.game / "kit/lib").mkdir(parents=True)
        (self.game / "kit/lib/a.a").write_bytes(b"")
        manifest = self.game / "kit/kit.json"
        for flags in ("invalid", ["-Iother"], ["-DLIBFT_INTERNAL_HEADERS"]):
            manifest.write_text(json.dumps({"archives": ["lib/a.a"], "compile_flags": flags}))
            with self.assertRaisesRegex(ValueError, "compile flags"):
                project.build(self.game, False)
        manifest.write_text(json.dumps({"archives": ["lib/a.a"],
                                        "compile_flags": ["-DGAME_USE_VOXEL_REGION_BACKEND=1"]}))
        with patch.object(subprocess, "run", side_effect=OSError("compiler")) as compile_game:
            with self.assertRaises(OSError):
                project.build(self.game, False)
        self.assertIn("-DGAME_USE_VOXEL_REGION_BACKEND=1", compile_game.call_args.args[0])

    def test_device_kit(self):
        project.create(self.game, os.environ.get("LIBFT_ARCHIVE_SUFFIX", ""),
                       headless=True, extra_features=["Audio/Device"])
        game = self.root / "Moved audio game"
        self.game.rename(game)
        reference = (ROOT / "Test/Reference/test_audio_device.cpp").read_text(encoding="utf-8")
        (game / "main.cpp").write_text(reference.replace('"../../Modules/', '"Modules/'),
                                       encoding="utf-8")
        env = os.environ.copy()
        for key in ("CPATH", "CPLUS_INCLUDE_PATH", "C_INCLUDE_PATH", "LIBRARY_PATH"):
            env.pop(key, None)
        result = subprocess.run([sys.executable, "-B", "project.py", "check"], cwd=game,
                                env=env, text=True, capture_output=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("1048576 stereo frames verified per submission path", result.stdout)

    def test_selected_features(self):
        import struct
        suffix = os.environ.get("LIBFT_ARCHIVE_SUFFIX", "")
        command = [sys.executable, "-B"]
        subprocess.run([*command, SCRIPT, "new", self.game, "--headless", "--suffix", suffix,
                        "--feature", "Engine/WorldTime", "--feature", "Audio/Streaming",
                        "--feature", "Engine/WorldTime"], cwd=self.root, check=True)
        game = self.root / "Moved game"
        self.game.rename(game)
        manifest = json.loads((game / "kit/kit.json").read_text())
        self.assertEqual(manifest["archives"], [f"build/features/{name}{suffix}.a" for name in
                                                ("Development/Headless", "Engine/WorldTime", "Audio/Streaming")])
        script = [*command, game / "project.py"]
        case = game / "case.json"
        case.write_text('{"inputs":[1,1,0,1]}')
        baseline = game / "before.json"
        subprocess.run([*script, "scenario", case, "--record", baseline], cwd=game, check=True)
        sound = game / "effect.au"
        sound.write_bytes(struct.pack(">6Ih", 0x2e736e64, 24, 2, 3, 8000, 1, -17))
        subprocess.run([*script, "au", sound, "--name", "effect"], cwd=game, check=True)
        main = game / "main.cpp"
        headers = ('#include "Modules/Engine/WorldTime/world_time.hpp"\n'
                   '#include "Modules/Audio/Streaming/streaming.hpp"\n'
                   '#include "assets/au_effect.hpp"\n')
        bonus = """    {
        ft_world_date date{};
        if (world_calendar(tick.index, 4, 1, 3, 4, date))
            return (FT_ERR_INVALID_ARGUMENT);
        score++;
        if (date.daylight)
        {
            ft_raw_audio audio{};
            ft_music_source source{};
            int16_t samples[2]{};
            if (audio_open_au(au_effect, sizeof(au_effect), au_effect_rate, audio, source)
                || source.frames != au_effect_frames || source.read(source.context, 0, samples, 1)
                || samples[0] != -17 || samples[1] != -17)
                return (FT_ERR_INVALID_ARGUMENT);
            score++;
        }
    }"""
        main.write_text(headers + main.read_text().replace("        score++;", bonus)
                        .replace("run.digest != 2", "run.digest != 3"))
        changed = subprocess.run([*script, "replay", baseline], cwd=game, text=True, capture_output=True)
        self.assertNotEqual(changed.returncode, 0)
        self.assertIn("tick 3: expected 2, got 3", changed.stderr)
        subprocess.run([*script, "check"], cwd=game, check=True)
        after = game / "after.json"
        subprocess.run([*script, "scenario", case, "--record", after], cwd=game, check=True)
        self.assertEqual(json.loads(after.read_text())["digests"], [1, 1, 1, 3])
        subprocess.run([*script, "replay", after], cwd=game, check=True)

    def test_headless_kit(self):
        project.create(self.game, os.environ.get("LIBFT_ARCHIVE_SUFFIX", ""), headless=True)
        relocated = self.root / "Moved headless game"
        self.game.rename(relocated)
        result = subprocess.run([sys.executable, "-B", relocated / "project.py", "check"],
                                cwd=self.root, text=True, capture_output=True, check=True)
        self.assertIn("Headless check passed for four ticks", result.stdout)
        self.check_replay(relocated, [1, 1, 1, 2])
        self.check_full_replay(relocated, True)

    def test_macos_link_options(self):
        for headless in (True, False):
            for audio in (True, False):
                with self.subTest(headless=headless, audio=audio):
                    headers = ["Modules/Audio/Device/device.hpp"] if audio else []
                    options = project.link_options(["lib/game.a"], headers, headless, "darwin")
                    self.assertNotIn("-Wl,--start-group", options)
                    self.assertNotIn("-Wl,--end-group", options)
                    self.assertNotIn("-lwinmm", options)
                    self.assertNotIn("-lasound", options)
                    self.assertEqual("-lobjc" in options, not headless)
                    frameworks = [options[i+1] for i, arg in enumerate(options) if arg == "-framework"]
                    expected = [] if headless else ["OpenGL", "Cocoa"]
                    if audio:
                        expected.append("AudioToolbox")
                    self.assertCountEqual(frameworks, expected)

    def test_graphical_features(self):
        project.create(self.game, os.environ.get("LIBFT_ARCHIVE_SUFFIX", ""),
                       extra_features=["Engine/WorldTime"])
        game = self.root / "Moved graphical game"
        self.game.rename(game)
        main = game / "main.cpp"
        source = main.read_text()
        self.assertIn("    uint32_t output[64] = {};", source)
        source = '#include "Modules/Engine/WorldTime/world_time.hpp"\n' + source
        main.write_text(source.replace("    uint32_t output[64] = {};", """    ft_world_date date{};
    if (world_calendar(3, 4, 1, 3, 4, date) || !date.daylight)
        return (3);
    uint32_t output[64] = {};"""))
        env = os.environ.copy()
        for key in ("CPATH", "CPLUS_INCLUDE_PATH", "C_INCLUDE_PATH", "LIBRARY_PATH"):
            env.pop(key, None)
        result = subprocess.run([sys.executable, "-B", game / "project.py", "check"],
                                cwd=self.root, env=env, text=True, capture_output=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("Headless check passed for 4x4", result.stdout)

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
        self.check_replay(game, [0, 0, 0, 1])
        self.check_full_replay(game, False)
        mesh = self.root / "triangle.obj"
        mesh.write_text("v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 -2 -1 # triangle\n")
        subprocess.run([*command, script, "mesh", mesh, "--name", "triangle"], check=True)
        with self.assertRaises(ValueError):
            project.import_mesh(game, mesh, "triangle")
        source = game / "verify.cpp"
        source.write_text('#include "assets/mesh_triangle.hpp"\n'
                          'static_assert(mesh_triangle.vertex_count == 3);\n'
                          'static_assert(mesh_triangle.indices[1] == 1);\n'
                          'static_assert(mesh_triangle.vertices[2].y == 1.0);\n')
        subprocess.run([*project.compiler_command(), "-std=c++17", "-Ikit", "-fsyntax-only",
                        "verify.cpp"], cwd=game, env=env, check=True)
        for size in ("4x4", "2x1"):
            if size == "2x1":
                subprocess.run([*command, script, "import", self.art], cwd=self.root, env=env, check=True)
            result = subprocess.run([*command, script, "check"], cwd=self.root,
                                    env=env, check=True, text=True, stdout=subprocess.PIPE)
            self.assertIn(f"Headless check passed for {size}", result.stdout)


if __name__ == "__main__":
    unittest.main()
