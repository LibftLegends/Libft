"""Create, build and import sprites into standalone Libft games."""

import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile


HERE = Path(__file__).resolve().parent
PROJECT_VERSION = 1
MAX_PIXELS = 1024 * 1024


def create(destination, suffix):
    if destination.exists() or destination.is_symlink():
        raise ValueError(f"Destination already exists: {destination}")
    if not re.fullmatch(r"[a-zA-Z0-9_-]*", suffix):
        raise ValueError("Invalid archive suffix")
    installer = HERE.parent.parent.parent / "tools/install_engine_kit.py"
    if not installer.is_file() or not (HERE / "main.cpp.in").is_file():
        raise ValueError("Run new from the Libft checkout")
    destination.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=destination.parent) as temp:
        stage = Path(temp) / "game"
        stage.mkdir()
        subprocess.run([sys.executable, "-B", str(installer), str(stage / "kit"),
                        "Graphics/RenderTarget", "--library", "GPGR", "--library", "DUMB",
                        "--header", "Modules/Backends/GPGR/ft_gpu_canvas.hpp",
                        "--header", "Modules/Backends/GPGR/ft_gpu_window.hpp",
                        "--suffix", suffix], check=True)
        (stage / "assets").mkdir()
        shutil.copyfile(HERE / "main.cpp.in", stage / "main.cpp")
        shutil.copyfile(HERE / "project.py", stage / "project.py")
        shutil.copyfile(HERE / "starter.md", stage / "README.md")
        (stage / "game.json").write_text(json.dumps({"format": PROJECT_VERSION,
            "platform": sys.platform}, indent=2) + "\n", encoding="utf-8")
        (stage / ".gitignore").write_text("/build/\n", encoding="utf-8")
        if destination.exists() or destination.is_symlink():
            raise ValueError("Destination appeared during creation")
        stage.rename(destination)


def validate_project(root):
    metadata = json.loads((root / "game.json").read_text(encoding="utf-8"))
    if not isinstance(metadata, dict) or metadata.get("format") != PROJECT_VERSION:
        raise ValueError("Unsupported game.json format")
    return metadata


def import_sprite(root, source, name):
    validate_project(root)
    if not re.fullmatch(r"[a-z][a-z0-9_]{0,62}", name):
        raise ValueError("Use a lowercase asset name starting with a letter, up to 63 characters")
    assets = root / "assets"
    if not assets.is_dir() or assets.resolve() != root.resolve() / "assets":
        raise ValueError("Expected a local assets directory")
    destination = assets / f"sprite_{name}.hpp"
    if destination.exists() or destination.is_symlink():
        raise ValueError(f"Asset already exists: {destination}")
    try:
        from PIL import Image
    except ImportError as error:
        raise ValueError("Sprite import requires Pillow") from error
    with Image.open(source, formats=("PNG", "BMP", "PPM")) as image:
        if image.width * image.height > MAX_PIXELS or max(image.size) > 16384:
            raise ValueError("Image exceeds the sprite limit")
        if getattr(image, "n_frames", 1) != 1:
            raise ValueError("Use one static image or a sprite sheet")
        rgba = image.convert("RGBA").tobytes()
        width, height = image.size
    with tempfile.TemporaryDirectory(dir=assets) as temp:
        pending = Path(temp) / "sprite.hpp"
        with pending.open("w", encoding="ascii", newline="\n") as output:
            output.write('#pragma once\n#include "Modules/Graphics/Render2D/render2d.hpp"\n')
            output.write(f"inline constexpr uint32_t asset_pixels_{name}[] = {{\n")
            for offset in range(0, len(rgba), 4):
                red, green, blue, alpha = rgba[offset:offset + 4]
                output.write(f"0x{alpha:02x}{red:02x}{green:02x}{blue:02x}U,")
                if offset % 32 == 28:
                    output.write("\n")
            output.write("\n};\n")
            output.write(f"inline constexpr ft_sprite_view sprite_{name} = "
                         f"{{asset_pixels_{name}, {width * height}U, "
                         f"{{{width}, {height}}}, {width}U}};\n")
        os.link(pending, destination)
    return destination


def build(root, check):
    if validate_project(root).get("platform") != sys.platform:
        raise ValueError("Build with a kit for this platform")
    kit = root / "kit"
    manifest = json.loads((kit / "kit.json").read_text(encoding="utf-8"))
    archives = manifest.get("archives") if isinstance(manifest, dict) else None
    if not isinstance(archives, list) or not archives:
        raise ValueError("Missing kit archives")
    for path in archives:
        if (not isinstance(path, str) or not re.fullmatch(r"(?:[a-zA-Z0-9_-]+/)+[\w-]+\.a", path)
                or not (kit / path).is_file() or (kit / path).resolve() != kit.resolve() / path):
            raise ValueError(f"Invalid kit archive: {path}")
    libs = [str(Path("kit") / path) for path in archives]
    if sys.platform != "darwin":
        libs = ["-Wl,--start-group", *libs, "-Wl,--end-group"]
    libs.extend(["-pthread", "-lz"])
    if os.name == "nt":
        libs.extend(["-lws2_32", "-lgdi32", "-lwinmm", "-ldbghelp", "-lopengl32"])
    elif sys.platform == "darwin":
        libs.extend(["-framework", "OpenGL", "-framework", "Cocoa"])
    else:
        libs.extend(["-lX11", "-lGL", "-ldl"])
    folder = root / "build"
    folder.mkdir(exist_ok=True)
    if folder.resolve() != root.resolve() / "build":
        raise ValueError("Expected a local build directory")
    program = folder / ("game.exe" if os.name == "nt" else "game")
    with tempfile.TemporaryDirectory(dir=folder) as temp:
        pending = Path(temp).resolve() / program.name
        subprocess.run([os.environ.get("CXX", "g++"), "-std=c++17", "-Wall", "-Wextra",
                        "-Werror", "-O2", "-Ikit", "main.cpp", *libs, "-o", str(pending)],
                       cwd=root, check=True)
        pending.replace(program)
    if check:
        subprocess.run([str(program.resolve()), "--check"], cwd=root, check=True, timeout=30)
    return program


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    new = commands.add_parser("new", help="Install a game kit into a new directory")
    new.add_argument("destination", type=Path)
    new.add_argument("--suffix", default="")
    sprite = commands.add_parser("import", help="Convert one sprite to a C++ header")
    sprite.add_argument("source", type=Path)
    sprite.add_argument("--name", default="player")
    for command in ("build", "check"):
        commands.add_parser(command, help="Build the game" + (" and run --check" if command == "check" else ""))
    args = parser.parse_args()
    try:
        if args.command == "new":
            create(args.destination.absolute(), args.suffix)
            print(args.destination)
        elif args.command == "import":
            print(import_sprite(HERE, args.source, args.name))
        else:
            print(build(HERE, args.command == "check"))
    except (ValueError, OSError, subprocess.SubprocessError) as error:
        parser.exit(1, f"Project command failed: {error}\n")


if __name__ == "__main__":
    main()
