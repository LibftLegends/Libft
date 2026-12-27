# Compression API and resource coverage ledger

[Windows verification and case index](compression_implementation_batch.md) covers all 124 accepted cases and 17 existing tests strengthened. The original review follows.

Count-only native-Windows source-to-test audit of `Libft/Modules/Compression/compression.hpp`, `Compression_zlib.cpp`, `Compression_stream.cpp`, and `Compression_base64.cpp`, compared with exact FT_TEST bodies in `test_compression*.cpp`. Candidate rows represent one independently runnable case each. Multiple assertions may prove one outcome; distinct methods, parameter guards, failure sites, and public receiver outcomes remain separate.

No source or test files were changed. No builds or tests were run. This ledger records ordinary defensive/API behavior only.

## Lifecycle and options owner

`t_compress_stream_options` is a lifecycle owner of an optional heap `pt_recursive_mutex`. Its constructor leaves it uninitialized; `initialize` changes state but currently returns `FT_ERR_INVALID_STATE` on duplicate initialization, contrary to the authoritative lifecycle rule; `destroy` currently returns `FT_ERR_INVALID_STATE` on uninitialized/destroyed states, also contrary to contract. Destructor calls `destroy` only when initialized. The option accessors do not consistently call `abort_if_not_initialised`; therefore do not infer a comprehensive use-after-destroy guard from the class-level abort helper. Private lifecycle state has no public getter and should not be asserted by reconstructing its layout.

| ID | Status | One-test behavior / exact outcome | Evidence and reachability |
|---|---|---|---|
| CMP-LM01 | MISSING | Calling `initialize()` twice should follow the authoritative lifecycle abort contract. | AGENTS.md requires abort on initialize while initialized; implementation currently returns `FT_ERR_INVALID_STATE`. The [options contract follow-up](compression_options_contract_cases.md) specifies the isolated abort fixture. |
| CMP-LM02a | MISSING | `destroy()` on uninitialized options should be a no-op returning `FT_ERR_SUCCESS`. | AGENTS.md requires successful no-op destroy; implementation currently returns `FT_ERR_INVALID_STATE`. Verify successful no-op and unchanged state after source correction. |
| CMP-LM02b | MISSING | `destroy()` on already-destroyed options should be a no-op returning `FT_ERR_SUCCESS`. | Same source/contract mismatch, independently distinct receiver state. |
| CMP-LM03 | MISSING | With initialized options and thread safety disabled, force the next `pt_recursive_mutex::initialize` native allocation failure; `enable_thread_safety()` returns that error and leaves mutex null / safety disabled, then retry succeeds. | `enable_thread_safety` allocates candidate, initializes it, deletes it on error, and publishes only after success. `pt_recursive_mutex_fail_native_allocation_for_test` is a thread-local deterministic fixture consumed by the mutex implementation; `test_compression_stream.cpp` includes the mutex headers but does not use this fixture. |
| CMP-LM04 | SOURCE-CONTRACT HOLD | Destroy initialized options with thread safety enabled; lifecycle cleanup must route mutex teardown through `disable_thread_safety()` first. | `destroy()` directly disables the flag, destroys and deletes the mutex. AGENTS.md requires calling the public helper; no observable deterministic seam demonstrates helper dispatch, so record as source-contract evidence rather than a runtime test case. |
| CMP-L03a | PROVISIONAL | Calling `is_thread_safe()` on an uninitialized options object aborts as required by the lifecycle contract. | Source calls `abort_if_not_initialised`; no subprocess death-test facility was found in the FT_TEST suite. The expected behavior terminates the current process. |
| CMP-L03b | PROVISIONAL | Calling `is_thread_safe()` after `destroy()` aborts as required by the lifecycle contract. | Distinct destroyed receiver state; same lack of subprocess death-test facility. |
| CMP-LS01 | STRENGTHEN | Extend `test_compress_stream_options_disable_thread_safety_releases_mutex` to assert `get_mutex_for_validation() == nullptr` after `destroy()`. | Existing body proves mutex release on disable and calls destroy, but does not assert destroy's resource state. Same lifecycle path, no new missing behavior. |
| CMP-LP01 | PROVISIONAL | Reinitializing after destroy and the expected option values on reuse. | Source permits `initialize()` after destroyed state but does not reset fields; README does not define whether reuse retains values or restores defaults. Do not assert reset semantics absent a contract. |

The [options follow-up](compression_options_lifecycle.md) replaces historical `CMP-L03` and maps CMP-L03a/b to CSO-G03-U/D. Process-isolated runtime verification remains pending. The source also fails the authoritative duplicate-init/destroy-no-op contract (CMP-LM01/LM02a/b); those three regression specifications are counted in the [contract follow-up](compression_options_contract_cases.md). Earlier `CMP-L04` repeated destroy/reinitialize claim remains provisional as LP01.

## Buffer compression and decompression

| ID | Status | One-test behavior / exact outcome | Existing-body evidence / source path |
|---|---|---|---|
| CMP-MM01 | MISSING | `compress_buffer(nullptr, 1, &size)` returns null and sets `size` to zero. | `Compression_zlib.cpp` has a distinct null-input guard. The current null-size FT_TEST covers only `ft_compress(..., nullptr)`; oversize input is covered by `test_compress_rejects_oversize_input`. |
| CMP-MM02 | MISSING | With a nonempty valid input and output size sentinel, cap CMA below the first `compressBound + sizeof(uint32_t)` request; compression returns null and resets size to zero. | Direct `cma_malloc` allocation site is reachable after argument/size preflight. Existing compression tests have no buffer-compressor allocation failure case. |
| CMP-MM03 | MISSING | Compress a nonnull pointer with size zero; verify a nonnull valid frame and size, then decompress it to zero bytes. | Source accepts zero input with a nonnull pointer; no empty memory-compression round trip exists. Do not pass null input: that is CMP-MM01. |
| CMP-MM04 | MISSING | `decompress_buffer(valid_frame, frame_size, nullptr)` returns null. | Output-pointer guard occurs before size initialization. No direct buffer decompressor null-output call exists. |
| CMP-MM05 | MISSING | `decompress_buffer(nullptr, sizeof(uint32_t), &size)` returns null and resets size to zero. | Null-input arm is distinct from missing/short header; no direct call. |
| CMP-MM06 | MISSING | A nonnull input shorter than the four-byte size header returns null and resets size to zero. | Explicit `input_size < sizeof(uint32_t)` arm. Existing oversize test passes a complete header. |
| CMP-MM07 | MISSING | A valid nonempty frame whose advertised output size is known fails the decompression output allocation under a CMA cap below that exact request; result is null and size remains zero. | Direct `cma_malloc(expected_size)` site. `test_ft_decompress_vector_to_string_reports_allocator_failure` caps CMA, but does not isolate/verify this buffer API's size output or destination and is adapter coverage only. |
| CMP-MM08 | MISSING | A safe, complete header followed by invalid zlib payload returns null and leaves decompressed size zero. | Covers `uncompress` error cleanup; current tests only round-trip valid payloads and reject oversize input. Fixture should use a bounded in-memory byte array, not a forged length beyond allocation. |
| CMP-MM09 | MISSING | A valid compressed payload with an advertised size different from actual decompressed size returns null and leaves size zero. | Distinct `actual_size != expected_size` guard after successful zlib decode; no exact mismatch assertion. |
| CMP-MS01 | STRENGTHEN | Add valid retry after the injected deflate-init failure in `test_ft_compress_stream_reports_deflate_init_failure`. | Existing body proves the exact hook reaches init and returns failure; reset hook, run a separate valid stream, and assert output. This confirms usable retry after the same outcome, not leak freedom. |
| CMP-MS02 | STRENGTHEN | Add valid retry after the native read failure in `test_ft_compress_stream_reports_read_failure`. | The existing body reads from the write-only pipe endpoint; verify a later ordinary stream succeeds using valid descriptors. CSF-03 separately uses the scoped deflate-read hook. |
| CMP-MS03 | STRENGTHEN | Add valid retry after the injected deflate-process failure in `test_ft_compress_stream_reports_deflate_failure`. | Existing body injects `Z_STREAM_ERROR`; retry checks later operation usability, not resource accounting. |
| CMP-MS04 | STRENGTHEN | Add valid retry after `Z_BUF_ERROR` in `test_ft_compress_stream_reports_buffer_exhaustion`. | Existing body covers exhaustion status; hook-reset retry is the same failure outcome. |
| CMP-MS05 | STRENGTHEN | Add valid retry after the output-write failure in `test_ft_compress_stream_reports_write_failure`. | Existing body covers output failure; retry checks later operation usability, not leak freedom. |
| CMP-MS06 | STRENGTHEN | Add valid retry after the injected inflate-init failure in `test_ft_decompress_stream_reports_inflate_init_failure`. | Existing body covers init failure status; add hook-reset retry. |
| CMP-MS07 | STRENGTHEN | Add valid retry after the native read failure in `test_ft_decompress_stream_reports_read_failure`. | Existing body covers read failure status; add hook-reset retry. |
| CMP-MS08 | STRENGTHEN | Add valid retry after injected `Z_DATA_ERROR` in `test_ft_decompress_stream_reports_inflate_failure`. | Existing body covers process error; retry checks later operation usability. |
| CMP-MS09 | STRENGTHEN | Add valid retry after `Z_BUF_ERROR` in `test_ft_decompress_stream_reports_buffer_exhaustion`. | Existing body covers exhaustion status; add hook-reset retry. |
| CMP-MS10 | STRENGTHEN | Add valid retry after injected `Z_STREAM_ERROR` in `test_ft_decompress_stream_reports_stream_errors`. | Separate injected zlib status in same existing body; retry after resetting this hook. |
| CMP-MS11 | STRENGTHEN | Add valid retry after output-write failure in `test_ft_decompress_stream_reports_write_failure`. | Existing body covers error status; add ordinary retry. |
| CMP-MS12 | STRENGTHEN | Add valid retry after trailing-data rejection in `test_ft_decompress_stream_rejects_trailing_bytes`. | Existing body covers trailing-data rejection; add a separate valid stream call after the invalid one. |
| CMP-MS13 | STRENGTHEN | Add valid retry after truncated-stream rejection in `test_ft_decompress_stream_reports_truncated_input`. | Existing body checks rejection; add a valid retry. |

## Stream options and stream callbacks

The current tests cover default and custom chunk sizes, speed/ratio preset values and compression output comparison, invalid compression window bits, invalid descriptors, and stream failure sites enumerated above. `CMP-O03/O04` in the historical matrix are covered as failure-status cases; this ledger's MS rows only strengthen them with site-specific valid retry.

| ID | Status | One-test behavior / exact outcome | Evidence |
|---|---|---|---|
| CMP-OM01 | MISSING | `reset()` after changing options restores every documented default, including both callbacks and user data. | `reset` assigns defaults; no direct test calls it. Keep all assertions in one FT_TEST because they verify one reset operation. |
| CMP-OM02 | MISSING | A progress callback plus user data installed through `set_progress_callback` is returned by its getter with identical pointer values. | No direct test calls `set_progress_callback` or `get_progress_callback`; this exercises that setter/getter pair as one storage behavior. |
| CMP-OM03 | MISSING | A cancel callback plus user data installed through `set_cancel_callback` is returned by its getter with identical pointer values. | No direct calls to cancel callback setter/getter. |
| CMP-OM04 | MISSING | `set_callbacks(progress, cancel, data)` updates both callbacks and shared user data atomically as observed through getters. | The combined setter is a separate public contract from either individual setter; no exact call found. |
| CMP-OM05 | MISSING | `get_callback_user_data()` returns the configured shared context pointer. | Getter is not directly called in tests; it is a separate public observation method. |
| CMP-OM06 | MISSING | `ft_compress_stream_with_options` rejects compression level below `Z_DEFAULT_COMPRESSION`. | Resolver has a separate lower-bound condition; current test sets invalid window bits only. |
| CMP-OM07 | MISSING | `ft_compress_stream_with_options` rejects compression level above `Z_BEST_COMPRESSION`. | Separate upper-bound validation result and independent FT_TEST. |
| CMP-OM08 | MISSING | Stream resolver rejects `window_bits` below `COMPRESS_STREAM_MIN_WINDOW_BITS`. | Current invalid-window test uses a high value; lower bound not covered. |
| CMP-OM09 | COVERED | Resolver rejects `window_bits` above `MAX_WBITS`. | `test_ft_compress_stream_rejects_invalid_window_bits` sets 16 and asserts failure. |
| CMP-OM10 | MISSING | Resolver rejects memory level below `COMPRESS_STREAM_MIN_MEMORY_LEVEL`. | No direct invalid-memory-level call. |
| CMP-OM11 | MISSING | Resolver rejects memory level above `COMPRESS_STREAM_MAX_MEMORY_LEVEL`. | Separate upper-bound validation result. |
| CMP-OM12 | MISSING | Resolver rejects a strategy outside `Z_DEFAULT_STRATEGY`, `Z_FILTERED`, `Z_HUFFMAN_ONLY`, `Z_RLE`, and `Z_FIXED`. | Preset checks only valid defaults; no invalid strategy case. |
| CMP-OM13 | MISSING | Compression stream rejects input buffer size greater than `uInt` maximum. | Resolver explicitly checks input size; no oversized buffer call. |
| CMP-OM14 | MISSING | Compression stream rejects output buffer size greater than `uInt` maximum. | Separate option field validation; no oversized output size call. |
| CMP-OM15 | MISSING | Compression stream rejects zero output buffer size. | Existing deflate zero-buffer body sets input buffer to zero, output nonzero; the output-zero predicate is not selected there. |
| CMP-OM16 | MISSING | Decompression stream rejects zero input buffer size. | Existing inflate zero-buffer body sets output buffer to zero; input-zero predicate remains untested. |
| CMP-OM17 | COVERED | Decompression stream rejects zero output buffer size. | `test_ft_decompress_stream_with_options_rejects_zero_buffer` sets output buffer to zero and asserts failure. |
| CMP-OM18 | MISSING | A progress callback returning nonzero causes compression stream failure and receives a progress snapshot with byte counts/user context. | `compression_stream_dispatch_progress` maps callback nonzero to failure; no callback tests exist. |
| CMP-OM19 | MISSING | A cancel callback returning nonzero causes compression stream cancellation/failure and receives the configured context. | `compression_stream_check_cancel` maps nonzero to failure; distinct callback outcome from progress. |
| CMP-OM20 | MISSING | A progress callback returning nonzero causes decompression stream failure and receives progress snapshot. | Same helper is used by inflate but public operation and progress accounting are distinct. |
| CMP-OM21 | MISSING | A cancel callback returning nonzero causes decompression stream cancellation/failure. | Separate public stream outcome, not covered by compression wrapper case. |
| CMP-OM22 | MISSING | `snapshot(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Exact null-argument branch; incomplete snapshot type does not prevent passing a null pointer. No direct snapshot call exists in current tests. |
| CMP-OP02 | RESOLVED IN FOLLOW-UP | Fail destination vector growth after the scratch or frame allocation. | [CMP-CB03–05](compression_container_broader_followup.md) isolate each adapter with the CMA backend controller. |
| CMP-OP03 | MISSING | A valid compressed vector decompresses fully, but destination string growth fails; adapter returns failure and preserves existing destination, then succeeds on retry. | Distinct from scratch allocation failure: seed and initialize destination before cap; select payload size N greater than current capacity; cap at N so `decompress_buffer`'s scratch `cma_malloc(N)` succeeds, while `ft_string::assign_buffer` grows capacity to 2N and `resize_buffer` requests 2N+1. This isolates the destination mutation site deterministically. |
| CMP-OM23 | MISSING | Deflate stream input-buffer allocation fails under a cap below its configured request; return is failure and valid input/output descriptors remain caller-owned. | Set initialized options and valid descriptors, input/output sizes 32/64, cap 31; first request is `cma_malloc(32)` before zlib init. Record exact failure request (32) and verify CMA live-allocation snapshot returns to pre-call baseline after cap reset. |
| CMP-OM24 | MISSING | Deflate stream output-buffer allocation fails after input allocation succeeds; helper releases the input allocation and returns failure. | Configure 32/64 and cap 32; first request passes, second fails at 64. Record exact failure request (64) and compare live-allocation snapshot to baseline after cap reset. |
| CMP-OM25 | MISSING | Inflate stream input-buffer allocation fails under a cap below its configured request. | Same helper but distinct public decompression entry point. Use initialized valid options/descriptors and 32/64 sizes, cap 31; record failure request 32 and verify no live-allocation delta. |
| CMP-OM26 | MISSING | Inflate stream output-buffer allocation fails after input allocation succeeds; helper frees the first buffer. | Configure 32/64 and cap 32; assert request 64 failed and live-allocation snapshot returns to baseline after cleanup. |
| CMP-OM27 | MISSING | `ft_compress_stream_apply_speed_preset(nullptr)` is a safe no-op. | Explicit null-options early return; no direct null call. Separate public preset entry point. |
| CMP-OM28 | MISSING | `ft_compress_stream_apply_ratio_preset(nullptr)` is a safe no-op. | Distinct public preset entry point and null check. |
| CMP-OM29 | MISSING | A successful progress callback is invoked during compression and observes final byte totals and configured user data; stream completes successfully. | No progress callback tests found. Nonempty valid input ensures output is produced and callback dispatched. |
| CMP-OM30 | MISSING | A successful cancel callback is invoked during compression and permits stream completion; callback receives configured user data. | No cancel callback tests found; distinct callback type/outcome from progress. |
| CMP-OM31 | MISSING | A successful progress callback is invoked during decompression and observes byte totals/user data; stream completes successfully. | Inflate path dispatches progress separately after output writes. |
| CMP-OM32 | MISSING | A successful cancel callback is invoked during decompression and permits stream completion. | Inflate path cancellation observation is a distinct public stream path. |

## Adapter and Base64 scope

`ft_base64_encode/decode` is in the Compression public header but has a dedicated Base64 suite. Existing tests already cover encode/decode null arguments, allocation failure, empty encode/decode, overflow, invalid symbols in all quartet positions, malformed padding, trailing bytes, wrapped whitespace, unpadded final groups, round trips, and size reset on successful encode. These are not recounted. `test_compression_memory.cpp` currently covers string/vector round trips, decompression-to-string allocator failure, and in-place vector round trip.

| ID | Status | One-test behavior / exact outcome | Evidence |
|---|---|---|---|
| CMP-AM01 | MISSING | `ft_compress_string_to_vector` given an uninitialized input string returns failure without mutating an initialized destination vector. | Source rejects input when `is_initialised() != FT_TRUE`; all current adapter tests initialize the source string. |
| CMP-AM02 | MISSING | `ft_decompress_vector_to_string` given valid compressed input and an uninitialized destination string returns failure. | `compression_assign_string` checks destination initialization after successful decompression; no body supplies a default-constructed output string. |
| CMP-AM03 | MISSING | Compressing an initialized empty byte vector to an initialized output vector succeeds with a valid empty-input frame. | Adapter explicitly substitutes a static nonnull empty byte; vector round-trip uses only nonempty input. |
| CMP-AP01 | SOURCE-CONTRACT HOLD | `ft_compress_string_to_vector` with uninitialized output vector. | `resize` does not guard vector lifecycle before accessing storage; later `get_error` aborts, after an unsafe mutation path. Do not prescribe a reproducer or count an ordinary expected-return test. |
| CMP-AP02 | SOURCE-CONTRACT HOLD | `ft_compress_vector_to_vector` with uninitialized output vector. | Same `compression_store_in_vector` / vector `resize` issue. |
| CMP-AP03 | SOURCE-CONTRACT HOLD | `ft_decompress_vector_to_vector` with uninitialized output vector. | Same output vector issue; after decompression scratch allocation. |
| CMP-AP04 | SOURCE-CONTRACT HOLD | `ft_decompress_vector_to_string` with uninitialized compressed-input vector. | `ft_vector::size()` aborts through `errno_abort_if_uninitialised_or_destroyed`; no safe current-process assertion. |
| CMP-AP05 | SOURCE-CONTRACT HOLD | `ft_compress_vector_to_vector` with uninitialized input vector. | `ft_vector::size()` aborts before adapter returns. |
| CMP-AP06 | SOURCE-CONTRACT HOLD | `ft_decompress_vector_to_vector` with uninitialized input vector. | `ft_vector::size()` aborts before adapter returns. |
| CMP-AS01 | STRENGTHEN | Strengthen `test_ft_decompress_vector_to_string_reports_allocator_failure` to prove the existing cap-1 failure is the decompression scratch allocation and destination remains unchanged, then retry. | Its frame is prepared before cap and `output.initialize()` makes a one-byte empty string buffer under cap 1; valid nonempty decompression then requests exact uncompressed length N>1 and fails at scratch `cma_malloc(N)`. Improve by initializing/seeding output before cap, asserting `g_cma_malloc_failure_for_test.size == N` and phase `allocation limit`, checking old bytes/size, resetting cap, then retrying. This preserves the historic scratch failure behavior; CMP-OP03 separately tests destination growth failure. |

## Historical CMP row reconciliation

| Historic row | Reconciliation |
|---|---|
| CMP-L01 | COVERED for successful initialize/enable/disable/destroy transitions and concurrency, by `test_compress_stream_options_thread_safety_transitions_are_safe`. Does not prove failed native mutex initialization. |
| CMP-L02 | COVERED for disable releasing mutex, re-enable creating it, and destroy success, by `test_compress_stream_options_disable_thread_safety_releases_mutex`; CMP-LS01 adds the missing post-destroy null assertion. |
| CMP-L03 | Replaced by the [options follow-up](compression_options_lifecycle.md). CSO-G03-U/D cover the earlier two candidate guards and the other CSO rows specify remaining scope. The regressions CMP-LM01/LM02a/b verify the authoritative lifecycle rules after source correction; CMP-LM03 is an additional native mutex failure case. |
| CMP-L04 | Remains PROVISIONAL as CMP-LP01; reinitialization after destroyed state has no stated reset contract. |
| CMP-O01 | COVERED for oversize buffer compression/decompression. |
| CMP-O02 | COVERED narrowly for decompression scratch-allocation failure through the string adapter; CMP-AS01 strengthens it with the exact request, unchanged destination, and retry. Direct buffer API allocation failure is separately CMP-MM07; destination growth failure is CMP-OP03. |
| CMP-O03 | COVERED for deflate init/read/process/buffer-exhaustion/write failure statuses. The corresponding 5 post-failure retry assertions are strengthening CMP-MS01–MS05; they do not prove resource leak freedom absent explicit tracked-resource assertions. |
| CMP-O04 | COVERED for inflate init/read/process/buffer-exhaustion/stream-error/write/trailing/truncated statuses. The corresponding 8 post-failure retry assertions are strengthening CMP-MS06–MS13; they do not prove resource leak freedom absent explicit tracked-resource assertions. |
| CMP-O05 | Retire this historical MISSING row as covered; its five actual deflate failure bodies already assert failure statuses. Optional retry strengthening is split across CMP-MS01–MS05. |
| CMP-O06 | Retire this historical MISSING row as covered; its eight actual inflate failure bodies already assert failure statuses. Optional retry strengthening is split across CMP-MS06–MS13. |
| CMP-O07 | CMP-CB03–05 in the container follow-up resolve provisional CMP-OP02 for the three vector-resize failure sites. Destination string allocation failure is a distinct, precisely isolated MISSING case (CMP-OP03). |

## Count summary

- **MISSING: 44** (1 lifecycle row, 30 stream/options/callback/allocation rows, 9 buffer rows, and 4 adapter rows).
- **Remaining provisional contract: CMP-LP01.** CSO-G03-U/D and CMP-CB03–05 resolve the prior candidates CMP-L03a/b and CMP-OP02.
- **SOURCE-CONTRACT HOLDS: 7** (CMP-LM04 and CMP-AP01–AP06). The [contract follow-up](compression_options_contract_cases.md) counts CMP-LM01/LM02a/LM02b separately from this historical subtotal.
- **STRENGTHEN: 15** (CMP-LS01, CMP-MS01–MS13, and CMP-AS01).
- Historical CMP-O05/O06 are strengthening aliases, not additive missing cases; CMP-O07 remains provisional.
- Accepted split: **1 lifecycle MISSING** (CMP-LM03) and **43 other MISSING**. The options follow-up supersedes the older CMP-L03a/b proposals and includes the child-process requirement. Two historical MISSING parents (CMP-O05/O06) retire as covered, yielding **+42 net** (44 current minus two retired) by the existing ledger arithmetic. The historical aggregate prints 4 MISSING / 7 PROVISIONAL, while detailed CMP-L01–L04/O01–O07 rows enumerate only 3 MISSING / 2 PROVISIONAL; preserve the unidentified old row in the hybrid baseline until traced.

## Evidence reviewed

- API and contract: `Libft/Modules/Compression/compression.hpp`, `README.md`.
- Source: `Compression_zlib.cpp`, `Compression_stream.cpp`, `Compression_base64.cpp`, `compression_stream_test_hooks.hpp`.
- Tests: exact FT_TEST bodies in `Libft/Test/Test/test_compression.cpp`, `test_compression_memory.cpp`, `test_compression_stream.cpp`, and `test_compression_base64.cpp`.
- Historic rollup: `Libft/Docs/missing_test_case_count.md`, CMP-L01–L04 and CMP-O01–O07.
