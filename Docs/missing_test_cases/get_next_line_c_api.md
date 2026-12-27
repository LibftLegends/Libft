# GetNextLine C API case ledger

[All 18 file wrapper cases](get_next_line_wrapper_batch.md) passed on Windows and Linux.

[13 cache, read and join cases plus two support tests](get_next_line_cache_batch.md) passed on Windows and Linux. The support tests are separate from the production count.

This ledger supplements [`get_next_line.md`](get_next_line.md). It covers the production C functions in `GetNextLine/get_next_line.hpp` that are outside the 36-case `gnl_stream` / FND-09/10 count, and adds only nonoverlapping `get_next_line` cases. No source, test, or build files were edited or run.

The count below records the original intake. The current [descriptor cache](get_next_line_cache_followup.md) and [file wrapper](get_next_line_file_wrapper_followup.md) follow-ups accept additional cases and resolve several provisional rows. See the [scope matrix](../missing_test_scope_matrix.md) for the current accepted total.

## Count

| Status | Unique cases in this ledger |
|---|---:|
| MISSING (M) | 10 |
| PROVISIONAL (P) | 19 |
| COVERED (C) | 5 |
| UNDECIDABLE / unestimated | 5 sites, excluded from M/P/C |

M and P are additions beyond the adjacent 36-case ledger. C counts only unique covered body cases here (`ft_strjoin_gnl` and `ft_read_file_lines`); covered `get_next_line` cases already used as FND-10 evidence are referenced but not added to C. One case is one independently established method, argument, state, or failure-site behavior; distinct setup/outcome differences get separate IDs.

## Evidence conventions and sources

Production declarations: `Libft/Modules/GetNextLine/get_next_line.hpp`. Implementations: `get_next_line.cpp` and `get_next_line_stream_helpers.cpp`. Public behavior documentation: `Libft/Modules/GetNextLine/README.md`. Test bodies: `Libft/Test/Test/test_get_next_line.cpp`, `test_get_next_line_strjoin.cpp`, plus stream lifecycle tests cited by the companion ledger. `Libft/AGENTS.md` provides common lifecycle and failure-cleanup rules but no GetNextLine-specific C API contract for partial outputs, error mapping, or ownership on failure. Where no module contract exists, the expected behavior below is limited to current implementation semantics and identified as provisional if its guarantee is unclear.

## `ft_strjoin_gnl`

Documented behavior: `README.md` says a successful join frees `string_one`; returned storage is CMA-owned and released with `cma_free`.

| ID | Case | Current implementation semantics / expected assertion | Existing FT_TEST body | Status |
|---|---|---|---|---|
| GNL-CA-STR-C01 | Non-null input concatenation | Returns joined bytes; frees first input on success; second remains caller-owned. | `test_ft_strjoin_gnl_concatenates_inputs` checks value and frees second/result. | C |
| GNL-CA-STR-C02 | Null first input | Returns copy of second; successful path does not free second. | `test_ft_strjoin_gnl_accepts_null_first` checks value and frees second. | C |
| GNL-CA-STR-C03 | Both inputs null | Returns null before allocation. | `test_ft_strjoin_gnl_null_inputs_fail` asserts null. | C |
| GNL-CA-STR-C04 | Null second input | Returns copy of first and frees first on success. | `test_ft_strjoin_gnl_second_null_copies_first` checks value/result. | C |
| GNL-CA-STR-P01 | Allocation fails for valid input | Returns null; first input is not freed in the current implementation because free occurs only after allocation/copy succeeds. README specifies freeing on success only; caller ownership after allocation failure is not explicit. | No matching failure body found. Exact call-index injection exists, but ownership contract is unresolved. | P |
| GNL-CA-STR-U01 | `SIZE_MAX` overflow guard | Source checks `second_length >= SIZE_MAX - first_length`, but reliably constructing valid strings whose lengths reach this bound is not practical. No safe test fixture or documented contract found. | No matching body. | U |

The `ft_strjoin_gnl` test file has four FT_TEST bodies; all four covered cases above were checked by their assertions. No case is inferred from test naming alone.

## `gnl_clear_stream`

Documented behavior: `README.md` says it clears cached leftover state for one descriptor. Current implementation also erases and destroys the cached `gnl_stream` object for that descriptor. It first ensures both maps exist, removes/frees any leftover, erases the stream map entry, then resets/destructs/frees that stream.

| ID | Case | Current implementation semantics / expected assertion | Existing FT_TEST body | Status |
|---|---|---|---|---|
| GNL-CA-CLR-P07 | First clear of empty cache when maps are uninitialized | Ensures both maps, then returns `FT_ERR_SUCCESS` for absent descriptor. Empty-cache behavior is not separately promised by README. | Calls occur in cleanup helpers, but no dedicated body asserts this first result. | P |
| GNL-CA-CLR-P08 | Repeat clear of empty descriptor with maps already initialized | Returns `FT_ERR_SUCCESS` again and leaves state empty. Empty/repeated idempotence is not separately promised by README. | `close_temp_fd` may clear after `ft_read_file_lines`, but discards its result; no body asserts repeated empty clear. | P |
| GNL-CA-CLR-M03 | Clear descriptor with both cached leftover and stream | Frees leftover and removes/destroys stream; next call for same descriptor must not return stale leftover and can reacquire cleanly. | Allocation cleanup bodies call `gnl_clear_stream`, but do not assert this state transition/reuse. | M |
| GNL-CA-CLR-P01 | Leftover map initialization fails | `gnl_ensure_maps_initialised` returns its error before lookup/cleanup. No deterministic map initialization failure seam. | No matching injected failure body. | P |
| GNL-CA-CLR-P02 | Stream map initialization fails after leftover map initialized | Error returned; leftover map may remain initialized. No deterministic seam or documented rollback contract. | No matching body. | P |
| GNL-CA-CLR-P03 | Leftover map `find` reports new error | Error returned before erase/stream cleanup. | No map error injection body. | P |
| GNL-CA-CLR-P04 | Leftover map `erase` reports new error | Leftover buffer is freed before returning map error; stream removal is skipped. | No map error injection body. | P |
| GNL-CA-CLR-P05 | Stream map `find` reports new error | Error returned after possible leftover removal; stream cleanup is skipped. | No map error injection body. | P |
| GNL-CA-CLR-P06 | Stream map `erase` reports new error | Error returned before stream destructor/free; whether the entry remains reachable depends on `erase` behavior, which is not established by this module contract. | No map error injection body. | P |

`gnl_clear_stream` is called in several `test_get_next_line.cpp` bodies. Some assert success for cleanup after failure or in `ft_read_file_lines`; the generic `close_temp_fd` helper discards its result. These do not assert empty/repeated clearing or stale-state removal.

CLR-P07 and P08 are separate because the first call may initialize global maps, while the repeat uses already initialized maps. Each needs its own setup/assertion; existing cleanup calls discard their result.

## `gnl_reset_all_streams`

Documented behavior: `README.md` says it clears cached leftover state for all tracked descriptors. Current code frees all leftover buffers, resets and destroys all cached stream objects, clears both maps, and silently returns if map initialization fails.

| ID | Case | Current implementation semantics / expected assertion | Existing FT_TEST body | Status |
|---|---|---|---|---|
| GNL-CA-RST-P01 | First reset with uninitialized empty maps | Ensures maps, then returns without entries; test should follow with a valid use to show initialization completed. Empty reset behavior is not separately specified. | Tests call reset in setup/cleanup, but no body isolates initial empty state and verifies successful subsequent use. | P |
| GNL-CA-RST-P02 | Repeat reset with initialized empty maps | No-op on initialized empty maps; subsequent valid use remains possible. Empty/repeated idempotence is not separately specified. | No direct repeated-empty state assertion. | P |
| GNL-CA-RST-M03 | Reset multiple descriptors with leftovers and streams | All cached state is removed, with each descriptor independently reacquiring from its current file position and no old leftover returned. | Allocation tests use reset for cleanup but do not assert multiple-descriptor state removal/reuse. | M |
| GNL-CA-RST-U01 | Leftover map initialization failure | Function has no return value and returns immediately if the first map initialization fails; no reliable way for callers to observe it. | No matching body. | U |
| GNL-CA-RST-U02 | Stream map initialization failure after leftovers map initializes | Function returns immediately; leftover cache cleanup is skipped and no error is reported to caller. No seam or recovery contract found. | No matching body. | U |

RST-P01 and P02 are split because the first call initializes static maps but the repeat exercises the initialized-empty path. Both are void, so each test needs a subsequent valid use as observable evidence. Existing setup/cleanup calls assert neither path.

## Nonoverlapping `get_next_line` cases

The adjacent ledger already owns callback EOF/error, fd `EINTR`, partial-read error after accumulation, interleaved-descriptor leftovers, callback over-report, and allocation-failure cases (FND-10a–h). Those are not recounted here. Existing direct bodies also cover long/newline and final unterminated lines, zero buffer, and a closed descriptor; those cases remain existing evidence.

| ID | Case | Current implementation semantics / expected assertion | Existing FT_TEST body | Status |
|---|---|---|---|---|
| GNL-CA-GNL-M01 | Negative descriptor argument | Initial guard returns null before stream acquisition. | No body passes a negative descriptor; `test_get_next_line_closed_fd_returns_null` tests a nonnegative descriptor closed before the call. | M |
| GNL-CA-GNL-M02 | Maximum-size buffer argument (`buffer_size >= SIZE_MAX`) | Initial guard returns null before allocation/acquisition. This is a separate argument-boundary site from zero buffer. | `test_get_next_line_zero_buffer_sets_errno` covers only zero. | M |
| GNL-CA-GNL-M03 | Repeated EOF for an exhausted descriptor | Current code returns null when no line bytes remain; repeated calls should stay at EOF and must not expose stale cached bytes. Existing long-line case checks EOF once after its final line only. | `test_get_next_line_reads_long_and_unterminated_lines` makes one terminal EOF call. | M |
| GNL-CA-GNL-U01 | Embedded NUL in file bytes | `read_stream` uses `ft_strnlen` on chunks, so bytes after NUL in a chunk are not included. README describes text lines but does not specify binary/NUL behavior. | No matching body. | U |

The `M03` repeat is independent from FND-10a: FND-10a concerns callback `gnl_stream::read` returning zero, while M03 concerns repeated EOF through the descriptor-cache C API.

## `ft_read_file_lines`

Documented behavior: `README.md` says it reads all lines from a descriptor into a vector. Current implementation rejects zero buffer/negative descriptor; repeatedly calls `get_next_line`, converts each non-null C string into `ft_string`, pushes it, clears the descriptor cache on append failure and at normal completion. A null result from `get_next_line` is treated as EOF, since its C API uses null for both EOF and failure.

| ID | Case | Current implementation semantics / expected assertion | Existing FT_TEST body | Status |
|---|---|---|---|---|
| GNL-CA-RFL-C01 | Read a valid descriptor into ordered vector | Returns success and preserves line order, including final unterminated line. | `test_read_file_lines_keeps_moved_strings_in_order` asserts 3 lines and values. | C |
| GNL-CA-RFL-M01 | Negative descriptor | Returns `FT_ERR_INVALID_ARGUMENT`. | No direct body. | M |
| GNL-CA-RFL-M02 | Zero buffer size | Returns `FT_ERR_INVALID_ARGUMENT`. | No direct body for wrapper; `get_next_line` zero-buffer test does not cover this API. | M |
| GNL-CA-RFL-P01 | `ft_string::initialize` fails converting an already-read line | Current code returns the initialization error, frees the C line, and attempts `gnl_clear_stream`; expected prior-vector and ownership rollback contract is not documented. | No injected append-conversion failure body. Exact call-index failure injection is available after warming maps/stream. | P |
| GNL-CA-RFL-P02 | `lines.push_back` fails after conversion | Current code returns the push error, frees the C line through append helper, attempts stream clear, and retains earlier vector entries; partial-prefix contract is not documented. | No injected vector-growth failure body. Exact allocate/reallocate call-index targeting can reach this site after GetNextLine and string initialization succeed. | P |
| GNL-CA-RFL-U01 | `get_next_line` returns null due read/allocation error after earlier lines | Wrapper treats null as EOF and continues to final clear/success; README does not state whether read/allocation failures should be surfaced or partial output returned. | Existing GNL tests exercise errors through `get_next_line`, not through this wrapper after a successful prefix. | U |

P01/P02 are separate failure sites in `append_line_to_vector`; a generic size cap alone can fail earlier in `get_next_line`, but existing `test_cma_failure_controller_fail_on_call` and `test_cma_failure_controller_attempt_count` provide exact allocation/reallocation call-index injection. `test_cma_failure_controller_targets_predictable_events` validates the seam. The reason for PROVISIONAL is the undocumented ownership/partial-prefix contract, not lack of an injection mechanism. These are distinct from FND-10g, which covers allocations inside `get_next_line` itself.

## `ft_open_and_read_file`

Documented behavior: README says this function opens a path and reads lines into a vector. Current implementation validates null path/zero buffer, opens via `cmp_open`, maps open errors with `cmp_map_system_error_to_ft`, calls `ft_read_file_lines`, then closes the descriptor. Close error overrides only a successful read result; if reading failed, the read error takes precedence.

| ID | Case | Current implementation semantics / expected assertion | Existing FT_TEST body | Status |
|---|---|---|---|---|
| GNL-CA-OFR-M01 | Null path | Returns `FT_ERR_INVALID_ARGUMENT` before open. | No matching body. | M |
| GNL-CA-OFR-M02 | Zero buffer | Returns `FT_ERR_INVALID_ARGUMENT` before open. | No matching body. | M |
| GNL-CA-OFR-P05 | Nonexistent/unopenable path | POSIX `cmp_open` failure sets `errno` and maps ENOENT to `FT_ERR_NOT_FOUND`. Windows `cmp_open_internal` records `GetLastError` in compatibility state while this wrapper maps `errno`; stale errno may produce a different code. Expected cross-platform error contract needs validation. | No matching body. | P |
| GNL-CA-OFR-M04 | Successful file read | Appends lines in order and returns success. The source also calls `cmp_close` after reading, but descriptor closure is a separate provisional assertion because there is no wrapper-level close observation seam. | No matching body; current `ft_read_file_lines` coverage does not exercise path-open wrapper. | M |
| GNL-CA-OFR-P06 | Read/append failure after open | Exact CMA call-index injection can reach append failure, but expected error precedence, partial-vector state, and closure of the internally opened descriptor are not fully specified/observable. | No matching body. | P |
| GNL-CA-OFR-P01 | Close failure after successful read | Current code returns close error only if read succeeded. No close-failure injection seam or documented expected behavior was found. | No matching body. | P |
| GNL-CA-OFR-P02 | Close failure after read failure | Current code retains read error over close error. Deterministic close seam and precedence contract are absent. | No matching body. | P |
| GNL-CA-OFR-P03 | Observe descriptor is closed after successful read | Wrapper calls `cmp_close`; no wrapper seam exposes its descriptor, and POSIX unlink/Windows delete sharing do not prove closure. | No matching body. | P |
| GNL-CA-OFR-P04 | Observe descriptor is closed after read/append failure | Wrapper calls `cmp_close` on its error path; injected CMA failure can reach the branch but not observe the internal descriptor. | No matching body. | P |

P06 reuses a distinct `ft_read_file_lines` append-failure setup but keeps the wrapper's error-precedence, partial-prefix, and close behavior provisional. It is not a second count of FND-10g allocation failures.

## Provisional low-level map failure sites

`gnl_clear_stream` has six independently reached failure sites: the two map initializations, leftover find and erase, and stream find and erase. Each has a separate P row because the return/partial-cleanup point differs; none has a deterministic map error-injection seam. `ft_open_and_read_file` close errors are independently separated as P01/P02 because read success/failure changes its explicit return precedence; closure observations after successful and failed read are P03/P04 because current APIs do not expose the internal descriptor; path error mapping is P05; read/append error and close/partial-prefix semantics are P06.

## Unestimated items

The following are identified but excluded from M/P/C totals:

1. `ft_strjoin_gnl` near-`SIZE_MAX` lengths: no safe fixture can represent a valid C string at that bound.
2. `gnl_reset_all_streams` leftover-map initialization failure: void return and no reliable caller-visible result.
3. `gnl_reset_all_streams` stream-map initialization failure: void return, skips cleanup, and no deterministic seam.
4. `get_next_line` embedded NUL semantics: text API contract does not state whether input is binary-safe.
5. `ft_read_file_lines` partial-prefix/error semantics when `get_next_line` returns null for an I/O/allocation failure: null also means EOF and documentation doesn't decide whether success is intended.

## Aggregate unique ledger result

- **MISSING: 10** accepted cases (`CLR-M03`; `RST-M03`; `GNL-M01–M03`; `RFL-M01–M02`; `OFR-M01–M02` and `OFR-M04`).
- **PROVISIONAL: 19** cases (`STR-P01`; `CLR-P01–P08`; `RST-P01–P02`; `RFL-P01–P02`; `OFR-P01–P06`): six map-operation failures, empty clear/reset behavior, ownership/partial-prefix failures, open-error mapping, and close/descriptor-observation cases.
- **COVERED: 5** unique bodies in the non-overlapping set: four `ft_strjoin_gnl` cases and one `ft_read_file_lines` success case.
- **UNDECIDABLE / unestimated: 5** items above.

The exact unique total is **M=10, P=19, C=5**, with 5 unestimated.

## QA resolution: accepted cases and proposals

The final confirmed increment is **10 MISSING cases**:

1. `GNL-CA-CLR-M03` — clear a populated descriptor with leftover and stream state.
2. `GNL-CA-RST-M03` — reset multiple descriptor caches and prove independent reuse.
3. `GNL-CA-GNL-M01` — negative descriptor argument.
4. `GNL-CA-GNL-M02` — maximum-size buffer argument.
5. `GNL-CA-GNL-M03` — repeated EOF on an exhausted descriptor.
6. `GNL-CA-RFL-M01` — negative descriptor argument.
7. `GNL-CA-RFL-M02` — zero buffer argument.
8. `GNL-CA-OFR-M01` — null path argument.
9. `GNL-CA-OFR-M02` — zero buffer argument.
10. `GNL-CA-OFR-M04` — successful path-based read into ordered lines.

Other proposed cases remain **PROVISIONAL (19)** pending stronger API contract or observable failure evidence: `STR-P01`; `CLR-P01–P08`; `RST-P01–P02`; `RFL-P01–P02`; and `OFR-P01–P06`. In particular, exact CMA failure injection exists for string/vector append allocations, but `ft_read_file_lines` ownership and partial-prefix behavior are unspecified; `ft_open_and_read_file` path errors may map inconsistently on Windows because the compatibility open path records `GetLastError` while the wrapper maps `errno`; and the wrapper's opened descriptor is not observable through a current test seam.

The 5 COVERED bodies and 5 unestimated items above remain separate from this 10-case accepted increment. The companion [`get_next_line.md`](get_next_line.md) retains the independent 36-case stream/FND-09/10 ledger; do not merge proposed P rows into that total until their contracts are accepted.







