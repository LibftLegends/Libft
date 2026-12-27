# JSON stream broader follow-up

[JSON streaming draft registrations](json_stream_drafts.md) are awaiting compilation and execution. The original audit follows.

Reviewed [reader implementation](../../Modules/JSon/json_stream_reader.cpp), [reader interface](../../Modules/JSon/json_stream_reader.hpp), [writer implementation](../../Modules/JSon/json_stream_writer.cpp), [writer interface](../../Modules/JSon/json_stream_writer.hpp), [reader tests](../../Test/Test/test_json_stream_reader.cpp), and [event/writer tests](../../Test/Test/test_json_streaming.cpp). The current bodies cover small-buffer file parsing, callback failure, a successful CMA allocation budget, escaped strings, one-byte numeric parsing, reader event order and long decoded spans, writer round-trip, partial writes, reuse after a failed document, and callback over-reporting. Keep proposed inputs bounded and valid unless a case explicitly selects an ordinary callback or allocation failure.

## Reader: lifecycle and ownership

| ID | Independent test and oracle |
|---|---|
| JSR-01 | Initialize a callback reader, capture its owned buffer and capacity, then reinitialize with a different callback and capacity. Require success, new callback/user data, reset cursor/EOF/error fields, and a different live owned buffer; destroy and confirm tracked reader allocations are released. |
| JSR-02 | With a live reader and a valid second callback, set a small nonzero CMA allocation limit so the replacement buffer allocation fails. Require `FT_ERR_INVALID_STATE`, `reader.error_code == FT_ERR_NO_MEMORY`, and the original buffer/callback/cursor state still usable; reset the limit once, then destroy and verify cleanup. |
| JSR-03a | Initialize and destroy the reader, then destroy again. Require zero retained allocations and cleared fields after the second call. The current second destroy can allocate a new mutex just to free it, so assert no new allocation as part of the idempotent-cleanup contract. |
| JSR-03b | Initialize, destroy, and reinitialize a reader. Parse bounded valid content on the reused object and verify caller-owned callback data remains live. |
| JSR-04 | Existing evidence only. One-byte numeric parse and normal traversal are already asserted. JSR-05 selects the short-positive-read behavior separately. |

## Reader: ordinary I/O, callback, and allocation failures

| ID | Independent test and oracle |
|---|---|
| JSR-05 | Callback returns a short positive read on every call for valid JSON, then zero at EOF. Require successful traversal, correct event sequence, one end-document event, and no accidental interpretation of a short read as EOF. |
| JSR-06 | During traversal of a valid tiny document, the callback reports the documented I/O failure sentinel after one successful chunk. Require failure, reader error `FT_ERR_IO`, no end-document event, and normal teardown. Legacy free-wrapper parse-failure coverage checks null. |
| JSR-07 | Event callback returns failure on a selected ordinary event (for example the second scalar). Require immediate traversal failure, no later events, callback failure propagated in reader diagnostics, and reader remains destroyable. |
| JSR-08 | With prepared reader and wholly valid input, deny the first string scratch growth beyond 32 bytes. Use the CMA reallocation counter around a traversal that skips prior DOM allocations. Require the selected growth attempt, no emitted truncated string event, and exact no-memory diagnostic. |
| JSR-09 | Fail a later tree-item allocation after a first item is constructed in a bounded valid input. Record exact allocation stage and verify all prior tree allocations are freed. Use a scoped backend ordinal traced on the successful control path or a seam at the actual item allocation. |
| JSR-10 | Use a valid bounded number token spanning several reader fills, then inject failure on the token scratch growth allocation. Require no truncated numeric event/value and no leaked scratch or reader buffer. |
| JSR-11 | Use a real temporary file containing valid JSON; exercise a normal short final read and EOF via `json_stream_reader_init_file`. Require success and confirm destroy leaves the `FILE *` open for caller use. |

## Writer: lifecycle, ownership, and ordinary sink behavior

| ID | Independent test and oracle |
|---|---|
| JSW-01 | Initialize a writer, emit a bounded nested object/array document, finish, then reset and emit a second document to the same sink after discarding the first bytes. Require exact second-document bytes, preserved callback/user data, and retained context capacity; destroy releases the context allocation. |
| JSW-02a | Initialize and immediately destroy a writer before any events. Require no context allocation and cleared callback state. |
| JSW-02b | Destroy a writer twice after a document allocated its context stack. Require no retained context or duplicate free. |
| JSW-02c | Reinitialize an explicitly destroyed writer and write a valid scalar root. Verify exact bytes. |
| JSW-03 | Existing-body correction: verify the exact unaccepted suffix and remaining length on each callback in the registered fixed-cap short-write test. Do not count ordinary partial writes again. |
| JSW-04 | Sink accepts an initial prefix then returns zero for a positive remainder. Require `FT_ERR_IO`, writer enters failed state, the emitted prefix is exactly the accepted prefix, and subsequent process/finish calls fail until reset. |
| JSW-05 | Covered error category. The unsigned callback reports failure as zero or an oversized result; JSW-04 selects zero after prior progress and the existing over-report body covers the other rejection predicate. |
| JSW-06 | Encode a bounded string containing each JSON control escape plus quote, slash, backslash, and ordinary multibyte UTF-8 bytes. Require exact JSON escaping for controls/quotes/backslashes and byte-preserving pass-through of ordinary bytes; feed output to reader and compare the counted decoded value. |

## Writer: allocation failure checkpoints

| ID | Independent test and oracle |
|---|---|
| JSW-07 | Start a document and fail the first context-stack allocation while processing a nested begin-object/begin-array event. Require `FT_ERR_NO_MEMORY` in `writer.error_code`, no context entry committed, and destruction releases any owned allocation. The already accepted opening delimiter may remain in the sink; assert this prefix explicitly. |
| JSW-08 | Grow nesting through the initial four contexts and fail the next capacity growth. Require failure at the fifth context push, prior context allocation remains owned and freeable, writer cannot continue until reset, and no stale context pointer is lost. After resetting the budget, reset the writer and successfully emit a shallow valid document. |
| JSW-09 | After stack capacity has been allocated, set allocation failure and process additional events that fit existing capacity. Require success and stable stack pointer/capacity, demonstrating reuse does not allocate. |

## Held contracts and scope

- Reader callback contract: a positive return is the number of bytes produced, zero means EOF, `(ft_size_t)-1` means I/O failure, and counts above the offered capacity are rejected as `FT_ERR_IO`. Reader buffer and parse scratch allocations are library-owned; callback context and `FILE *` remain caller-owned.
- Reader tests should distinguish parse result/status from the reader's `error_code`; parse callbacks may observe events before a later ordinary error, so assert the exact event prefix and absence of `END_DOCUMENT` on failure.
- Writer callback contract: positive short counts are retried on the remaining suffix, zero and over-reporting are I/O errors. Emitted bytes cannot be rolled back; reset starts a new logical document while retaining callback and scratch storage, and the caller discards bytes from an abandoned document.
- Writer nesting storage is library-owned and grows from four entries by doubling. Test stack identity/capacity and destruction/recovery without depending on allocator internals beyond scoped CMA limits.
- For every `cma_set_alloc_limit` case, set one nonzero limit for the scenario, restore it once before assertions or follow-up work, and isolate process-global allocation-limit cases. Use allocation tracking around public operations for cleanup checks; do not infer leak freedom solely from a null result.
- Keep cases disjoint from malformed-token and hostile-input campaigns. This list covers valid bounded documents plus expected short reads/writes, EOF, callback failure, over-reporting, and scoped allocation failure.

**Count.** 20 independently specified cases, excluding JSR-04 and JSW-03/05. JSR-03 and JSW-02 are split into five one-case registrations. Seven lifecycle cases (JSR-01/02/03a/03b and JSW-02a/02b/02c) replace grouped PAR-10. JSW-03 strengthens one existing body.
