"""Check the Linux ALSA playback backend against the ALSA file and null plugins."""

import argparse
import os
from pathlib import Path
import struct
import subprocess
from tempfile import TemporaryDirectory
import wave


def verify_playback(probe, directory, channels, frames):
    data = b"".join(struct.pack("<H", (sample * 179 + 12345) % 65536)
                    for sample in range(frames * channels))
    wav_path = directory / "clip.wav"
    with wave.open(str(wav_path), "wb") as clip:
        clip.setnchannels(channels)
        clip.setsampwidth(2)
        clip.setframerate(48000)
        clip.writeframes(data)
    captured = directory / "captured.pcm"
    config = directory / "alsa.conf"
    config.write_text('pcm.audit_null { type null }\n'
                      'pcm.!default {\n'
                      '    type file\n'
                      '    slave.pcm "audit_null"\n'
                      '    file "captured.pcm"\n'
                      '    format "raw"\n'
                      '}\n', encoding="ascii")
    subprocess.run([probe, wav_path], cwd=directory, timeout=10, check=True,
                   env={**os.environ, "ALSA_CONFIG_PATH": str(config)})
    actual = captured.read_bytes()
    expected = data + data
    if actual != expected:
        raise AssertionError(f"{channels}-channel capture differs from the two expected plays "
                             f"({len(actual)} bytes captured, {len(expected)} expected)")
    print(f"ALSA captured two exact {frames}-frame plays with {channels} channel(s)")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("probe", type=Path)
    probe = parser.parse_args().probe.resolve(strict=True)
    for channels, frames in ((1, 1033), (2, 1035)):
        with TemporaryDirectory(prefix="libft-alsa-") as directory:
            verify_playback(probe, Path(directory), channels, frames)


if __name__ == "__main__":
    main()
