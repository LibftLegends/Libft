"""Check Beacon Vault in a private virtual X server."""

import os
import tempfile
from pathlib import Path
import subprocess
import sys
import time

from test_lanterns_window import wait_for


def exercise():
    from Xlib import X, XK, display
    from Xlib.ext import xtest

    connection = display.Display()
    root = connection.screen().root
    directory = tempfile.TemporaryDirectory()
    checkpoint = Path(directory.name) / "room.sav"
    game = subprocess.Popen(["./build/vault-window", checkpoint])
    try:
        def find():
            return next((child for child in root.query_tree().children
                         if child.get_wm_name() == "Beacon Vault"), None)

        window = wait_for("vault window", find)

        def key(name):
            code = connection.keysym_to_keycode(XK.string_to_keysym(name))
            xtest.fake_input(connection, X.KeyPress, code)
            connection.sync()
            time.sleep(0.2)
            xtest.fake_input(connection, X.KeyRelease, code)
            connection.sync()
            time.sleep(0.1)

        def sample(column, row):
            data = window.get_image(column, row, 1, 1, X.ZPixmap, 0xFFFFFF).data
            return int.from_bytes(data[:3], "little")

        def menu():
            return sample(277, 67) == 0x66F0D4

        def picture():
            return window.get_image(0, 0, 960, 540, X.ZPixmap, 0xFFFFFF).data

        wait_for("menu", menu)
        key("Return")
        wait_for("game", lambda: not menu())
        start = picture()
        key("Left")
        moved = picture()
        if start == moved:
            raise RuntimeError("Movement did not change the frame")
        key("Escape")
        wait_for("pause", menu)
        key("Down")
        key("Return")
        wait_for("save", checkpoint.exists)
        if int(checkpoint.read_bytes()[4:8]) >= 1000:
            raise RuntimeError("Save missed the movement")
        key("Down")
        key("Down")
        key("Return")
        wait_for("restart", lambda: picture() == start)
        key("Escape")
        key("Down")
        key("Down")
        key("Return")
        wait_for("restored frame", lambda: picture() == moved)
        window.configure(width=1100, height=540)
        connection.sync()
        wait_for("side bars", lambda: sample(0, 0) == 0x080B18)
        key("Escape")
        wait_for("resized menu", lambda: sample(347, 67) == 0x66F0D4)
        key("Up")
        key("Return")
        if game.wait(timeout=10) != 0:
            raise RuntimeError("Unexpected game exit")
    finally:
        if game.poll() is None:
            game.terminate()
            game.wait(timeout=10)
        connection.close()
        directory.cleanup()


if __name__ == "__main__":
    if len(sys.argv) == 1:
        os.execvp("xvfb-run", ["xvfb-run", "-a", "-s", "-screen 0 2048x1200x24 -nolisten tcp",
                               sys.executable, __file__, "--isolated"])
    if sys.argv[1:] != ["--isolated"] or "xvfb-run." not in os.environ.get("XAUTHORITY", ""):
        raise SystemExit("Run without arguments to create a dedicated Xvfb server")
    exercise()
