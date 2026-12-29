"""Exercise Lanterns only inside a dedicated Xvfb server with JWM."""

import os
from pathlib import Path
import subprocess
import sys
import tempfile
import time


def wait_for(description, check):
    deadline = time.monotonic() + 15
    while time.monotonic() < deadline:
        value = check()
        if value:
            return value
        time.sleep(0.06)
    raise RuntimeError(f"Timed out waiting for {description}")


def find_window(root):
    for child in root.query_tree().children:
        if child.get_wm_name() == "Lanterns":
            return child
        found = find_window(child)
        if found:
            return found
    return None


def expected_rows(width, height, selected):
    viewport_height = width * 90 // 160
    border = (height - viewport_height) // 2
    horizontal = [column * 160 // width for column in range(width)]
    background = 0x182039
    labels = [
        ["##. #.. .#. #.#", "#.# #.. #.# #.#", "##. #.. ### .#.",
         "#.. #.. #.# .#.", "#.. ### #.# .#."],
        ["### #.# ### ###", "#.. #.# .#. .#.", "##. .#. .#. .#.",
         "#.. #.# .#. .#.", "### #.# ### .#."],
    ]
    rows = []
    for row in range(90):
        colors = [background] * 160
        for index, top in enumerate([26, 48]):
            if top <= row < top + 16:
                colors[56:104] = [result_color(index)] * 48
                if index == selected and top + 2 <= row < top + 14:
                    colors[58:60] = [background] * 2
                if top + 5 <= row < top + 10:
                    for offset, pixel in enumerate(labels[index][row - top - 5]):
                        if pixel == "#":
                            colors[72 + offset] = background
        rows.append(b"".join(colors[column].to_bytes(4, "little") for column in horizontal))
    padding = (0x080B18).to_bytes(4, "little") * width
    content = b"".join(rows[row * 90 // viewport_height] for row in range(viewport_height))
    return padding * border + content + padding * (height - viewport_height - border)


def result_color(index):
    return [0x69E3B2, 0xFFDC7C][index]


def check_menu(window, width, height, selected=0):
    from Xlib import X
    expected = expected_rows(width, height, selected)
    actual = None

    def matches():
        nonlocal actual
        size = window.get_geometry()
        if (size.width, size.height) != (width, height):
            return False
        actual = bytearray(window.get_image(0, 0, width, height, X.ZPixmap, 0xFFFFFF).data)
        actual[3::4] = bytes(width * height)
        return actual == expected

    try:
        wait_for(f"menu {width}x{height} selection {selected}", matches)
    except RuntimeError:
        if actual is not None:
            Path("build/lanterns-actual.bgrx").write_bytes(actual)
            difference = bytes(left ^ right for left, right in zip(expected, actual))
            Path("build/lanterns-diff.bgrx").write_bytes(difference)
        raise
    print(f"Matched {width}x{height} selection {selected}", flush=True)


def exercise(connection, game):
    from Xlib import X, XK
    from Xlib.ext import xtest
    window = wait_for("game window", lambda: find_window(connection.screen().root))

    def key(name):
        code = connection.keysym_to_keycode(XK.string_to_keysym(name))
        xtest.fake_input(connection, X.KeyPress, code)
        connection.sync()
        time.sleep(0.25)
        xtest.fake_input(connection, X.KeyRelease, code)
        connection.sync()
        time.sleep(0.25)

    def click(column, row, button=1):
        window.warp_pointer(column, row)
        xtest.fake_input(connection, X.ButtonPress, button)
        xtest.fake_input(connection, X.ButtonRelease, button)
        connection.sync()

    def check_play(width, height):
        center = width // 2
        middle = height // 2
        offset = round(11 * width / 160)
        check_menu(window, width, height)
        click(center, middle)
        click(center, middle + offset, 3)
        time.sleep(0.2)
        check_menu(window, width, height)
        click(center, middle - offset)
        wait_for("ship", lambda: window.get_image(center, middle, 1, 1, X.ZPixmap,
                 0xFFFFFF).data[:3] == bytes.fromhex("ffffff"))
        click(center, middle + offset)
        key("Escape")
        check_menu(window, width, height)

    check_play(1280, 720)
    for width, height in [(1920, 1080), (3840, 2160), (1280, 800)]:
        window.configure(width=width, height=height)
        connection.sync()
        check_play(width, height)
    key("space")
    check_play(4096, 2304)
    key("space")
    check_play(1280, 800)
    window.configure(width=1280, height=720)
    connection.sync()
    check_menu(window, 1280, 720)
    key("Return")
    wait_for("ship", lambda: window.get_image(640, 360, 1, 1, X.ZPixmap, 0xFFFFFF).data[:3]
             == bytes.fromhex("ffffff"))
    key("Right")
    wait_for("ship movement", lambda: window.get_image(640, 360, 1, 1, X.ZPixmap, 0xFFFFFF).data[:3]
             == bytes.fromhex("472c20"))
    key("Escape")
    check_menu(window, 1280, 720)
    key("Down")
    check_menu(window, 1280, 720, 1)
    key("Up")
    check_menu(window, 1280, 720)
    click(640, 448)
    if game.wait(timeout=10) != 0:
        raise RuntimeError("Game exited with an error")


def isolated():
    from Xlib import display
    connection = display.Display()
    with tempfile.TemporaryDirectory() as directory:
        config = Path(directory) / "jwm.xml"
        config.write_text("<JWM><Desktops width='1' height='1'/></JWM>")
        manager = subprocess.Popen(["jwm", "-f", str(config)])
        try:
            root = connection.screen().root
            atom = connection.intern_atom("_NET_SUPPORTING_WM_CHECK")
            wait_for("JWM", lambda: root.get_full_property(atom, 0))
            game = subprocess.Popen(["./build/lanterns-window"])
            try:
                exercise(connection, game)
            finally:
                if game.poll() is None:
                    game.terminate()
                    game.wait(timeout=10)
        finally:
            manager.terminate()
            manager.wait(timeout=10)
            connection.close()


if __name__ == "__main__":
    if len(sys.argv) == 1:
        os.execvp("xvfb-run", ["xvfb-run", "-a", "-s", "-screen 0 4096x2304x24 -nolisten tcp",
                               sys.executable, __file__, "--isolated"])
    if sys.argv[1:] != ["--isolated"] or "xvfb-run." not in os.environ.get("XAUTHORITY", ""):
        raise SystemExit("Run without arguments to create a dedicated Xvfb server")
    isolated()
