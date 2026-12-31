"""Check the real borrowed vector lifecycle guard in separate consumer processes."""

import itertools
import os
from pathlib import Path
import subprocess
import sys


def main():
    program = Path(sys.argv[1]).resolve(strict=True)
    for operation, endpoint, state in itertools.product(
            ("navigate", "shortcut", "avoid", "perceive"), ("low", "high"), ("uninitialized", "destroyed")):
        result = subprocess.run([program, operation, endpoint, state], capture_output=True,
                                timeout=15, env=dict(os.environ, LIBFT_ABORT_DIAGNOSTICS="0"))
        code = 1 if state == "destroyed" else 0
        expected = f"lifecycle error: state={code} method=vector3::get_components".encode()
        if result.returncode != 77 or expected not in result.stderr:
            raise AssertionError((operation, endpoint, state, result.returncode, result.stderr))
    print("16 borrowed-vector lifecycle aborts verified.")


if __name__ == "__main__":
    main()
