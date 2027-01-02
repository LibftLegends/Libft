# Multiplayer

Host-owned session and state updates. The host chooses the transport
and authenticates peers before submitting gameplay commands. See the
[headless race](../../Examples/multiplayer_race/README.md) for a complete example.

| Feature | Responsibility |
| --- | --- |
| [Session](Session/README.md) | Track player handles, readiness, round starts, departures and rematches. |
| [Replication](Replication/README.md) | Encode and apply full snapshots and acknowledged state deltas. |
| [Synchronisation](Synchronisation/README.md) | Estimate server ticks and interpolate delayed snapshots. |
| [Prediction](Prediction/README.md) | Reapply unacknowledged inputs after an authoritative correction. |
| [Matchmaking](Matchmaking/README.md) | Match the oldest eligible ticket by mode, mutual tolerance and nearest rating. |

## Sustained peer check

Build [test_multiplayer_peers.cpp](../../Test/Reference/test_multiplayer_peers.cpp) against the full test archive on each host. On Ubuntu after `make test-executable` use the following command.

```sh
g++ -std=c++17 -O2 -pthread -DLIBFT_TEST_BUILD -DLIBFT_INTERNAL_HEADERS Test/Reference/test_multiplayer_peers.cpp Test/build/Full_Libft_test.a -Wl,--allow-multiple-definition -lz -lssl -lcrypto -ldl -o build/peers
```

On an isolated test network, run `build/peers receive RECEIVER_IPV4` on the receiving computer and `build/peers send RECEIVER_IPV4` on the other within 15 seconds. Use the same receiver address in both commands. The test uses UDP port 39461 and fixed synthetic player data. Use 127.0.0.1 in two local processes for a loopback check.

The sender varies intervals from 12 to 21 ms for about a minute. It drops one update per 30 ticks and sends a fresh baseline every 30 ticks. With no additional loss expect 1,681 accepted updates, 1,800 rejected dependent deltas and 120 recoveries. The receiver checks the player ID, authoritative state, prediction and interpolation after each accepted packet. Its longest inter-arrival gap measures receiver timing. Interpolation uses a synthetic two-tick round trip. Loss of the final snapshot times out. This is a controlled test fixture for trusted peers.

### Baseline round trips

Append `--ack` to both peer commands to measure the time between sending
a full snapshot and receiving its eight-byte little-endian tick after
validation. The sender waits for each of the 121 replies. A missing or
incorrect reply fails the run. Use the original one-way mode for tests
where arbitrary baseline loss is expected. Interpolation still uses the
synthetic timing described above.

For an independent check, replace the receiving process with the
[Python receiver](../../Test/Reference/check_multiplayer_wire.py) and run
the following commands on the corresponding hosts.

```sh
python3 -B Test/Reference/check_multiplayer_wire.py RECEIVER_IPV4 SENDER_IPV4
build/peers send RECEIVER_IPV4 --ack
```

Use the sender address as observed by the receiver. This checker requires
all 3,481 expected datagrams from one endpoint in order and verifies every
byte, including unchanged fields in full snapshots. It fails on additional
loss or reordering. Both addresses can be 127.0.0.1 for loopback.

### Packet-by-packet loss and jitter check

Build the peer as above. For a one-minute loopback check, run

```sh
python3 -B Test/Reference/check_multiplayer_impairment.py --local build/peers
```

For a trusted two-computer test, run the first command on the receiving
machine. When it prints `Ready`, start the second on the sending machine
within 15 seconds. Substitute the receiving machine's IPv4 address in both.

```sh
build/peers receive RECEIVER_IPV4 --audit
python3 -B Test/Reference/check_multiplayer_impairment.py --receiver RECEIVER_IPV4
```

The Python sender builds the fixture packets independently. It schedules
3,600 ticks at 60 Hz and finishes with a full snapshot at tick 3,601.
It skips three consecutive updates per 30 ticks and every tenth block's
initial snapshot. The schedule adds 0 to 11 ms of delay and holds the
seventh update of every third block for an extra 42 ms, starting in
block one. It also duplicates 144 packets, including full snapshots.
The final stream omits 372 ticks and has 40 backward jumps.

The receiver checks all 64 fields after acceptance and preserves the
previous replica on rejection. Each 17-byte test reply holds two
little-endian 64-bit ticks (attempted, retained) and one acceptance byte.
The sender verifies the entire reply before sending again. Extra link
loss fails the test after a five-second reply timeout. A slow reply can
extend the run or compress the next interval. Delay and loss are applied
at the sender. The timing results include application processing.

Expect 3,373 replies with 1,261 acceptances, 2,112 rejections, 108
recoveries and a final tick of 3,601. A recovery is an accepted update
that advances by more than one tick. In local mode the harness compares
the receiver totals too. Audit mode uses the test port 39461 and has no
authentication. Use an isolated test link.

### Keep sending while replies are outstanding

Use `--pipelined` to run the same 3,373 updates on the original schedule
even when earlier replies are still outstanding. For a local run use

```sh
python3 -B Test/Reference/check_multiplayer_impairment.py --local build/peers --pipelined
```

For separate computers on an isolated link, start the C++ receiver with
`build/peers receive RECEIVER_IPV4 --audit`. Within 15 seconds run
`python3 -B Test/Reference/check_multiplayer_impairment.py --receiver RECEIVER_IPV4 --pipelined`
on the sender. Expect 1,261 acceptances, 2,112 rejections, 108 recoveries
and final tick 3,601. Compare both peers' totals. The local command compares
them automatically.

The sender matches the attempted tick, retained tick and acceptance flag.
Replies may arrive in any order. Each reply consumes one matching attempt.
For identical replies the oldest matching attempt is used, so individual
round-trip times for those duplicates are estimates. Every send has its own
five-second deadline. The sender must read the reply before that deadline,
including the final reply. Peak outstanding replies counts sent updates
still awaiting a match. The forward link must preserve the fixture's programmed
delivery order. Additional forward loss, reordering that changes replica
state or a missing reply fails the check. The fixture injects forward faults
only. A local low-latency run may have just one outstanding reply.

### Withheld acknowledgements and retries

Use the same audit receiver and append `--feedback` to the Python sender
command for local or two-computer runs. This mode uses the one-minute
schedule above. It is separate from `--outages`.

```sh
python3 -B Test/Reference/check_multiplayer_impairment.py --local build/peers --feedback
```

The sender checks every reply on the wire. It then discards the reply
for each newly accepted full snapshot and the second accepted delta in
each recovered block. It exempts the final snapshot because the receiver
exits on acceptance. At 40 ms from the original send, or immediately if
the reply arrived later, the sender resends the identical packet. The
receiver must reject the duplicate and report the same retained tick.
Other accepted replies except the final one incur 1 to 11 ms of simulated
delay. Timing includes the simulated waits and any retry.

Expect 108 withheld snapshot acknowledgements and 108 withheld delta
acknowledgements. The 3,589 datagrams yield 1,261 acceptances, 2,328
rejections, 108 recoveries and a final tick of 3,601. Any additional
missing reply fails the test after five seconds. The retry policy belongs
to the fixture. The library supplies the replica and its rejection rules.

### Recovery after an outage

Use the same C++ receiver in `--audit` mode. On the sender, append
`--outages` to the Python command for either a local or a two-computer
run. For example, on Ubuntu with the peer built as above, run

```sh
python3 -B Test/Reference/check_multiplayer_impairment.py --local build/peers --outages
```

This one-minute schedule skips 60, 300 and 720 consecutive updates at
60 Hz. The longest gap is below the receiver's 15-second idle timeout.
After each gap, 15 deltas depend on missing state. The next full snapshot
restores the stream. Two withheld packets then arrive late, a full snapshot
and its first delta. Both must leave the recovered state unchanged.

The sender keeps its schedule while replies are outstanding and matches
each reply by attempted tick. Replies may arrive out of order. An unexpected
state or a missing reply after five seconds fails the check. The test
assumes the link preserves the scheduled order of updates to the receiver.
It expects 2,527 replies, 2,476 acceptances, 51 rejections, three recoveries
and a final tick of 3,601. It exercises an existing session, without
rejoining after a timeout.
