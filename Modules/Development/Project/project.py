"""Create and test standalone Libft games and import game assets."""

import argparse
import csv
import json
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys
import tempfile


HERE = Path(__file__).resolve().parent
PROJECT_VERSION = 1
MAX_PIXELS = 1024 * 1024


def create(destination, suffix, headless=False, extra_features=()):
    if destination.exists() or destination.is_symlink():
        raise ValueError(f"Destination already exists: {destination}")
    if not re.fullmatch(r"[a-zA-Z0-9_-]*", suffix):
        raise ValueError("Invalid archive suffix")
    for feature in extra_features:
        if not re.fullmatch(r"[A-Za-z0-9_]+/[A-Za-z0-9_]+", feature):
            raise ValueError(f"Expected a feature such as Engine/WorldTime, got {feature!r}")
    installer = HERE.parent.parent.parent / "tools/install_engine_kit.py"
    if not installer.is_file() or not (HERE / "main.cpp.in").is_file():
        raise ValueError("Run new from the Libft checkout")
    destination.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=destination.parent) as temp:
        stage = Path(temp) / "game"
        stage.mkdir()
        template = "main.cpp.in"
        features = ["Graphics/RenderTarget", *extra_features,
                    "--library", "GPGR", "--library", "DUMB",
                    "--header", "Modules/Graphics/Mesh/mesh.hpp",
                    "--header", "Modules/Backends/GPGR/ft_gpu_canvas.hpp",
                    "--header", "Modules/Backends/GPGR/ft_gpu_window.hpp"]
        if headless:
            template = "headless.cpp.in"
            features = ["Development/Headless", *extra_features]
        subprocess.run([sys.executable, "-B", str(installer), str(stage / "kit"),
                        *features, "--suffix", suffix], check=True)
        (stage / "assets").mkdir()
        shutil.copyfile(HERE / template, stage / "main.cpp")
        shutil.copyfile(HERE / "scenario.hpp.in", stage / "scenario.hpp")
        shutil.copyfile(HERE / "project.py", stage / "project.py")
        shutil.copyfile(HERE / "starter.md", stage / "README.md")
        (stage / "game.json").write_text(json.dumps({"format": PROJECT_VERSION,
            "platform": sys.platform, "headless": headless}, indent=2) + "\n", encoding="utf-8")
        (stage / ".gitignore").write_text("/build/\n", encoding="utf-8")
        if destination.exists() or destination.is_symlink():
            raise ValueError("Destination appeared during creation")
        stage.rename(destination)


def validate_project(root):
    metadata = json.loads((root / "game.json").read_text(encoding="utf-8"))
    if not isinstance(metadata, dict) or metadata.get("format") != PROJECT_VERSION:
        raise ValueError("Unsupported game.json format")
    return metadata


def asset_destination(root, name, kind):
    validate_project(root)
    if not re.fullmatch(r"[a-z][a-z0-9_]{0,62}", name):
        raise ValueError("Use a lowercase asset name starting with a letter, up to 63 characters")
    assets = root / "assets"
    if not assets.is_dir() or assets.resolve() != root.resolve() / "assets":
        raise ValueError("Expected a local assets directory")
    destination = assets / f"{kind}_{name}.hpp"
    if destination.exists() or destination.is_symlink():
        raise ValueError(f"Asset already exists: {destination}")
    return destination


def import_mesh(root, source, name):
    destination = asset_destination(root, name, "mesh")
    if source.stat().st_size > 8 * MAX_PIXELS:
        raise ValueError("OBJ exceeds 8 MiB")
    vertices = []
    indices = []
    with source.open(encoding="utf-8-sig") as stream:
        for line_number, line in enumerate(stream, 1):
            words = line.partition("#")[0].split()
            if not words or words[0] in ("o", "g", "s"):
                continue
            if words[0] == "v" and len(words) == 4:
                point = tuple(map(float, words[1:]))
                if not all(abs(value) <= 3.4028234663852886e38 for value in point):
                    raise ValueError(f"Vertex outside float range at line {line_number}")
                vertices.append(point)
            elif words[0] == "f" and len(words) == 4:
                for word in words[1:]:
                    index = int(word)
                    if not index or abs(index) > len(vertices):
                        raise ValueError(f"Unknown vertex at line {line_number}")
                    indices.append(index - 1 if index > 0 else len(vertices) + index)
            else:
                raise ValueError(f"Expected position-only triangulated OBJ at line {line_number}")
    if not indices:
        raise ValueError("OBJ needs at least one triangle")
    with tempfile.TemporaryDirectory(dir=destination.parent) as temp:
        pending = Path(temp) / destination.name
        with pending.open("w", encoding="ascii") as output:
            output.write('#pragma once\n#include "Modules/Graphics/Mesh/mesh.hpp"\n')
            output.write(f"inline constexpr ft_render_position mesh_{name}_vertices[] = {{\n")
            for point in vertices:
                output.write("    {" + ", ".join(map(repr, point)) + "},\n")
            output.write(f"}};\ninline constexpr uint32_t mesh_{name}_indices[] = {{\n")
            for start in range(0, len(indices), 12):
                output.write("    " + ", ".join(map(str, indices[start:start + 12])) + ",\n")
            output.write(f"}};\ninline constexpr ft_mesh_view mesh_{name} = {{"
                         f"mesh_{name}_vertices, {len(vertices)}U, mesh_{name}_indices, {len(indices)}U}};\n")
        os.link(pending, destination)
    return destination


def import_au(root, source, name):
    import struct

    destination = asset_destination(root, name, "au")
    if not 24 <= source.stat().st_size <= 8 * MAX_PIXELS:
        raise ValueError("Expected a complete AU file up to 8 MiB")
    data = source.read_bytes()
    magic, offset, length, encoding, rate, channels = struct.unpack_from(">6I", data)
    width = {1: 1, 3: 2, 4: 3, 27: 1}.get(encoding)
    if (magic != 0x2e736e64 or not 24 <= offset <= len(data) or not width
            or not rate or channels not in (1, 2)):
        raise ValueError("Unsupported AU header")
    if length == 0xffffffff:
        length = len(data) - offset
    stride = width * channels
    if not length or length > len(data) - offset or length % stride:
        raise ValueError("Incomplete AU data")
    with tempfile.TemporaryDirectory(dir=destination.parent) as temp:
        pending = Path(temp) / destination.name
        with pending.open("w", encoding="ascii") as output:
            output.write("#pragma once\n#include <cstdint>\n")
            output.write(f"inline constexpr uint32_t au_{name}_rate = {rate}U;\n")
            output.write(f"inline constexpr uint32_t au_{name}_frames = {length // stride}U;\n")
            output.write(f"inline constexpr uint8_t au_{name}[] = {{\n")
            for start in range(0, offset + length, 32):
                output.write(",".join(map(str, data[start:min(start + 32, offset + length)])) + ",\n")
            output.write("};\n")
        os.link(pending, destination)
    return destination


def import_data(root, source, name, kind):
    import struct
    import wave

    if kind not in ("tiles", "pcm"):
        raise ValueError("Expected tiles or pcm")
    destination = asset_destination(root, name, kind)
    if source.stat().st_size > 8 * MAX_PIXELS:
        raise ValueError("Input exceeds the import limit")
    if kind == "tiles":
        rows = []
        width = 0
        with source.open(newline="", encoding="utf-8-sig") as stream:
            for row in csv.reader(stream, strict=True):
                if not width:
                    width = len(row)
                if not width or len(row) != width or (len(rows) + 1) * width > MAX_PIXELS:
                    raise ValueError("Expected a bounded rectangular tile layer")
                values = [int(value, 10) for value in row]
                if any(value < 0 or value > 65535 for value in values):
                    raise ValueError("Tile IDs must be in 0..65535")
                rows.append(values)
        if not rows:
            raise ValueError("Empty tile layer")
        dimensions = {"width": width, "height": len(rows)}
        samples = (value for row in rows for value in row)
        storage = "uint16_t"
    else:
        try:
            with wave.open(str(source), "rb") as stream:
                frames = stream.getnframes()
                channels = stream.getnchannels()
                if (stream.getsampwidth() != 2 or channels not in (1, 2)
                        or not 0 < frames <= MAX_PIXELS or stream.getframerate() <= 0):
                    raise ValueError("Expected a PCM16 mono or stereo WAV")
                dimensions = {"rate": stream.getframerate(), "frames": frames}
                data = stream.readframes(frames)
                if len(data) != frames * channels * 2:
                    raise ValueError("Incomplete audio")
        except (wave.Error, EOFError) as error:
            raise ValueError("Invalid WAV") from error
        samples = (value for (value,) in struct.iter_unpack("<h", data)
                   for _ in range(3 - channels))
        storage = "int16_t"
    with tempfile.TemporaryDirectory(dir=destination.parent) as temp:
        pending = Path(temp) / destination.name
        with pending.open("w", encoding="utf-8") as output:
            output.write("#pragma once\n#include <cstdint>\n")
            for key, value in dimensions.items():
                output.write(f"inline constexpr uint32_t {kind}_{name}_{key} = {value}U;\n")
            output.write(f"inline constexpr {storage} {kind}_{name}[] = {{\n")
            for index, value in enumerate(samples):
                output.write(f"{value},")
                if index % 16 == 15:
                    output.write("\n")
            output.write("\n};\n")
        os.link(pending, destination)
    return destination


def import_sprite(root, source, name):
    destination = asset_destination(root, name, "sprite")
    assets = destination.parent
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


def compiler_command():
    command = os.environ.get("CXX", "g++")
    compiler = [command] if os.path.isfile(command) else shlex.split(command)
    if not compiler or not compiler[0]:
        raise ValueError("Expected a compiler in CXX")
    return compiler


def link_options(archives, headers, headless, platform):
    libs = [str(Path("kit") / path) for path in archives]
    if platform != "darwin":
        libs = ["-Wl,--start-group", *libs, "-Wl,--end-group"]
    libs.extend(["-pthread", "-lz"])
    if headless:
        if platform == "win32":
            libs.extend(["-lws2_32", "-ldbghelp"])
    elif platform == "win32":
        libs.extend(["-lws2_32", "-lgdi32", "-lwinmm", "-ldbghelp", "-lopengl32"])
    elif platform == "darwin":
        libs.extend(["-framework", "OpenGL", "-framework", "Cocoa", "-lobjc"])
    else:
        libs.extend(["-lX11", "-lGL", "-ldl"])
    if not isinstance(headers, list):
        raise ValueError("Invalid kit header list")
    if "Modules/Audio/Device/device.hpp" in headers:
        if platform == "win32":
            if "-lwinmm" not in libs:
                libs.append("-lwinmm")
        elif platform == "darwin":
            libs.extend(["-framework", "AudioToolbox"])
        else:
            libs.append("-lasound")
    return libs


def build(root, check):
    metadata = validate_project(root)
    if metadata.get("platform") != sys.platform:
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
    flags = manifest.get("compile_flags", [])
    if flags not in ([], ["-DGAME_USE_VOXEL_REGION_BACKEND=1"]):
        raise ValueError("Unsupported kit compile flags")
    libs = link_options(archives, manifest.get("headers", []), metadata.get("headless"), sys.platform)
    folder = root / "build"
    folder.mkdir(exist_ok=True)
    if folder.resolve() != root.resolve() / "build":
        raise ValueError("Expected a local build directory")
    program = folder / ("game.exe" if os.name == "nt" else "game")
    with tempfile.TemporaryDirectory(dir=folder) as temp:
        pending = Path(temp).resolve() / program.name
        subprocess.run([*compiler_command(), "-std=c++17", "-Wall", "-Wextra",
                        "-Werror", "-O2", "-Ikit", *flags, "main.cpp", *libs, "-o", str(pending)],
                       cwd=root, check=True)
        pending.replace(program)
    if check:
        subprocess.run([str(program.resolve()), "--check"], cwd=root, check=True, timeout=30)
    return program


def valid_words(values):
    return (isinstance(values, list) and 1 <= len(values) <= 100000
            and all(type(value) is int and 0 <= value < 2**64 for value in values))


def run_scenario(root, source, record=None):
    if source.stat().st_size > 8 * MAX_PIXELS:
        raise ValueError("Scenario exceeds 8 MiB")
    data = json.loads(source.read_text(encoding="utf-8"))
    if not isinstance(data, dict) or not valid_words(data.get("inputs")):
        raise ValueError("Provide 1 to 100000 unsigned 64-bit input masks")
    inputs = data["inputs"]
    seed = data.get("seed", 42)
    if not valid_words([seed]):
        raise ValueError("Expected an unsigned 64-bit seed")
    if record is None:
        if (type(data.get("format")) is not int or data["format"] != 1
                or not valid_words(data.get("digests"))
                or len(data["digests"]) != len(inputs)):
            raise ValueError("Expected one recorded digest per tick and replay format 1")
    elif record.exists() or record.is_symlink():
        raise ValueError("Replay destination already exists")
    program = build(root, False)
    request = f"{seed} {len(inputs)}\n" + "\n".join(map(str, inputs)) + "\n"
    result = subprocess.run([str(program.resolve()), "--scenario"], cwd=root,
                            input=request, text=True, stdout=subprocess.PIPE,
                            check=True, timeout=30)
    actual = [int(value) for value in result.stdout.split()]
    if not valid_words(actual) or len(actual) != len(inputs):
        raise ValueError("Game must return one unsigned digest per tick")
    if record is None:
        for tick, (expected, observed) in enumerate(zip(data["digests"], actual)):
            if expected != observed:
                raise ValueError(f"Replay differs at tick {tick}: expected {expected}, got {observed}")
    else:
        with tempfile.TemporaryDirectory(dir=record.parent) as temp:
            pending = Path(temp) / "record.json"
            replay = {"format": 1, "seed": seed, "inputs": inputs, "digests": actual}
            pending.write_bytes(json.dumps(replay).encode("ascii") + b"\n")
            os.link(pending, record)
    return len(inputs)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    new = commands.add_parser("new", help="Install a game kit into a new directory")
    new.add_argument("destination", type=Path)
    new.add_argument("--suffix", default="")
    new.add_argument("--headless", action="store_true")
    new.add_argument("--feature", action="append", default=[], metavar="DOMAIN/NAME",
                     help="Include another prebuilt feature and its public headers (repeatable)")
    scenario = commands.add_parser("scenario", help="Run input masks and record tick digests")
    scenario.add_argument("source", type=Path)
    scenario.add_argument("--record", required=True, type=Path)
    replay = commands.add_parser("replay", help="Check all tick digests in a recording")
    replay.add_argument("source", type=Path)
    for kind in ("tiles", "pcm", "au", "mesh"):
        importer = commands.add_parser(kind, help=f"Convert {kind} to a C++ header")
        importer.add_argument("source", type=Path)
        importer.add_argument("--name", required=True)
    sprite = commands.add_parser("import", help="Convert one sprite to a C++ header")
    sprite.add_argument("source", type=Path)
    sprite.add_argument("--name", default="player")
    for command in ("build", "check"):
        commands.add_parser(command, help="Build the game" + (" and run --check" if command == "check" else ""))
    args = parser.parse_args()
    try:
        if args.command == "new":
            create(args.destination.absolute(), args.suffix, args.headless, args.feature)
            print(args.destination)
        elif args.command in ("scenario", "replay"):
            count = run_scenario(HERE, args.source, getattr(args, "record", None))
            print(f"{args.command} passed for {count} ticks")
        elif args.command == "mesh":
            print(import_mesh(HERE, args.source, args.name))
        elif args.command == "au":
            print(import_au(HERE, args.source, args.name))
        elif args.command in ("tiles", "pcm"):
            print(import_data(HERE, args.source, args.name, args.command))
        elif args.command == "import":
            print(import_sprite(HERE, args.source, args.name))
        else:
            print(build(HERE, args.command == "check"))
    except (ValueError, OSError, csv.Error, subprocess.SubprocessError) as error:
        parser.exit(1, f"Project command failed: {error}\n")


if __name__ == "__main__":
    main()
