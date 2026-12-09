"""Verify the TLS client or buffered HTTPS responses against a loopback fixture."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import socket
import ssl
import subprocess


def exercise(executable, context, authority, address, host, expected_sni, accept, body_size=0,
             chunked=False, buffered_https=False):
    observed_sni = []
    context.set_servername_callback(lambda _, name, __: observed_sni.append(name))
    body = bytes(index % 251 for index in range(body_size)) if body_size else b"OK"
    if chunked:
        headers = b"HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n"
        chunks = [body[offset:offset + 4096] for offset in range(0, len(body), 4096)]
        response = [f"{len(chunk):x}\r\n".encode("ascii") + chunk + b"\r\n" for chunk in chunks]
        response[0] = headers + response[0]
        response.append(b"0\r\nX-Trailer: complete\r\n\r\n")
    else:
        headers = f"HTTP/1.1 200 OK\r\nContent-Length: {len(body)}\r\n\r\n".encode("ascii")
        response = [headers + body]

    def serve(listener):
        with listener.accept()[0] as peer:
            peer.settimeout(5)
            if chunked:
                peer.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
            try:
                connection = context.wrap_socket(peer, server_side=True)
            except (ssl.SSLError, ConnectionResetError):
                if accept:
                    raise
                return
            with connection:
                if not accept:
                    raise AssertionError("TLS handshake accepted a mismatched peer")
                request = b""
                while b"\r\n\r\n" not in request:
                    data = connection.recv(1024)
                    if not data:
                        raise AssertionError("client closed before sending the request")
                    request += data
                assert request.startswith(b"GET /verify HTTP/1.1\r\n"), request
                for piece in response:
                    connection.sendall(piece)

    with socket.socket() as listener, ThreadPoolExecutor(max_workers=1) as pool:
        listener.bind((address, 0))
        listener.listen()
        listener.settimeout(5)
        server = pool.submit(serve, listener)
        port = str(listener.getsockname()[1])
        if buffered_https:
            command = [executable, port, str(body_size), "response"]
        else:
            command = [executable, host, port, "accept" if accept else "reject"]
            if body_size and accept:
                command.append(str(body_size))
        result = subprocess.run(
            command,
            env={**os.environ, "SSL_CERT_FILE": authority},
            timeout=10,
        )
        server.result()
        result.check_returncode()
    assert observed_sni == [expected_sni], observed_sni


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("certificate", type=Path)
    parser.add_argument("key", type=Path)
    parser.add_argument("authority", type=Path)
    parser.add_argument("--body-size", type=int, default=0,
                        help="Check a binary response of this many bytes (up to 65536).")
    parser.add_argument("--chunked", action="store_true",
                        help="Send the response in HTTP chunks with a trailer.")
    parser.add_argument("--buffered-https", action="store_true",
                        help="Use check_api_https_request to measure the buffered IPv4 request.")
    args = parser.parse_args()
    if not 0 <= args.body_size <= 65536:
        parser.error("--body-size must be between 0 and 65536")
    context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    context.maximum_version = ssl.TLSVersion.TLSv1_2
    context.load_cert_chain(args.certificate, args.key)
    executable = str(args.executable.resolve())
    authority = str(args.authority.resolve())
    if args.buffered_https:
        exercise(executable, context, authority, "127.0.0.1", "127.0.0.1", None, True,
                 args.body_size, args.chunked, buffered_https=True)
        return
    exercise(executable, context, authority, "127.0.0.1", "localhost", "localhost", True,
             args.body_size, args.chunked)
    exercise(executable, context, authority, "127.0.0.1", "127.0.0.1", None, True,
             args.body_size, args.chunked)
    exercise(executable, context, authority, "127.0.0.2", "127.0.0.2", None, False)
    print("TLS hostname, IP address, SNI, and peer rejection checks passed.")


if __name__ == "__main__":
    main()
