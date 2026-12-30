"""Exercise all audio features as a relocated, public-header-only consumer."""

import json
import os
from pathlib import Path
import random
import re
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
import wave


ROOT = Path(__file__).resolve().parents[2]
FEATURES = ["Audio/WavStream", "Audio/Sound", "Audio/Spatial", "Audio/Effects", "Audio/Device"]
TICK = 800
DELAY = 1200


def truncate(value, scale):
    return value // scale if value >= 0 else -((-value) // scale)


def saturate(value):
    return min(32767, max(-32768, value))


def ramp(start, target, step):
    return (start * (TICK - step) + target * step + TICK // 2) // TICK


def expected_frames(track):
    # Work in absolute frames and keep the entire history instead of a ring.
    converted = [8000, 2000, -4000, -2000, 0, 0, 0, 0]
    history = []
    output = []
    for frame in range(12 * TICK):
        tick, offset = divmod(frame, TICK)
        step = offset + 1
        if tick == 0:
            gains = (1000, 0)
        elif tick == 1:
            gains = (ramp(1000, 0, step), ramp(0, 1000, step))
        elif tick == 2:
            gains = (0, 1000)
        elif tick == 3:
            gains = (ramp(0, 500, step), ramp(1000, 500, step))
        else:
            gains = (500, 500)
        volume = 1000
        if tick == 5:
            volume = ramp(1000, 0, step)
        elif tick > 5:
            volume = 0
        delayed = history[frame - DELAY] if frame >= DELAY else (0, 0)
        background = track[frame % len(track)] if tick < 7 else (0, 0)
        pair = []
        stored = []
        for gain, echo, sample in zip(gains, delayed, background):
            voice = truncate(converted[frame % len(converted)] * volume * gain, 1000000)
            dry = saturate(voice + truncate(sample, 4))
            stored.append(saturate(dry + truncate(echo, 4)))
            pair.append(saturate(truncate(2 * dry + echo, 2)))
        history.append(stored)
        output.append(tuple(pair))
    return output


def fixture(path, length, channels, rate=48000):
    rng = random.Random(901 + channels)
    data = [rng.randrange(-32768, 32768) for _ in range(length * channels)]
    with wave.open(str(path), "wb") as file:
        file.setparams((channels, 2, rate, 0, "NONE", "NONE"))
        file.writeframes(struct.pack(f"<{len(data)}h", *data))
    return [(data[i], data[i + channels - 1]) for i in range(0, len(data), channels)]


class AudioScene(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        temp = tempfile.TemporaryDirectory(prefix="audio-scene-", dir=ROOT / "build")
        cls.addClassCleanup(temp.cleanup)
        cls.work = Path(temp.name)
        original = cls.work / "original"
        cls.kit = cls.work / "relocated kit"
        suffix = os.environ.get("LIBFT_ARCHIVE_SUFFIX", "")
        subprocess.run([sys.executable, "-B", "tools/install_engine_kit.py", original,
                        *FEATURES, "--header", "Modules/Backends/DUMB/sound_device.hpp",
                        "--suffix", suffix], cwd=ROOT, check=True, timeout=180)
        original.rename(cls.kit)
        cls.manifest = json.loads((cls.kit / "kit.json").read_text(encoding="utf-8"))
        extension = ".exe" if os.name == "nt" else ""
        cls.exe = cls.work / ("scene" + extension)
        cls.stress = cls.work / ("stress" + extension)
        libs = ["-pthread", "-lz"]
        if os.name == "nt":
            libs += ["-lws2_32", "-lgdi32", "-lwinmm", "-ldbghelp", "-lopengl32"]
        elif sys.platform == "darwin":
            libs += ["-framework", "Cocoa", "-framework", "AudioToolbox", "-framework", "CoreAudio"]
        else:
            libs += ["-lasound"]
        env = os.environ.copy()
        for key in ("CPATH", "CPLUS_INCLUDE_PATH", "C_INCLUDE_PATH"):
            env.pop(key, None)
        for source, executable in [(Path("Examples/audio_scene/main.cpp"), cls.exe),
                                   (Path("Test/Reference/test_audio_scene_stress.cpp"), cls.stress)]:
            (cls.kit / source.parent).mkdir(parents=True)
            shutil.copyfile(ROOT / source, cls.kit / source)
            subprocess.run([*shlex.split(env.get("CXX", "g++")), "-std=c++17", "-Wall", "-Wextra",
                            "-Werror", "-Wconversion", "-Wshadow", "-O2",
                            *cls.manifest["compile_flags"], source, *cls.manifest["archives"],
                            *libs, "-o", executable], cwd=cls.kit, env=env, check=True, timeout=180)

    def invoke(self, *args):
        return subprocess.run([self.exe, *args], cwd=self.work, text=True, capture_output=True,
                              timeout=30)

    def test_full_polyphony_and_reloads(self):
        subprocess.run([self.stress], cwd=self.work, check=True, timeout=180)

    def test_documented_examples(self):
        sources = []
        for doc in sorted((ROOT / "Modules/Audio").glob("*/README.md")):
            snippets = re.findall(r"```cpp\n(.*?)```", doc.read_text(encoding="utf-8"), re.S)
            for index, code in enumerate(snippets):
                path = self.kit / f"{doc.parent.name}_{index}.cpp"
                path.write_text(code, encoding="utf-8")
                sources.append(path)
        self.assertGreaterEqual(len(sources), 8)
        subprocess.run([*shlex.split(os.environ.get("CXX", "g++")), "-std=c++17", "-Wall",
                        "-Wextra", "-Werror", "-fsyntax-only", "-I.", *sources],
                       cwd=self.kit, check=True, timeout=180)

    def test_public_package(self):
        self.assertEqual(len(self.manifest["archives"]), len(FEATURES))
        self.assertFalse(any("_internal" in header for header in self.manifest["headers"]))
        self.assertFalse(list(self.kit.rglob("*_internal.hpp")))
        self.assertIn("Modules/Audio/Mixer/mixer.hpp", self.manifest["headers"])
        self.assertIn("Modules/Audio/Music/music.hpp", self.manifest["headers"])

    def compare_scene(self, length, channels, sizes):
        path = self.work / "scene input.wav"
        expected = expected_frames(fixture(path, length, channels))
        for size in sizes:
            with self.subTest(block=size):
                result = self.invoke(path) if size is None else self.invoke(path, str(size))
                self.assertEqual(result.returncode, 0, result.stderr)
                actual = [tuple(map(int, row.split())) for row in result.stdout.splitlines()]
                self.assertEqual(len(actual), len(expected))
                for frame, (received, wanted) in enumerate(zip(actual, expected)):
                    self.assertEqual(received, wanted, f"frame {frame}")

    def test_mono_abrupt_loop_boundaries(self):
        self.compare_scene(127, 1, (1, 37, 256, 800))

    def test_stereo_larger_than_tick(self):
        self.compare_scene(2051, 2, (3, 127, 511, 799, 800))

    def test_exact_tick_loop(self):
        self.compare_scene(TICK, 2, (None, 256, 800))

    def test_reject_invalid_blocks_before_rendering(self):
        path = self.work / "valid.wav"
        fixture(path, 7, 1)
        for size in ("0", "801", "-1", "4x", "4294967296", ""):
            with self.subTest(block=size):
                result = self.invoke(path, size)
                self.assertNotEqual(result.returncode, 0)
                self.assertEqual(result.stdout, "")

    def test_reject_invalid_tracks_before_rendering(self):
        path = self.work / "wrong.wav"
        fixture(path, 7, 2, rate=44100)
        invalid = self.work / "invalid.wav"
        invalid.write_bytes(b"RIFF")
        empty = self.work / "empty.wav"
        fixture(empty, 0, 1)
        for name in (path, invalid, empty, self.work / "missing.wav"):
            with self.subTest(file=name):
                result = self.invoke(name)
                self.assertNotEqual(result.returncode, 0)
                self.assertEqual(result.stdout, "")


if __name__ == "__main__":
    unittest.main()
