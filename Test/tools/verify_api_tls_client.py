"""Exercise check_api_tls_client with a localhost and 127.0.0.1 certificate."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import socket
import ssl
import subprocess


def exercise(executable, context, authority, address, host, expected_sni, accept):
    observed_sni = []
    context.set_servername_callback(lambda _, name, __: observed_sni.append(name))

    def serve(listener):
        with listener.accept()[0] as peer:
            peer.settimeout(5)
            try:
                connection = context.wrap_socket(peer, server_side=True)
            except ssl.SSLError:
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
                connection.sendall(b"HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nOK")

    with socket.socket() as listener, ThreadPoolExecutor(max_workers=1) as pool:
        listener.bind((address, 0))
        listener.listen()
        listener.settimeout(5)
        server = pool.submit(serve, listener)
        result = subprocess.run(
            [executable, host, str(listener.getsockname()[1]),
             "accept" if accept else "reject"],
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
    args = parser.parse_args()
    context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    context.maximum_version = ssl.TLSVersion.TLSv1_2
    context.load_cert_chain(args.certificate, args.key)
    executable = str(args.executable.resolve())
    authority = str(args.authority.resolve())
    exercise(executable, context, authority, "127.0.0.1", "localhost", "localhost", True)
    exercise(executable, context, authority, "127.0.0.1", "127.0.0.1", None, True)
    exercise(executable, context, authority, "127.0.0.2", "127.0.0.2", None, False)
    print("TLS hostname, IP address, SNI, and peer rejection checks passed.")


if __name__ == "__main__":
    main()
