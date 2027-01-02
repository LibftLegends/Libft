"""Install, relocate and run independent public engine kits."""

import argparse
import json
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
import tempfile
import time


ROOT = Path(__file__).resolve().parents[2]
HEADERS = {
    "Concurrency/PThread": "mutex pt_buffer pthread recursive_mutex recursive_mutex_helpers",
    "Core/Basic": "basic class_nullptr limits",
    "Core/CPP_class": "class_string",
    "Core/Errno": "errno errno_lifecycle",
    "Core/Template": "constructor map move pair pointer_allocation shared_ptr vector",
    "Engine/Input": "input",
    "Engine/Simulation": "simulation",
    "Engine/Transform": "transform",
    "Game/Inventory": "inventory item",
    "Graphics/Camera": "camera",
    "Graphics/Render2D": "render2d",
    "Graphics/Render3D": "render3d projection",
    "Graphics/Renderer": "renderer",
    "IO/File": "file_utils open_dir",
    "Memory/CMA": "CMA",
    "Numerics/Geometry": "geometry_3d sphere",
    "Numerics/Math": "vector3",
    "Physics/Character": "character",
    "Physics/Collision": "collision",
    "UI/Font": "font",
}
ARCHIVES = [
    "Modules/File/file", "Modules/RNG/RNG", "Modules/Observability/Observability",
    "build/features/Graphics/Render3D", "build/features/Physics/Character",
    "build/features/Game/Inventory", "build/features/Engine/Input", "build/features/UI/Font",
]


def stage(directory, relative):
    destination = directory / relative
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(ROOT / relative, destination)
    return relative


def relocate(directory, destination):
    # A Windows handle can temporarily block a rename, including on WSL mounts.
    for delay in (0.05, 0.1, 0.2, 0.4, 0.8):
        try:
            return directory.rename(destination)
        except PermissionError:
            time.sleep(delay)
    return directory.rename(destination)


def install(work, suffix, arguments, expected_headers, expected_archives):
    work.mkdir()
    directory = work / "initial kit"
    subprocess.run([sys.executable, "-B", ROOT / "tools/install_engine_kit.py",
                    directory, *arguments, "--suffix", suffix],
                   cwd=work, check=True, timeout=240)
    directory = relocate(directory, work / "new kit")
    manifest = json.loads((directory / "kit.json").read_text(encoding="utf-8"))
    archives = [f"{name}{suffix}.a" for name in expected_archives]
    if manifest != {"compile_flags": [], "headers": sorted(expected_headers), "archives": archives}:
        raise AssertionError(manifest)
    actual = {p.relative_to(directory).as_posix() for p in directory.rglob("*") if p.is_file()}
    if actual != set(expected_headers) | set(archives) | {"kit.json"}:
        raise AssertionError(actual)
    return directory, manifest["archives"]


def run_example(directory, sources, archives, expected):
    compiler = shlex.split(os.environ.get("CXX", "g++"))
    libraries = ["-pthread", "-lz"]
    if os.name == "nt":
        libraries.extend(["-lws2_32", "-lgdi32", "-lwinmm", "-ldbghelp", "-lopengl32"])
    elif sys.platform != "darwin":
        libraries.append("-ldl")
    program = directory / ("demo.exe" if os.name == "nt" else "demo")
    env = os.environ.copy()
    for name in ("CPATH", "CPLUS_INCLUDE_PATH", "C_INCLUDE_PATH"):
        env.pop(name, None)
    subprocess.run([*compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                    *sources, *archives, *libraries, "-o", program.name],
                   cwd=directory, env=env, check=True, timeout=300)
    result = subprocess.run([program], cwd=directory, check=True, timeout=120,
                            stdout=subprocess.PIPE, text=True)
    if result.stdout.strip() != expected:
        raise AssertionError(result.stdout)
    print(result.stdout.strip())


def verify_vault(work, suffix):
    arguments = ["Graphics/Render3D", "Physics/Character", "Game/Inventory",
                 "Engine/Input", "UI/Font", "--library", "File", "--library", "RNG",
                 "--library", "Observability", "--header", "Modules/IO/File/file_utils.hpp"]
    headers = [f"Modules/{group}/{name}.hpp" for group, names in HEADERS.items()
               for name in names.split()]
    directory, archives = install(work, suffix, arguments, headers, ARCHIVES)
    for header in ("vault", "view"):
        stage(directory, f"Examples/beacon_vault/{header}.hpp")
    sources = [stage(directory, f"Examples/beacon_vault/{name}.cpp")
               for name in ("main", "vault", "save", "view")]
    run_example(directory, sources, archives, "Both routes passed.")


def verify_menu(work, suffix):
    groups = {**HEADERS, "UI/Accessibility": "accessibility", "UI/Layout": "layout",
              "UI/Menu": "menu", "UI/Widget": "widget", "UI/Theme": "theme"}
    headers = [f"Modules/{group}/{name}.hpp" for group, names in groups.items()
               for name in names.split()]
    arguments = ["Graphics/Render3D", "Physics/Character", "Game/Inventory",
                 "Engine/Input", "UI/Accessibility", "--library", "File", "--library", "RNG",
                 "--library", "Observability", "--header", "Modules/IO/File/file_utils.hpp"]
    directory, archives = install(work, suffix, arguments, headers,
                                  ARCHIVES[:-1] + ["build/features/UI/Accessibility"])
    for header in ("vault", "view", "menu"):
        stage(directory, f"Examples/beacon_vault/{header}.hpp")
    sources = [stage(directory, f"Examples/beacon_vault/{name}.cpp") for name in ("vault", "save", "view")]
    sources.append(stage(directory, "Test/Reference/test_beacon_vault_menu.cpp"))
    run_example(directory, sources, archives, "Vault menu passed.")


def verify_race(work, suffix):
    features = ["Multiplayer/Session", "Multiplayer/Matchmaking", "Multiplayer/Prediction",
                "Multiplayer/Synchronisation"]
    headers = ["Modules/Core/Errno/errno.hpp", "Modules/Engine/Entity/entity_registry.hpp"]
    headers.extend(f"Modules/{feature}/{feature.split('/')[1].lower()}.hpp"
                   for feature in features + ["Multiplayer/Replication"])
    directory, archives = install(work, suffix, features, headers,
                                  ["build/features/" + name for name in features])
    source = stage(directory, "Examples/multiplayer_race/main.cpp")
    run_example(directory, [source], archives, "Runners 12 and 36 drew 3-3 after correction.")


def verify_fox(work, suffix):
    headers = ["Modules/Core/Errno/errno.hpp", "Modules/Graphics/Animation/animation.hpp",
               "Modules/Graphics/Render2D/render2d.hpp", "Modules/Graphics/Renderer/renderer.hpp"]
    directory, archives = install(work, suffix, ["Graphics/Animation", "Graphics/Animation"],
                                  headers, ["build/features/Graphics/Animation"])
    for header in ("fox", "valley"):
        stage(directory, f"Examples/graphics_animation/{header}.hpp")
    sources = [stage(directory, "Examples/graphics_animation/main.cpp")]
    run_example(directory, sources, archives, "Verified 120 frames of run, jump and return to run.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--suffix", default="", help="LIBFT_ARCHIVE_SUFFIX used at build time")
    suffix = parser.parse_args().suffix
    if any(not (char.isalnum() or char in "_-") for char in suffix):
        parser.error("invalid archive suffix")
    with tempfile.TemporaryDirectory(dir=ROOT / "build", prefix="ek ") as work:
        verify_vault(Path(work) / "vault", suffix)
        verify_menu(Path(work) / "menu", suffix)
        verify_fox(Path(work) / "fox", suffix)
        verify_race(Path(work) / "race", suffix)
