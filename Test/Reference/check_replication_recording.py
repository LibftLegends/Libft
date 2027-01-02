"""Check the replication driver against an independent little-endian encoder."""

from pathlib import Path
import struct
import subprocess
import sys
import tempfile


def expected_stream():
    fields = [0] * 64
    for tick in range(1, 4097):
        changed = [(tick + index) % 64 for index in range(tick % 65)]
        for index in changed:
            fields[index] ^= tick * 123456789
        previous = tick - 1
        if previous % 256 == 0:
            previous = 0
            changed = list(range(64))
        mask = sum(1 << index for index in changed)
        yield struct.pack("<4Q", 2**64 - 1, previous, tick, mask)
        for index in sorted(changed):
            yield struct.pack("<Q", fields[index])


def check(program, path, command, status):
    result = subprocess.run([program, command, path], capture_output=True, timeout=30)
    if result.returncode != status or (status and result.stdout):
        raise RuntimeError(f"{command} returned {result.returncode}: {result.stdout!r} {result.stderr!r}")


def main(program):
    with tempfile.TemporaryDirectory(dir=program.parent) as directory:
        path = Path(directory) / "packets.bin"
        check(program, path, "record", 0)
        check(program, path, "record", 5)
        expected = b"".join(expected_stream())
        if path.read_bytes() != expected:
            raise ValueError("Unexpected packet encoding or recording overwritten")
        check(program, path, "replay", 0)
        for data, status in ((expected[:-1], 3), (expected + b"x", 4),
                             (b"\x00" + expected[1:], 3), (b"", 3)):
            path.write_bytes(data)
            check(program, path, "replay", status)
        print(f"Verified {len(expected)} bytes and rejected four invalid recordings")


if __name__ == "__main__":
    main(Path(sys.argv[1]).resolve(strict=True))
