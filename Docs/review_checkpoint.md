# Libft test audit review checkpoint

Broader source and registered-test review is complete for **53 of 53 modules**. Every accepted addition has a specification for one production behavior, lifecycle operation and operand state, or fault site. Lifecycle counts include owner setup, teardown, transfer, state guards and explicitly documented ownership cases. Ordinary cases cover behavior, argument/value boundaries and selected failures on valid objects. The [scope matrix](missing_test_scope_matrix.md) and [atomic census](missing_test_atomic_census.md) link the individual case lists.

| Original work plan | Count |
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
| CardGame | 707 | 283 | 990 | [CardGame tracker](missing_test_cases/cardgame_module_review.md) shows 990 implemented and 7 corrections complete. The [second batch](missing_test_cases/game_cardgame_second_1000_implementation_batch.md) adds 800 supplemental cases. |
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
| Game | 1,381 | 44 | 1,425 | [Game tracker](missing_test_cases/game_module_review.md) records 655 implemented across the [first](missing_test_cases/game_cardgame_1000_implementation_batch.md) and [second](missing_test_cases/game_cardgame_second_1000_implementation_batch.md) batches. |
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

## Implementation and verification are in progress

The [third implementation batch](missing_test_cases/lifecycle_implementation_batch_2000.md) maps **1,000 more registrations** across 17 modules to 31 source inventories. All 767 abort checks and 233 other cases passed in a focused native Windows run. The counts above describe the original audit.

The [second lifecycle batch](missing_test_cases/lifecycle_implementation_batch_1000.md) maps **1,000 additional registrations** to individual design IDs across Buffer, CPP_class, Template and Math. This is separate from the campus foundation batches below and the earlier local 104. Consult the batch logs before using the original missing labels to select more work.

Implementation has begun in the [lifecycle test batch log](missing_test_cases/lifecycle_implementation_batch_2026-12.md). It maps **104 net newly registered lifecycle cases** to their design-ledger IDs and source files. The full review totals above describe the original audit plan; this first batch does not complete that plan. The native Windows build succeeded and the full suite passed **7,918/7,918**. The batch log and linked design ledgers identify which cases are implemented and verified; the remaining audit plan is still open.

- Add the native Windows child abort fixture with constructed operands and a diagnostic that identifies the intended call. Apply the per-operand cases with every other required object active. Preserve explicit initializing outputs and permitted destroyed-source copy/move propagation.
- Add lifecycle cases first. Correct confirmed source mismatches and add the independently specified regressions. Use targeted allocation and native-call fault selectors that record the selected site before checking rollback, cleanup and retry.
- Continue native Windows build and runtime verification after each implementation batch. The current batch’s exact build and test status is recorded in its [batch log](missing_test_cases/lifecycle_implementation_batch_2026-12.md).

## Basic test progress

On 2026-12-18 the focused Linux Libft runner passed **100/100** new independent `FT_TEST` registrations. The build used `Test/main.cpp`, the four new test files, current Basic sources and `advanced_wide.cpp`, with remaining dependencies from `Test/Full_Libft_test.a`. Full-suite and Windows verification are pending. The tables above retain the original audit counts.

| Ledger | Cases implemented and passed | Tests |
|---|---|---:|
| [basic_numeric_boundary_bodies](missing_test_cases/basic_numeric_boundary_bodies.md) | BNB-01, BNB-03–20 | [19](../Test/Test/test_basic_numeric_boundaries.cpp) |
| [basic_string_boundary_bodies](missing_test_cases/basic_string_boundary_bodies.md) | BSB-01–25 | [25](../Test/Test/test_basic_string_boundaries.cpp) |
| [basic_utf8_boundary_bodies](missing_test_cases/basic_utf8_boundary_bodies.md) | BUB-01–32 | [32](../Test/Test/test_basic_utf8_boundaries.cpp) |
| [basic_memory_body_audit](missing_test_cases/basic_memory_body_audit.md) | BMB-01–05, BMB-08–19 | [17](../Test/Test/test_basic_memory_boundaries.cpp) |
| [foundation_baseline](missing_test_cases/foundation_baseline.md) | B-MEM-02a/b, B-MEM-03b.1–3 | [5](../Test/Test/test_basic_memory_boundaries.cpp) |
| [basic_byte_memory](missing_test_cases/basic_byte_memory.md) | B-MEM-04a/b | [2](../Test/Test/test_basic_memory_boundaries.cpp) |

The first batch left BNB-02 and BMB-06–07 open. The follow-up below resolves all three.

### Second Basic batch

Added 65 registrations, bringing the two batches to **165 unique Basic cases**. All **660/660** tests from the 69 `Test/Test/test_basic_*.cpp` files passed on Linux with C++17 and the same Libft runner and source selection described above. Seven existing registrations gained stronger assertions or deterministic thread ordering. Find each new registration by its case ID comment in the four files above or [the pointer conversion tests](../Test/Test/test_basic_nullptr_boundaries.cpp).

| Ledger | Cases implemented and passed | Added |
|---|---|---:|
| [basic_remaining](missing_test_cases/basic_remaining.md) | BR-01–06, BR-09–11, BR-12a/b/c, BR-13–14, BR-16a/b, BR-19, BR-21 | 18 |
| [basic_text_utf_numeric](missing_test_cases/basic_text_utf_numeric.md) | BTXT-01–15 | 15 |
| [basic_text_boundaries](missing_test_cases/basic_text_boundaries.md) | BTE-01–24 | 24 |
| [basic_header_support](missing_test_cases/basic_header_support.md) | BHS-01–02 | 2 |
| [basic_numeric_parse_audit](missing_test_cases/basic_numeric_parse_audit.md) | BNUM-01 | 1 |
| [basic_secure_string_copy_append](missing_test_cases/basic_secure_string_copy_append.md) | BSC-01–02 | 2 |
| [foundation_baseline](missing_test_cases/foundation_baseline.md) | B-MEM-03a, FND-02a/b | 3 |

### Basic fixes and regression tests

BNB-02 and BMB-06–07 now pass. The Basic batches cover 168 ledger cases plus three additional wraparound tests. The original signed parser overflowed twice under UBSan on the minimum input. All three alias checks failed against the original checked move. After the fixes the four focused files (atol, numeric boundaries, memcpy_s and memory boundaries) passed **87/87** with UBSan and `halt_on_error=1`. The updated right-overlap assertion replaces the conflicting expectation in [test_basic_memcpy_s.cpp](../Test/Test/test_basic_memcpy_s.cpp). The checked copy still rejects overlap.

## Errno test progress

On 2026-12-18 all **50** Errno ledger cases passed on Linux. The combined C++17 runner passed **722/722** registrations across Basic (666) and Errno (56), including 39 new Errno registrations. This used the same focused build as Basic with current Errno sources and all files matching `test_errno*.cpp`. The 11 release-only cases run separately. Full-suite and native Windows verification remain pending.

| Test file | Completed cases | Added |
|---|---|---:|
| [Public contracts](../Test/Test/test_errno_public_contracts.cpp) | ERR-MAC-01–06 including 05a/b, ERR-REG-01–15, ERR-LC-02, ERC-O01, FND-03f.1 | 25 |
| [Diagnostic writers](../Test/Test/test_errno.cpp) | ERR-O-02a/b, ERR-STD-01/02, FND-03d.1/g.1, ERD-O01–03, ERC-O02–06 | 14 |
| [Release child](../Test/tools/test_errno_child.cpp) and [driver](../Test/tools/test_errno_diagnostics.py) | ERR-O-01, ERR-O-03b/c/d, ERD-L01–07 | 11 |

ERC-C01–05 also passed at compile time. Five existing registrations were corrected or renamed. The thread test checks string length only. The flush probes use a thread-local test hook to count real writes before simulating a failed flush.

Run `make -j1 test-errno-diagnostics` from Libft for the release checks. The Linux run used the existing release archive via a target override and separately linked current Errno sources against its dependencies. Both passed the control and all 11 cases. The driver uses the [public contract](missing_test_cases/errno_public_contracts.md) IDs, with silence under ERR-O-01 and the combined prefix and error under ERR-O-03d. It checks lifecycle output and SIGABRT delivery independently of CRT exit conventions.

## CMA test progress

Implemented **65 of 65 production cases** and **23 of 23 test-support cases** on 2026-12-18. The first batch covered 53 production cases. The historical table above keeps the original census. Two existing [checked-free tests](../Test/Test/test_cma_core.cpp) now require the exact rejection status, preserved contents for an interior pointer, and unchanged accounting for a stack address.

| Registrations | Implemented IDs | Added |
|---|---|---:|
| [Allocation boundaries](../Test/Test/test_cma_allocation_boundaries.cpp) | CMA-10/11, 18a/b, 20a/b, 21, 29, 32a, 45c, 46b, CMT-O12, CNP-O10–12 | 15 |
| [Backend contracts](../Test/Test/test_cma_backend_contracts.cpp) | CMA-32b/c, 48a–e, 63a–c, 64, 65a–c, CMT-O05–09 | 19 |
| [Backend dispatch](../Test/Test/test_cma_backend_dispatch.cpp) | CMT-O01/02, O10/11 | 4 |
| [Control boundaries](../Test/Test/test_cma_control_boundaries.cpp) | CMA-58a–c, 61a/b, 62a/b, CMT-L01/02, CMT-O03/04 | 11 |
| [Thread transitions](../Test/Test/test_cma_transition_timeout.cpp) | CMA-58d, CMT-L03–05 | 4 |

CMT-O01 and CMT-O02 failed on the original code. CMA now returns misaligned storage to its backend before publishing it or recording a successful allocation. A backend declining an arena pointer no longer hides the tracked block size. For fallback reallocations the peak includes both allocations during the copy. This accounts for the temporary overlap before the old block is freed.

The follow-up below covers [CMT-L06](missing_test_cases/cma_transition_and_dispatch.md) for worker exit with an outstanding operation and [CNP-L01–02 and CNP-O01–09](missing_test_cases/cma_native_failures_and_leak_scope.md) for native allocation and protection failures. The 23 leak test-support cases are counted separately.

**Linux verification** — The focused C++17 runner passed **121/121** on three consecutive runs from the Libft root, including all 53 additions. It compiled `Test/main.cpp`, all `Test/Test/test_cma_*.cpp`, current CMA, Basic and Errno sources, `advanced_wide.cpp` and `pthread_recursive_mutex.cpp`, then linked remaining dependencies from `Test/Full_Libft_test.a`. The current recursive mutex source supplies the native allocation failure hook absent in the cached archive. Run from the repository root so the secure-wipe helper can locate its build inputs. Native Windows and full-suite runs remain pending.

### CMA native failures and leak tracking

| Registrations | Implemented IDs | Added |
|---|---|---:|
| [Native failures](../Test/Test/test_cma_native_failures.cpp) | CNP-L01–02, CNP-O01–09 | 11 |
| [Isolated worker exit](../Test/tools/test_cma_thread_exit.cpp) | CMT-L06 | 1 |
| [Page leak tracking](../Test/Test/test_cma_leak_tracking.cpp) | CMA-LEAK-01–06, 08–17, 20–21 | 18 |
| [Small arena leak tracking](../Test/Test/test_cma_leak_tracking.cpp) | CNP-T01–05 | 5 |

The 88 accepted IDs in the CMA ledgers each map to one registration. CMA-LEAK-07, 18 and 19 remain outside this count because they need proven empty-arena or freed-block fixtures. The leak file also includes three extra regressions for slot reuse, resizing and aligned storage.

The first focused leak run passed the 18 page cases and failed all five small-arena cases. The test build now links live small allocations into a list under the existing allocator lock. Summary, entry enumeration, reports and track/untrack calls include them. Small arena entries provide address and tracked size with an unknown test name. Only page entries carry captured stack frames. The release build has no extra list or probe fields.

The native tests inject one failure at a time in the calling thread. They distinguish page payload, descriptor, first block, mutex wrapper and metadata write-enable failures. CNP-L02 and CNP-O06–09 require metadata protection. The shared Linux runner passed **158/158** with protection enabled. The worker-exit case passed **1/1** with current sources and also via `make -j1 test-cma-thread-exit` with the cached archive supplied as an override. The separate target caps execution at 15 seconds so a broken thread-key destructor cannot strand the shared process.

The combined Linux run passed **880/880** (666 Basic, 56 Errno and 158 CMA). The isolated worker-exit test runs separately. All CMA sources also passed release-mode C++17 syntax checking with warnings treated as errors. Windows and the complete library suite remain unverified.

## SCMA test progress

The first Linux SCMA run passed **138/138** registrations including 25 new [batch cases](../Test/Test/test_scma_batch_contracts.cpp). A second focused run passed **24/24** registrations covering synchronization, runtime boundaries and mutex failures. The runs overlap. Do not sum the counts.

| Registrations | Implemented IDs | Added |
|---|---|---:|
| [Batch validation](../Test/Test/test_scma_batch_contracts.cpp) | SCMA-50a/b, 51a–d, SCMA-BIO-07–10, 13–14, 16R, SCB-O01–12 | 25 |
| [Runtime boundaries](../Test/Test/test_scma_runtime_boundaries.cpp) | SCMA-01, 03a, 08a/b, 52U, 53, 59a–c | 9 |
| [Zero-timeout transition](../Test/Test/test_scma_transition_timeout.cpp) | SCMA-59d | 1 |

The existing [memory tests](../Test/Test/test_scma_memory.cpp) check both blocks immediately after a rejected write and preserve a distinct read sentinel on bounds failure. The [mutex tests](../Test/Test/test_scma_mutex_failure.cpp) verify resources and retry after failed initialization and unchanged stats after lock failure.

| [Diagnostic capture](../Test/Test/test_scma_diagnostics.cpp) | SCMA-54a/b, SCMA-LH-13, SCB-T03 | 4 |
| [Leak tracking](../Test/Test/test_scma_leak_tracking.cpp) | SCMA-LH-01–11, 12a–c, SCB-T01–02, 04–07 | 20 |

The combined Linux SCMA run passed **172/172** registrations, including 37 new production cases and 22 new test-helper cases. It compiled the current SCMA, CMA, Basic, Errno and runner sources with the cached test archive for dependencies. The trace and failure logs were verified under `tmp/build_logs/`. Windows remains unverified.

### SCMA accessor tests

The Linux SCMA suite passed **240/240** including the previous 172 and 68 new registrations. The focused build used current module sources and the cached aggregate test archive for dependencies.

| Cases | Files |
|---|---|
| SAC-G01–11, both states, and SACC-L43 | [Uninitialized](../Test/Test/test_scma_accessor_uninitialized_abort.cpp) and [destroyed](../Test/Test/test_scma_accessor_lifecycle.cpp) |
| SAC-L01, SACC-L04, L11, L13–15, L17, L41–42, L45 and SAC-O01–35 | [Accessor and proxy contracts](../Test/Test/test_scma_accessor_contracts.cpp) |

Three existing tests now inspect destroyed state after invalid binding, use independent readback storage, and verify the invalid proxy diagnostic without modifying fallback storage.

The tests reproduced six failures. The fixes propagate a failed struct-write lock, validate uninitialized self-moves, clear borrowed bindings during failed destruction and move cleanup, and correct proxy assignment error handling and deferred write cancellation. SACC-L44 still needs a decision on destroyed self-move diagnostics. The runtime lifecycle follow-up remains open. Windows and the complete library suite remain unverified.
