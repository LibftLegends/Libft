"""Check the interactive crowd in a private virtual X server."""

import os
import re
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
    game = subprocess.Popen(["stdbuf", "-oL", "./build/crowd-window"],
                            stdout=subprocess.PIPE, text=True)
    try:
        def find():
            return next((child for child in root.query_tree().children
                         if child.get_wm_name() == "Crowd"), None)

        window = wait_for("crowd window", find)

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

        def actor(column, row, expected):
            window.warp_pointer(column, row)
            xtest.fake_input(connection, X.ButtonPress, 1)
            xtest.fake_input(connection, X.ButtonRelease, 1)
            connection.sync()
            if not select.select([game.stdout], [], [], 5)[0]:
                raise RuntimeError(f"No stats for actor {expected}")
            line = game.stdout.readline().strip()
            result = re.fullmatch(r"Actor (\d+) health (\d+) energy (\d+) cooldown (\d+) attacks (\d+)", line)
            if result is None:
                raise RuntimeError(line)
            identity, health, energy, cooldown, attacks = map(int, result.groups())
            if (identity != expected or not 1 <= health <= 100 or not 0 <= energy <= 60
                    or not 0 <= cooldown <= 30 or attacks < 0):
                raise RuntimeError(line)
            print(line)

        def target(index, extent):
            # Aim at the middle of the motion range and wait until the
            # opaque interior reaches it, avoiding the translucent rim.
            origin_x = 20 + index % 125 * 15
            origin_y = 19 + index // 125 * 13
            column = origin_x + 3 + extent // 2
            row = origin_y + 2 + extent // 2
            wait_for("visible actor", lambda: sample(column, row) in (0x69E3B2, 0xFF815C))
            actor(column, row, index + 1)

        wait_for("first frame", lambda: sample(0, 0) == 0x182039)
        target(0, 8)
        target(9999, 8)
        key("space")
        # No 8x8 tile reaches this column in the last slot.
        wait_for("large tiles", lambda: sample(1894, 1056) != 0x182039)
        target(9999, 16)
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
