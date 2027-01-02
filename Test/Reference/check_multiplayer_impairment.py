"""Exercise the C++ receiver with deterministic UDP loss, delay and replay on a trusted link."""

import argparse
from ipaddress import IPv4Address
from pathlib import Path
import select
import socket
import statistics
import struct
import subprocess
import time

from check_multiplayer_wire import expected_packet


def schedule():
    # Nominal 60 Hz. Keep timing deterministic even when the OS runs late.
    events = []
    for tick in range(1, 3601):
        block, offset = divmod(tick - 1, 30)
        if 14 <= offset <= 16 or (block % 10 == 9 and offset == 0):
            continue
        delay = (tick * 7) % 12
        if block % 3 == 0 and offset == 6:
            delay += 42
        due = (tick - 1) / 60 + delay / 1000
        events.append((due, tick))
        if offset == 4 or (offset == 0 and block % 5 == 0):
            events.append((due + 0.003, tick))
    return sorted(events) + [(60.0, 3601)]


def exchange(sock, tick, retained, apply, feedback):
    """Check the wire response before applying a fault at the sender boundary."""
    packet = expected_packet(tick)
    sent = time.monotonic()
    sock.send(packet)
    try:
        reply = sock.recv(18)
    except socket.timeout as error:
        raise TimeoutError(f"Missing reply for packet {tick}") from error
    if reply != struct.pack("<QQB", tick, retained, apply):
        raise ValueError(f"Incorrect reply at tick {tick}, expected retained={retained}, applied={apply}")
    if not feedback or not apply or tick == 3601:
        return 0
    if tick % 30 not in (1, 3):
        time.sleep((1 + tick * 7 % 11) / 1000)
        return 0
    # Discard this acknowledgement. The retry must report the same retained
    # tick and a rejection, even when the first packet was a full snapshot.
    time.sleep(max(0, sent + 0.040 - time.monotonic()))
    sock.send(packet)
    try:
        retry = sock.recv(18)
    except socket.timeout as error:
        raise TimeoutError(f"Missing retry reply for packet {tick}") from error
    if retry != struct.pack("<QQB", tick, retained, 0):
        raise ValueError(f"Incorrect retry state for tick {tick}")
    return 1


def exercise(sock, events, feedback=False):
    retained = accepted = rejected = recovered = 0
    retries = 0
    times = []
    start = time.monotonic()
    for due, tick in events:
        full = tick % 30 == 1
        apply = tick > retained and (full or tick == retained + 1)
        if apply:
            recovered += tick > retained + 1
            retained = tick
            accepted += 1
        else:
            rejected += 1
        time.sleep(max(0, start + due - time.monotonic()))
        sent = time.monotonic()
        retried = exchange(sock, tick, retained, apply, feedback)
        rejected += retried
        retries += retried
        times.append((time.monotonic() - sent) * 1000)
    metric = "completion" if feedback else "RTT"
    print(f"Verified {len(times)} updates in {time.monotonic() - start:.2f} s, "
          f"median {metric} {statistics.median(times):.3f} ms, maximum {max(times):.3f} ms")
    if feedback:
        print(f"Withheld {retries} acknowledgements, verified {retries} duplicate rejections")
    return accepted, rejected, recovered, retained


def outage_schedule():
    """Withhold entire baselines, then deliver stale packets after recovery."""
    gaps = ((16, 60), (616, 300), (1816, 720))
    events = []
    for tick in range(1, 3602):
        if any(start <= tick < start + length for start, length in gaps):
            continue
        due = (tick - 1) / 60
        events.append((due, tick))
        for start, length in gaps:
            if tick == start + length + 15:
                # The first full snapshot after the gap has now been sent.
                events.extend([(due + 0.004, start + 15), (due + 0.009, start + 16)])
    return events


def exercise_outages(sock):
    return exercise_pipelined(sock, outage_schedule())


def exercise_pipelined(sock, schedule_events):
    events = iter(schedule_events)
    event = next(events, None)
    pending = []
    peak_pending = 0
    retained = accepted = rejected = recovered = 0
    times = []
    start = time.monotonic()
    while event or pending:
        now = time.monotonic()
        if pending:
            oldest, sent, _ = pending[0]
            deadline = sent + 5
            if now >= deadline:
                raise TimeoutError(f"Missing reply for packet {oldest}")
        if event and now >= start + event[0]:
            _, tick = event
            full = tick % 30 == 1
            apply = tick > retained and (full or tick == retained + 1)
            if apply:
                recovered += tick > retained + 1
                retained = tick
                accepted += 1
            else:
                rejected += 1
            packet = expected_packet(tick)
            pending.append((tick, time.monotonic(), struct.pack("<QQB", tick, retained, apply)))
            peak_pending = max(peak_pending, len(pending))
            sock.send(packet)
            event = next(events, None)
            continue
        if not pending:
            time.sleep(max(0, start + event[0] - now))
            continue
        wake = min(deadline, start + event[0]) if event else deadline
        if not select.select([sock], [], [], max(0, wake - now))[0]:
            continue
        reply = sock.recv(18)
        # Readiness can race the timeout, including on the final reply.
        received = time.monotonic()
        if received >= deadline:
            raise TimeoutError(f"Missing reply for packet {oldest}")
        if len(reply) != 17:
            raise ValueError(f"Incorrect reply size {len(reply)}")
        tick, = struct.unpack_from("<Q", reply)
        # Multiple attempts at one tick can be in flight. Consume the oldest
        # exact match, preserving all other deadlines in send order.
        for index, (_, sent, expected) in enumerate(pending):
            if reply == expected:
                pending.pop(index)
                break
        else:
            raise ValueError(f"Unexpected receiver state for tick {tick}")
        times.append((received - sent) * 1000)
    print(f"Peak outstanding replies: {peak_pending}")
    print(f"Verified {len(times)} updates in {time.monotonic() - start:.2f} s, "
          f"median RTT {statistics.median(times):.3f} ms, maximum {max(times):.3f} ms")
    return accepted, rejected, recovered, retained


def run(address, outages=False, feedback=False, pipelined=False):
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        sock.settimeout(5)
        sock.connect((address, 39461))
        if outages:
            result = exercise_outages(sock)
        elif pipelined:
            result = exercise_pipelined(sock, schedule())
        else:
            result = exercise(sock, schedule(), feedback)
    print("Accepted %d, rejected %d, recovered %d, final tick %d" % result)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--local", type=Path, help="Launch the specified peer executable on loopback")
    mode.add_argument("--receiver", type=IPv4Address, help="Address of a trusted receiver running --audit")
    faults = parser.add_mutually_exclusive_group()
    faults.add_argument("--feedback", action="store_true",
                        help="Withhold selected acknowledgements and retry after 40 ms")
    faults.add_argument("--outages", action="store_true",
                        help="Send independently of replies with 1, 5 and 12 second gaps")
    faults.add_argument("--pipelined", action="store_true",
                        help="Keep the loss and jitter schedule while replies are outstanding")
    args = parser.parse_args()
    if args.receiver is not None:
        if args.receiver.is_unspecified or args.receiver.is_multicast or int(args.receiver) == 0xffffffff:
            parser.error("Use a unicast receiver address")
        run(str(args.receiver), args.outages, args.feedback, args.pipelined)
        return
    address = "127.0.0.1"
    command = [args.local.resolve(strict=True), "receive", address, "--audit"]
    with subprocess.Popen(command, stdout=subprocess.PIPE, text=True) as peer:
        try:
            if peer.stdout.readline().strip() != "Ready":
                raise RuntimeError("Receiver did not start")
            accepted, rejected, recovered, _ = run(address, args.outages, args.feedback, args.pipelined)
            report, _ = peer.communicate(timeout=10)
            print(report, end="")
            prefix = f"Accepted {accepted}, rejected {rejected}, recovered {recovered},"
            if peer.returncode or not report.startswith(prefix):
                raise RuntimeError(f"Receiver status {peer.returncode}, expected {prefix}")
        finally:
            if peer.poll() is None:
                peer.kill()


if __name__ == "__main__":
    main()
