# Libft test audit review checkpoint

Broader source and registered-test review is complete for **53 of 53 modules**. Every accepted addition has a specification for one production behavior, lifecycle operation and operand state, or fault site. Lifecycle counts include owner setup, teardown, transfer, state guards and explicitly documented ownership cases. Ordinary cases cover behavior, argument/value boundaries and selected failures on valid objects. The [scope matrix](missing_test_scope_matrix.md) and [atomic census](missing_test_atomic_census.md) link the individual case lists.

| Work item | Count |
|---|---:|
| Add lifecycle and ownership tests | 9,149 |
| Add ordinary regression tests | 6,680 |
| **Add production tests** | **15,829** |
| Modify existing registered tests with an identified target | 517 |
| **Identified production additions plus existing test changes** | **16,346** |

The [existing registration list](review_checkpoint_existing_registrations.md) deduplicates corrections by source file and test name. Another 24 registrations depend on how the native abort runner is implemented. Some older correction tasks still lack a uniquely identifiable existing test in the ledgers. The modification and combined counts are confirmed minimums. Existing behavior that needs to be mechanically split into smaller registrations remains fixture/evidence work. That split does not increase the missing-behavior count.

The review also tracks 74 newly specified test-support cases outside the production addition count, comprising 23 CMA, 22 SCMA, five Crypto, two GetNextLine, two Threading and 20 System_utils cases. Including them gives **15,903 specified additions** and **16,420 identified additions and modifications**. Compile-only checks, policy holds and grouped legacy estimates are excluded. The [historical reconciliation](review_additions_reconciliation.md) documents groups without an accepted independent disposition.

## Production additions by module

| Module | Lifecycle and ownership | Ordinary regressions | Total | Classification evidence |
|---|---:|---:|---:|---|
| Advanced | 4 | 78 | 82 | Two hash-wrapper guards and two vector-argument guards. |
| Analytics | 85 | 88 | 173 | Published module split in the scope or case ledger. |
| API | 285 | 119 | 404 | Published module split in the scope or case ledger. |
| Application | 192 | 77 | 269 | Published module split in the scope or case ledger. |
| Basic | 0 | 168 | 168 | Basic scalar, byte, string, validation and header-runtime cases. |
| BMP | 86 | 104 | 190 | Published module split in the scope or case ledger. |
| Buffer | 106 | 113 | 219 | 91 guard/lifecycle, 3 safety cases, 10 follow-up lifecycle cases and 2 baseline failure-state cases. |
| CardGame | 707 | 283 | 990 | Published module split in the scope or case ledger. |
| CLI | 10 | 149 | 159 | Published module split in the scope or case ledger. |
| CMA | 10 | 55 | 65 | Two backend-state, six transition and two native control-state cases. |
| Command | 17 | 11 | 28 | 17 setup, reset and state cases. |
| Compatebility | 0 | 491 | 491 | Platform-adapter cases. The underlying owner APIs are counted in their own modules. |
| Compression | 22 | 102 | 124 | Published module split in the scope or case ledger. |
| Config | 45 | 74 | 119 | Published module split in the scope or case ledger. |
| CPP_class | 399 | 315 | 714 | 134 lifecycle across the original 217 cases, then 93 + 64 + 12 + 93 + 3 in the reviewed follow-ups. |
| CrossProcess | 18 | 5 | 23 | Published module split in the scope or case ledger. |
| Crypto | 68 | 85 | 153 | Published module split in the scope or case ledger. |
| CSV | 99 | 67 | 166 | 81 baseline guards, 1 ownership and 17 broader-review lifecycle cases. |
| Debug | 0 | 24 | 24 | Free-function diagnostics. |
| DUMB | 86 | 87 | 173 | One initial ownership case plus 85 in the broader review. |
| Encoding | 0 | 105 | 105 | Codec and wrapper cases. |
| Encryption | 118 | 132 | 250 | Published module split in the scope or case ledger. |
| Errno | 8 | 42 | 50 | Seven production lifecycle diagnostics and one guard-state case. |
| File | 35 | 126 | 161 | 29 watcher-owner lifecycle cases plus six follow-up lifecycle cases. |
| Filesystem | 3 | 76 | 79 | Three output lifecycle cases. Other wrapper cases are ordinary. |
| Game | 1,381 | 44 | 1,425 | Published module split in the scope or case ledger. |
| Geometry | 25 | 95 | 120 | The original 14 are queries/intersections. The broader review adds 25 lifecycle cases. |
| GetNextLine | 56 | 40 | 96 | 29 stream, 2 cache C API, 6 cache follow-up, 1 transfer-state split, 7 final and 11 FILE ownership cases. |
| GPGR | 41 | 6 | 47 | Published module split in the scope or case ledger. |
| HTML | 86 | 131 | 217 | Published module split in the scope or case ledger. |
| JSON | 114 | 135 | 249 | 37 baseline lifecycle, 64 document guard/contract and 13 final lifecycle cases. |
| Logger | 187 | 132 | 319 | Published module split in the scope or case ledger. |
| Math | 525 | 372 | 897 | 189 original ownership and guard cases plus 336 broader-review lifecycle cases. |
| Networking | 880 | 107 | 987 | 49 socket/transport, 201 HTTP/2 lifecycle or U/D guard, 1 server lifecycle, and 629 broader lifecycle or ownership cases. |
| Observability | 31 | 56 | 87 | Published module split in the scope or case ledger. |
| Parser | 291 | 123 | 414 | Published module split in the scope or case ledger. |
| Printf | 0 | 69 | 69 | Formatting, status and native write cases. |
| PThread | 64 | 136 | 200 | 47 prior lifecycle and 17 argument-state cases. |
| ReadLine | 24 | 190 | 214 | Three initial and 21 broader-review lifecycle cases. |
| Regex | 2 | 70 | 72 | Separate U and D output guards, including the reclassified U case. |
| RNG | 213 | 184 | 397 | Published module split in the scope or case ledger. |
| SCMA | 53 | 71 | 124 | 49 lifecycle cases before the four proxy-argument additions. |
| Scripting | 37 | 114 | 151 | Published module split in the scope or case ledger. |
| Sink | 0 | 13 | 13 | Published module split in the scope or case ledger. |
| Storage | 176 | 99 | 275 | 24 core, 4 earlier lifecycle and 148 net broader lifecycle/ownership cases. |
| System_utils | 17 | 119 | 136 | Nine descriptor-stream, five environment and three health-registry lifecycle cases. |
| Template | 1,155 | 734 | 1,889 | Sum of 32 accepted intake batches. Add whole-batch counts before historical replacement subtraction. |
| Threading | 593 | 165 | 758 | 40 pool, 16 blocking queue, 58 scheduler, 13 state/handle, 36 thread/barrier, 49 once/latch/queue, 49 cancellation, 26 guard and 15 argument lifecycle cases, plus 291 net broader cases. |
| Time | 46 | 182 | 228 | Published module split in the scope or case ledger. |
| URI | 18 | 75 | 93 | Published module split in the scope or case ledger. |
| Voxel | 602 | 108 | 710 | Eight accepted slices, with the old representative lists superseded. |
| XML | 60 | 62 | 122 | 47 original document lifecycle, 2 native mutex lifecycle and 11 final lifecycle cases. |
| YAML | 69 | 72 | 141 | 53 original lifecycle, 3 explicit ownership and 13 final lifecycle cases. |
| **Total** | **9,149** | **6,680** | **15,829** | |

## Implementation and verification remain pending

- Add the native Windows child abort fixture with constructed operands and a diagnostic that identifies the intended call. Apply the per-operand cases with every other required object active. Preserve explicit initializing outputs and permitted destroyed-source copy/move propagation.
- Add lifecycle cases first. Correct confirmed source mismatches and add the independently specified regressions. Use targeted allocation and native-call fault selectors that record the selected site before checking rollback, cleanup and retry.
- Build and verify natively on Windows after implementation. This stage made documentation changes and ran no build or test suite.

