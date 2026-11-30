"""Measure buffered and streaming HTTP/1.1 responses over local TCP or TLS."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from functools import partial
import os
from pathlib import Path
import socket
import ssl
from statistics import median
import struct
import subprocess
from time import sleep


def read_request(client):
    client.settimeout(3)
    request = bytearray()
    while b"\r\n\r\n" not in request:
        data = client.recv(1024)
        if not data:
            raise AssertionError("client closed before the request headers arrived")
        request.extend(data)
    assert request.startswith(b"GET /delay HTTP/1.1\r\n")


def read_http2_preface(client):
    client.settimeout(3)
    expected = b"PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n" + bytes([0, 0, 0, 4, 0, 0, 0, 0, 0])
    request = bytearray()
    while len(request) < len(expected):
        data = client.recv(len(expected) - len(request))
        if not data:
            raise AssertionError("client closed before the HTTP/2 settings arrived")
        request.extend(data)
    assert request == expected, request


def send_reply(client, reply, split_after, downgrade):
    if split_after:
        client.sendall(reply[:split_after])
        sleep(0.100 if downgrade else 0.020)
    if os.name != "nt" or isinstance(client, ssl.SSLSocket):
        client.sendall(reply[split_after:])
        return
    # Large single writes can stall partway through Windows loopback transfers.
    write_size = 16 * 1024
    remaining = memoryview(reply)
    for offset in range(split_after, len(remaining), write_size):
        client.sendall(remaining[offset:offset + write_size])


def serve(listener, reply, split_after, retry, downgrade, tls_context):
    if retry:
        with listener.accept()[0] as client:
            read_request(client)
            linger_type = "HH" if os.name == "nt" else "ii"
            client.setsockopt(socket.SOL_SOCKET, socket.SO_LINGER, struct.pack(linger_type, 1, 0))
    with listener.accept()[0] as client:
        if tls_context is not None:
            client.settimeout(5)
            with tls_context.wrap_socket(client, server_side=True) as connection:
                read_request(connection)
                send_reply(connection, reply, split_after, False)
                try:
                    connection.unwrap().close()
                except (ssl.SSLEOFError, ConnectionError):
                    # A client can close once the response is complete.
                    pass
            return
        if downgrade:
            read_http2_preface(client)
        else:
            read_request(client)
        send_reply(client, reply, split_after, downgrade)


def measure(executable, mode, reply, split_after=0, retry=False, body_size=None,
            tls_context=None, authority=None):
    with socket.socket() as listener, ThreadPoolExecutor(max_workers=1) as pool:
        listener.bind(("127.0.0.1", 0))
        listener.listen()
        listener.settimeout(3)
        server = pool.submit(serve, listener, reply, split_after, retry,
                             mode == "binary-downgrade", tls_context)
        command = [executable, str(listener.getsockname()[1]), mode]
        if body_size is not None:
            command.append(str(body_size))
        elif retry:
            command.append("retry")
        if authority is not None:
            command.append(authority)
        result = subprocess.run(
            command,
            check=True,
            capture_output=True,
            text=True,
            timeout=5,
        )
        server.result()
    fields = result.stdout.split()
    elapsed = float(fields[1].removeprefix("time="))
    allocations = int(fields[3].removeprefix("allocations=")) if body_size is not None else None
    return elapsed, allocations


def fixed_reply(body):
    return (f"HTTP/1.1 200 OK\r\nContent-Length: {len(body)}\r\n"
            "Connection: close\r\n\r\n").encode("ascii") + body


def chunked_reply(body):
    chunks = [body[offset:offset + 4096] for offset in range(0, len(body), 4096)]
    return (b"HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\nConnection: close\r\n\r\n"
            + b"".join(f"{len(chunk):x}\r\n".encode("ascii") + chunk + b"\r\n" for chunk in chunks)
            + b"0\r\nX-Trailer: complete\r\n\r\n")


def verify_bodyless(executable, method, status_line):
    def hold_open(listener):
        with listener.accept()[0] as client:
            read_http2_preface(client)
            client.sendall(f"HTTP/1.1 {status_line}\r\nConnection: keep-alive\r\n\r\n".encode("ascii"))
            client.settimeout(0.75)
            assert client.recv(1) == b"", "the client must finish before the server closes"

    with socket.socket() as listener, ThreadPoolExecutor(max_workers=1) as pool:
        listener.bind(("127.0.0.1", 0))
        listener.listen()
        listener.settimeout(3)
        server = pool.submit(hold_open, listener)
        subprocess.run([executable, str(listener.getsockname()[1]), "bodyless-downgrade",
                        method, status_line.split()[0]], check=True, capture_output=True, timeout=5)
        server.result()


def verify_close_delimited(executable, body):
    header = b"HTTP/1.1 200 OK\r\nConnection: close\r\n\r\n"
    measure(executable, "binary-downgrade", header + body, len(header), body_size=len(body))
    for reply in (fixed_reply(body), chunked_reply(body)):
        measure(executable, "binary-downgrade", reply, reply.index(b"\r\n\r\n") + 4,
                body_size=len(body))
    for method, status in (("HEAD", "200 OK"), ("GET", "204 No Content"), ("GET", "304 Not Modified")):
        verify_bodyless(executable, method, status)
    print("Split and bodyless fallback checks passed.")


def streaming_replies(body):
    return (("fixed", fixed_reply(body)),
            ("close", b"HTTP/1.1 200 OK\r\nConnection: close\r\n\r\n" + body),
            ("chunked", chunked_reply(body)))


def verify_stream_boundaries(executable, body, measure_stream):
    for _, wire in streaming_replies(body):
        header_end = wire.index(b"\r\n\r\n") + 4
        measure_stream(executable, "binary-stream", wire, header_end - 2, body_size=len(body))
        measure_stream(executable, "binary-stream", wire, header_end, body_size=len(body))
    status_end = b"HTTP/1.1 200 OK\r\n"
    wide_header = b"X-Metadata: " + b"x" * 4096 + b"\r\n"
    reply = status_end + wide_header + fixed_reply(body)[len(status_end):]
    header_end = reply.index(b"\r\n\r\n") + 4
    measure_stream(executable, "binary-stream", reply, header_end - 2, body_size=len(body))
    short_body = bytes(range(24))
    measure_stream(executable, "binary-stream-truncated", fixed_reply(short_body)[:-1],
            body_size=len(short_body) - 1)
    measure_stream(executable, "binary-stream-rejected", fixed_reply(short_body),
            body_size=len(short_body))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path, help="Compiled benchmark_api_http_response")
    parser.add_argument("--baseline", type=Path, help="Optional executable from the baseline build")
    parser.add_argument("--runs", type=int, default=12)
    parser.add_argument("--check-retry", action="store_true",
                        help="Also verify reconnecting after a first-connection TCP reset")
    parser.add_argument("--body-size", type=int,
                        help="Also verify binary fixed and chunked responses of this size")
    parser.add_argument("--check-downgrade", action="store_true",
                        help="Also verify replies sent after an HTTP/2 preface in an OpenSSL build")
    parser.add_argument("--stream-body-size", type=int,
                        help="Check fixed, close-delimited and chunked streaming binary bodies")
    parser.add_argument("--tls-certificate", type=Path, help="Loopback TLS server certificate")
    parser.add_argument("--tls-key", type=Path, help="Private key for the loopback test certificate")
    parser.add_argument("--tls-authority", type=Path, help="CA trusted by the streaming test client")
    args = parser.parse_args()
    if args.runs < 1:
        parser.error("--runs must be positive")
    if args.body_size is not None and not 0 <= args.body_size <= 65536:
        parser.error("--body-size must be between 0 and 65536")
    if args.stream_body_size is not None and not 1 <= args.stream_body_size <= 1048576:
        parser.error("--stream-body-size must be between 1 and 1048576")
    if args.check_downgrade and args.body_size is None:
        parser.error("--check-downgrade requires --body-size")
    measure_stream = measure
    tls_files = (args.tls_certificate, args.tls_key, args.tls_authority)
    if any(tls_files):
        if not all(tls_files) or args.stream_body_size is None:
            parser.error("TLS requires --stream-body-size, --tls-certificate, --tls-key and --tls-authority")
        context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        context.maximum_version = ssl.TLSVersion.TLSv1_2
        context.load_cert_chain(args.tls_certificate, args.tls_key)
        measure_stream = partial(measure, tls_context=context, authority=args.tls_authority.resolve())
    builds = [("current", args.executable.resolve())]
    if args.baseline:
        builds.insert(0, ("baseline", args.baseline.resolve()))
    samples = {}
    binary_allocations = {}
    binary_modes = ["binary"]
    if args.check_downgrade:
        binary_modes.append("binary-downgrade")
    small_reply = fixed_reply(b"ok")
    binary_replies = ()
    if args.body_size is not None:
        body = bytes(index % 251 for index in range(args.body_size))
        binary_replies = (("fixed", fixed_reply(body)), ("chunked", chunked_reply(body)))
    stream_body = None
    stream_replies = ()
    if args.stream_body_size is not None:
        stream_body = bytes(index % 251 for index in range(args.stream_body_size))
        stream_replies = streaming_replies(stream_body)
    for run in range(args.runs):
        order = builds if run % 2 == 0 else reversed(builds)
        for variant, executable in order:
            for mode in ("buffered", "streaming"):
                for reply, fragmented in (("immediate", False), ("split", True)):
                    split_after = len(small_reply) - 1 if fragmented else 0
                    elapsed, _ = measure(executable, mode, small_reply, split_after)
                    samples.setdefault((mode, reply, variant), []).append(elapsed)
                if args.check_retry:
                    measure(executable, mode, small_reply, retry=True)
            for reply, wire in binary_replies:
                for mode in binary_modes:
                    case = (mode, reply, variant)
                    elapsed, allocations = measure(executable, mode, wire, body_size=args.body_size)
                    samples.setdefault(case, []).append(elapsed)
                    binary_allocations.setdefault(case, []).append(allocations)
            for reply, wire in stream_replies:
                case = ("binary-stream", reply, variant)
                elapsed, allocations = measure_stream(executable, "binary-stream", wire,
                                                      body_size=args.stream_body_size)
                samples.setdefault(case, []).append(elapsed)
                binary_allocations.setdefault(case, []).append(allocations)
    for case, values in sorted(samples.items()):
        print(*case, f"median {median(values):.3f} us",
              f"range {min(values):.3f} to {max(values):.3f}")
        if case in binary_allocations:
            allocations = binary_allocations[case]
            print(*case, f"allocations median {median(allocations):g}",
                  f"range {min(allocations)} to {max(allocations)}")
    if stream_body is not None:
        for _, executable in builds:
            verify_stream_boundaries(executable, stream_body, measure_stream)
        print("Split, truncated and callback-rejected streaming checks passed.")
    if args.check_retry:
        print("All first-connection reset checks passed.")
    if args.check_downgrade:
        verify_close_delimited(args.executable.resolve(), body)


if __name__ == "__main__":
    main()
