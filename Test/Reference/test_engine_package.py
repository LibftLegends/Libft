"""Build the headless Vault in a fresh directory with an explicit public kit."""

import argparse
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[2]
HEADERS = {
    "Concurrency/PThread": "mutex pt_buffer pthread recursive_mutex recursive_mutex_helpers",
    "Core/Basic": "basic class_nullptr limits",
    "Core/CPP_class": "class_string",
    "Core/Errno": "errno errno_lifecycle",
    "Core/Template": "constructor map move pair pointer_allocation shared_ptr vector",
    "Engine/Simulation": "simulation",
    "Engine/Transform": "transform",
    "Game/Inventory": "inventory item",
    "Graphics/Camera": "camera",
    "Graphics/Render2D": "render2d",
    "Graphics/Render3D": "render3d",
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


def verify(directory, suffix):
    for group, names in HEADERS.items():
        for name in names.split():
            stage(directory, f"Modules/{group}/{name}.hpp")
    for header in ("vault", "view"):
        stage(directory, f"Examples/beacon_vault/{header}.hpp")
    sources = [stage(directory, f"Examples/beacon_vault/{name}.cpp")
               for name in ("main", "vault", "save", "view")]
    archives = [stage(directory, f"{name}{suffix}.a") for name in ARCHIVES]
    compiler = shlex.split(os.environ.get("CXX", "g++"))
    libraries = ["-pthread", "-lz"]
    if os.name == "nt":
        libraries.extend(["-lws2_32", "-lgdi32", "-lwinmm", "-ldbghelp", "-lopengl32"])
    else:
        libraries.append("-ldl")
    program = directory / ("vault.exe" if os.name == "nt" else "vault")
    env = os.environ.copy()
    for name in ("CPATH", "CPLUS_INCLUDE_PATH", "C_INCLUDE_PATH"):
        env.pop(name, None)
    subprocess.run([*compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                    *sources, *archives, *libraries, "-o", program.name],
                   cwd=directory, env=env, check=True, timeout=300)
    result = subprocess.run([program], cwd=directory, check=True, timeout=120,
                            stdout=subprocess.PIPE, text=True)
    if result.stdout.strip() != "Both routes passed.":
        raise AssertionError(result.stdout)
    print(result.stdout.strip())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--suffix", default="", help="LIBFT_ARCHIVE_SUFFIX used at build time")
    suffix = parser.parse_args().suffix
    if any(not (char.isalnum() or char in "_-") for char in suffix):
        parser.error("invalid archive suffix")
    with tempfile.TemporaryDirectory(dir=ROOT / "build", prefix="vault kit ") as work:
        verify(Path(work), suffix)
