"""Check the shared color and depth example in a private virtual X server."""

import os
import select
import subprocess
import sys
import time

from test_lanterns_window import wait_for


def exercise():
    from Xlib import X, XK, display
    from Xlib.ext import xtest

    connection = display.Display()
    root = connection.screen().root
    game = subprocess.Popen(["stdbuf", "-oL", "./build/cube-window"],
                            stdout=subprocess.PIPE, text=True)
    try:
        def find():
            return next((child for child in root.query_tree().children
                         if child.get_wm_name() == "Depth"), None)

        window = wait_for("cube window", find)

        def key(name):
            code = connection.keysym_to_keycode(XK.string_to_keysym(name))
            xtest.fake_input(connection, X.KeyPress, code)
            connection.sync()
            time.sleep(0.2)
            xtest.fake_input(connection, X.KeyRelease, code)
            connection.sync()

        def sample(column, row):
            data = window.get_image(column, row, 1, 1, X.ZPixmap, 0xFFFFFF).data
            return int.from_bytes(data[:3], "little")

        def click(column, row, expected):
            window.warp_pointer(column, row)
            xtest.fake_input(connection, X.ButtonPress, 1)
            xtest.fake_input(connection, X.ButtonRelease, 1)
            connection.sync()
            if not select.select([game.stdout], [], [], 5)[0]:
                raise RuntimeError(f"No response to {expected} click")
            line = game.stdout.readline().strip()
            if expected == "Background":
                if line != expected:
                    raise RuntimeError(line)
            else:
                tokens = line.split()
                if len(tokens) != 5 or tokens[:2] != [expected, "hit"]:
                    raise RuntimeError(line)
                horizontal, vertical, depth = map(float, tokens[2:])
                if not (horizontal == vertical == 0.0 and 1.0 <= depth <= 1.733):
                    raise RuntimeError(line)
            print(line)

        wait_for("crosshair", lambda: sample(481, 271) == 0xFFFFFF)
        click(481, 271, "Perspective")
        click(5, 5, "Background")
        key("space")
        click(481, 271, "Orthographic")
        window.configure(width=1101, height=543)
        connection.sync()
        wait_for("side bars", lambda: sample(0, 0) == 0x080D1B)
        wait_for("resized crosshair", lambda: sample(550, 271) == 0xFFFFFF)
        click(550, 271, "Orthographic")
        click(0, 0, "Background")
        key("Escape")
        if game.wait(timeout=10) != 0:
            raise RuntimeError("Unexpected game exit")
    finally:
        if game.poll() is None:
            game.terminate()
            game.wait(timeout=10)
        connection.close()


if __name__ == "__main__":
    if len(sys.argv) == 1:
        os.execvp("xvfb-run", ["xvfb-run", "-a", "-s", "-screen 0 2048x1200x24 -nolisten tcp",
                               sys.executable, __file__, "--isolated"])
    if sys.argv[1:] != ["--isolated"] or "xvfb-run." not in os.environ.get("XAUTHORITY", ""):
        raise SystemExit("Run without arguments to create a dedicated Xvfb server")
    exercise()
