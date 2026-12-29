# Two playable games as engine checks

Use these workloads to answer two questions before adding a feature.
Does the same input still produce the same game and pixels? How much CPU
time does a fixed tick and a software draw take? The checks use real
gameplay code, need no display and keep profiling out of shipping archives.

Start at [the architecture roadmap](code_first_game_engine_architecture.md#9-migration-and-acceptance)
for priorities or the [performance protocol](code_first_game_engine_performance.md)
for release measurements. The two examples represent different workloads.

| Fixture | One run | Checks outside the timed interval |
| --- | --- | --- |
| [Lanterns](../Examples/lanterns/README.md) | 10,000 ticks at seed 42. Steer to three targets, return to the menu and start again. Render each tick at 160 × 90. | Compare 55 wins and the final position (130, 51). Sample the first frame and every thousandth frame. |
| [Beacon Vault](../Examples/beacon_vault/README.md) | Eight fresh rooms. Alternate west and east first, collect both keys and reach the exit. Render 1,332 ticks per room at 320 × 180. | Verify victory at (0, −425) and the key mask. Sample the end of each of 16 input segments per room. |

The [driver](../Test/Efficiency/Standalone/check_engine_frames.cpp)
uses the same [steering](../Examples/lanterns/pilot.hpp) as the Lanterns CLI.
Vault follows a [scripted route](../Test/Reference/beacon_vault_route.hpp)
that includes conflicting directions, sliding, a blocked exit and movement
after victory. Keep the independent [route assertions](../Examples/beacon_vault/main.cpp),
[view tests](../Test/Reference/test_beacon_vault_view.cpp) and
[save validation](../Test/Reference/test_beacon_vault.cpp) alongside it.

## Build a selected consumer

Run from the Libft root in Bash on Linux or a MinGW shell on Windows.
Use a fresh output directory and a distinct archive suffix for each platform
when sharing a checkout. This Linux example uses `_reviewlinux`. For Windows
use `suffix=_review`, `out=build/engine-review/win` and
`platform="-lws2_32 -lgdi32 -lwinmm -ldbghelp -lopengl32"`. On Windows add
`.SHELLFLAGS=-c` when using Git Bash with native GNU Make.

```bash
suffix=_reviewlinux
out=build/engine-review/linux
platform=-ldl
mkdir -p "$out"
make -j1 OPT_LEVEL=3 LIBFT_ARCHIVE_SUFFIX="$suffix" \
    Engine/Input Engine/Scene UI/Layout UI/Font Graphics/Render3D \
    Physics/Character Game/Inventory File RNG Observability
flags="-std=c++17 -Wall -Wextra -Werror -O3"
features=(build/features/{UI/Font,UI/Layout,Engine/Input,Engine/Scene,Graphics/Render3D,Physics/Character,Game/Inventory}"$suffix".a)
g++ $flags Test/Efficiency/Standalone/check_engine_frames.cpp \
    Examples/lanterns/game.cpp Examples/ui_layout/menu.cpp \
    Examples/beacon_vault/{vault,view}.cpp "${features[@]}" \
    -pthread -lz $platform -o "$out/measure"
```

The game and reference drivers use public headers. Verify them with
`python3 -B Test/Reference/test_engine_public_headers.py`.
The File, RNG and Observability archives are needed by the checkpoint and
mixed-session tests below. The frame driver and game executables have no Development
dependency. The compiler and feature list belong in the run manifest.

## Checkpoint replay

```bash
g++ $flags Test/Reference/test_beacon_vault_replay.cpp \
    Examples/beacon_vault/{vault,view,save}.cpp \
    Modules/{File/file,RNG/RNG,Observability/Observability}"$suffix".a \
    "${features[@]}" -pthread -lz $platform -o "$out/replay"
"$out/replay" "$out/replay.tmp"
```

Supply an unused scratch path. The [reference](../Test/Reference/test_beacon_vault_replay.cpp)
creates it exclusively and removes it at the end. On each route the test
restarts at 0, 180, 432, 747, 997, 1,272 and 1,332 completed ticks.
At each boundary it queues a press and 5 ms of fractional time, writes a
BV1 save and captures a separate simulation snapshot in memory. Loading the
save alone leaves the new clock untouched. Restoring the snapshot brings
the pending edge and 0.3 tick back. Verify the immediate image, compare
clock and gameplay state after each remaining tick, and compare every pixel
again when the held action changes or the route ends. Replaying a duplicate
at a segment boundary must fail without advancing either state.

The example binds the live callbacks through `vault_initialize` on each
fresh room. The replay records have no hash callback. The reference checks
state directly. This proves same-build recovery with a paired in-memory
snapshot. A portable disk format for that snapshot is still open.

## Frame traces

Run the checker tests first. Append `--check` to the driver command for a
quick correctness run without the warm-up. Never use that shortcut for a
timing report. In PowerShell, use native byte redirection or open the
output in binary mode from Python to preserve the ASCII CSV.

```bash
python3 -B Test/Reference/test_engine_frames.py
python3 -B Test/Reference/test_engine_frames_cli.py "$out/measure" "$out/replay"
for game in lanterns vault; do
    "$out/measure" "$game" > "$out/$game.csv" || exit 1
    python3 -B Test/tools/engine_frames.py "$game" "$out/$game.csv" --hz 60 || exit 1
done
```

1. Run complete warm-up repetitions until at least 30 seconds have elapsed.
   Start the measured workload from a fresh game. The driver preallocates
   space for one workload and writes its trace after the last frame.
2. Each row begins with a one-based sample number and three consecutive
   durations in nanoseconds from a monotonic clock. Input covers steering
   and submission in Lanterns and submission of a scripted mask in Vault.
   Tick covers `step`. Draw covers scene presentation or `vault_draw` through
   the software renderer. Sum the three values per row before finding
   quantiles. The total excludes setup, waits, inspection, capture and I/O.
3. The next columns contain held actions, horizontal and vertical position
   (depth for Vault), wins or the two-key bit mask, and an image checksum.
   For a sampled image start at zero and, in row order, multiply by 31
   and add each packed pixel modulo 2⁶⁴. Unsampled rows contain zero.
4. The [analyser](../Test/tools/engine_frames.py) checks sequence, count,
   durations and a pinned fingerprint of the last five columns. It accepts
   CRLF or LF, canonicalises integers and ignores timing differences.
   Investigate the first differing row before changing a reference. Review
   intentional changes against the independent game and image tests first.
5. The JSON reports nearest-rank percentiles, maximum, first slowest frame,
   counts strictly over one, two and three reference periods and the longest
   consecutive run over one. A 60 Hz reference compares against 1/60 s
   without rounding. A slow CPU sample is a lead for profiling. There is
   no monitor, vsync, GPU work or input-to-photon measurement in this test.

## Endurance

```bash
"$out/measure" --soak 7 > "$out/endurance.csv"
python3 -B Test/tools/engine_frames.py soak "$out/endurance.csv" --cycles 7
```

For a quick regression run, replace `--soak 7` with `--check-cycles 2`
and pass `--cycles 2` to the analyser. This skips pacing. The CLI test
uses two cycles to check for stale samples in both directions.

One process alternates a fresh Lanterns game with eight fresh Vault rooms.
Each cycle writes two CSV blocks, each with a header. Allow about six
minutes per cycle. The driver targets 60 ticks per second and resets the
deadline after falling behind. It never skips work. This is a lifetime
check and does not exercise `advance` catch-up. The checker verifies each
block separately and rejects truncation, reordering and extra blocks.
Compare process memory, handles and threads at equivalent cycle boundaries.
Sample the process externally so instrumentation stays out of the game.
Cover physical window changes, I/O, allocation failures and the two-hour
mixed session separately under the full review protocol.

## Mixed sessions

Run this in the same Bash session as the selected build above. Use an
unused scratch path in a private directory. The driver refuses existing
files, reserves the slot for one cycle and removes it before the next.
Only run one process per slot.

```sh
g++ $flags Test/Efficiency/Standalone/check_engine_session.cpp \
    Examples/beacon_vault/{vault,view,save}.cpp \
    Modules/{File/file,RNG/RNG,Observability/Observability}"$suffix".a \
    "${features[@]}" -pthread -lz $platform -o "$out/session"
python3 -B Test/Reference/test_engine_session.py "$out/session"
"$out/session" --soak 300 "$out/unused.tmp" > "$out/mixed.jsonl"
python3 -B Test/tools/engine_frames.py session "$out/mixed.jsonl" --cycles 300
```

For a quick check use `--check 2` and `--cycles 2`. Each paced cycle
targets 1,440 frames in 24 seconds with a fixed deadline per frame.
It keeps drawing when paused, alternating the first key on each playthrough.
The driver fails an empty load, saves, restarts, reloads and compares the
restored pixels and key. It checks four resizes, an invalid resize and
a rejected presentation followed by a successful retry. It verifies
victory, returns to the menu and quits before destroying the room.

Each JSON line records one cycle. The analyser verifies ordering and
counts, totals frames with work exceeding 1/60 s and reports distributions
of save time, load time and the maximum work time in each cycle. Work
includes game updates and software drawing through the presenter callback.
It excludes sleeping, checkpoint comparison and setup/teardown. This
does not measure display latency or physical window changes.

## Evidence at `fbc95056`

These are single-run observations for the fixture code committed at
`fbc95056` on top of the `33d88eb2` engine update. The two profiles share
an Intel Core i9-14900HX host on balanced power. Windows 11 build 26300
used MinGW GCC 13.2. Ubuntu 24.04 under WSL2 used GCC 13.3 and Linux
5.15.167.4. Both used libstdc++, the selected archives above and `-O3`.
That historical build defined `LIBFT_INTERNAL_HEADERS` for the inventory
templates. The current public build no longer needs it.
The full tester, sanitizer and endurance processes had finished before
these runs. Other host activity was uncontrolled. Keep each profile as an
individual observation. A revision comparison requires paired runs.

The table reports elapsed **milliseconds per tick plus software drawing
and input**, including clock overhead. Each workload warmed up for at
least 30 seconds. All four traces matched the pinned workload fingerprints.

| Profile | Game | Frames | p50 | p90 | p95 | p99 | p99.9 | Max | Slowest frame |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Windows | Lanterns | 10,000 | 0.003400 | 0.003500 | 0.003500 | 0.003800 | 0.015800 | 0.159400 | 6,149 |
| Windows | Vault | 10,656 | 0.274700 | 0.373000 | 0.391000 | 0.432300 | 0.555900 | 0.799800 | 25 |
| Ubuntu WSL2 | Lanterns | 10,000 | 0.004990 | 0.005275 | 0.005386 | 0.006340 | 0.044527 | 0.091911 | 2,450 |
| Ubuntu WSL2 | Vault | 10,656 | 0.362176 | 0.427641 | 0.460283 | 0.626975 | 1.150472 | 1.418313 | 1,350 |

No sample exceeded one 60 Hz reference period. Software drawing accounted
for most of the measured time. For example, Windows Vault p99 draw time
was 0.4315 ms, while p99 simulation time was 0.0017 ms. The timer can
report zero for very short operations. Profile rasterisation at the
intended display size before optimising simulation or extrapolating these
small-canvas results to a window.

### Correctness and lifetime

- Windows and Ubuntu passed both Vault routes at all seven restart
  boundaries, the 15 analyser tests and the three executable checks.
  The Linux address and undefined-behaviour sanitizer build also passed
  those checks and both headless workloads. These standalone references
  are separate from the 25,977 registered Windows tests, all of which
  passed on the final run.
- A first mixed trace failed verification. Unsampled rows inherited image
  checksums from the previous game. Clear the checksum on every row and
  keep the two-cycle regression. The rejected trace is excluded.
- The corrected Windows paced run verified four cycles, 82,624 frames
  and 32 Vault rooms in roughly 23 minutes. Five-second process samples
  peaked at 11,354,112 private bytes and 8,212,480 working-set bytes.
  The last sample recorded 11,317,248 private bytes, 8,192,000 working-set
  bytes, 85 handles and one thread. Other builds and tests ran concurrently
  during this lifetime check. Sampling can miss transient peaks.
- Physical displays, other desktop backends, GPU timings, real input,
  allocator-level retention and the two-hour mixed workload remain
  unmeasured. Keep the [release review](code_first_game_engine_performance.md)
  open.
