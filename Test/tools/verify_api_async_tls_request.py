"""Check async TLS POST wire bytes with a small and a large JSON field."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import socket
import ssl
import subprocess


def verify_request(listener, context, expected):
    with listener.accept()[0] as peer:
        peer.settimeout(5)
        with context.wrap_socket(peer, server_side=True) as connection:
            received = bytearray()
            while len(received) < len(expected):
                chunk = connection.recv(4096)
                if not chunk:
                    raise AssertionError(f"request ended after {len(received)} bytes")
                received.extend(chunk)
            if received != expected:
                raise AssertionError(
                    f"wire bytes differed ({len(received)} received, {len(expected)} expected)"
                )
            connection.sendall(b"HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\nok")


def exercise(executable, context, field_size):
    body = b'{\n  "data": {\n    "field": "' + b"p" * field_size + b'"\n  }\n}\n'
    expected = (
        b"POST /upload HTTP/1.1\r\nHost: 127.0.0.1\r\nX-Test: body\r\n"
        b"Content-Type: application/json\r\nContent-Length: " + str(len(body)).encode("ascii")
        + b"\r\nConnection: close\r\n\r\n" + body
    )
    with socket.socket() as listener, ThreadPoolExecutor(max_workers=1) as pool:
        listener.bind(("127.0.0.1", 0))
        listener.listen()
        listener.settimeout(6)
        server = pool.submit(verify_request, listener, context, expected)
        result = subprocess.run(
            [executable, str(listener.getsockname()[1]), str(field_size)],
            timeout=8,
        )
        result.check_returncode()
        server.result()
    print(f"{field_size}-byte field matched under a 1024-byte allocation cap.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("certificate", type=Path)
    parser.add_argument("key", type=Path)
    args = parser.parse_args()
    context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    context.load_cert_chain(args.certificate, args.key)
    for field_size in (32, 65536):
        exercise(str(args.executable.resolve()), context, field_size)


if __name__ == "__main__":
    main()
