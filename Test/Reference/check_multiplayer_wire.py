"""Independently verify the sustained Libft UDP fixture on a trusted test link."""

import argparse
from ipaddress import IPv4Address
import socket
import struct
import time


def expected_packet(tick):
    if tick % 30 == 1:
        fields = [tick] + [0] * 62 + [tick]
        return struct.pack("<68Q", 42, 0, tick, 2**64 - 1, *fields)
    return struct.pack("<6Q", 42, tick - 1, tick, 2**63 + 1, tick, tick)


def verify(receiver, sender):
    source = None
    last = None
    longest = 0
    count = 0
    replies = 0
    for tick in range(1, 3602):
        if tick % 30 == 15:
            continue
        try:
            packet, peer = receiver.recvfrom(545)
        except socket.timeout as error:
            raise TimeoutError(f"Timed out waiting for tick {tick} after {count} packets") from error
        now = time.monotonic_ns()
        if peer[0] != sender or (source is not None and peer != source):
            raise ValueError(f"Unexpected peer at tick {tick}")
        source = peer
        if packet != expected_packet(tick):
            raise ValueError(f"Missing, reordered or invalid packet at tick {tick}")
        if last is not None:
            longest = max(longest, now - last)
        last = now
        count += 1
        if tick % 30 == 1:
            receiver.sendto(struct.pack("<Q", tick), peer)
            replies += 1
    print(f"Verified {count} packets, {replies} replies, longest gap {longest / 1e6:.3f} ms")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("receiver", type=IPv4Address)
    parser.add_argument("sender", type=IPv4Address)
    args = parser.parse_args()
    if args.receiver.is_unspecified or args.sender.is_unspecified:
        parser.error("Use explicit IPv4 addresses for both peers")
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as receiver:
        receiver.bind((str(args.receiver), 39461))
        receiver.settimeout(15)
        print("Ready", flush=True)
        verify(receiver, str(args.sender))


if __name__ == "__main__":
    main()
