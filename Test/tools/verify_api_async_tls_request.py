"""Check HTTPS POST wire bytes and fixed-length or chunked response decoding."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import socket
import ssl
import subprocess


def verify_request(listener, context, expected, response):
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
            for piece in response:
                connection.sendall(piece)


def exercise(executable, context, field_size, mode, response):
    body = b'{\n  "data": {\n    "field": "' + b"p" * field_size + b'"\n  }\n}\n'
    connection_policy = b"close" if mode == "async" else b"keep-alive"
    expected = (
        b"POST /upload HTTP/1.1\r\nHost: 127.0.0.1\r\nX-Test: body\r\n"
        b"Content-Type: application/json\r\nContent-Length: " + str(len(body)).encode("ascii")
        + b"\r\nConnection: " + connection_policy + b"\r\n\r\n" + body
    )
    with socket.socket() as listener, ThreadPoolExecutor(max_workers=1) as pool:
        listener.bind(("127.0.0.1", 0))
        listener.listen()
        listener.settimeout(6)
        server = pool.submit(verify_request, listener, context, expected, response)
        command = [executable, str(listener.getsockname()[1]), str(field_size)]
        if mode != "async":
            command.append(mode)
        result = subprocess.run(command, timeout=8)
        result.check_returncode()
        server.result()
    print(f"{mode}: {field_size}-byte field matched under a 1024-byte allocation cap.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("certificate", type=Path)
    parser.add_argument("key", type=Path)
    parser.add_argument("--mode", choices=("async", "buffered", "streaming"), default="async")
    parser.add_argument("--chunked-response", action="store_true",
                        help="send a chunked response split across TLS writes with a trailer")
    args = parser.parse_args()
    context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    context.load_cert_chain(args.certificate, args.key)
    response = (b"HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\nok",)
    if args.chunked_response:
        response = (
            b"HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\nConnection: close\r\n\r\n1\r",
            b"\no\r\n1\r\nk\r\n0\r\nX-Trailer: ok\r\n",
            b"\r\n",
        )
    for field_size in (32, 65536):
        exercise(str(args.executable.resolve()), context, field_size, args.mode, response)


if __name__ == "__main__":
    main()
