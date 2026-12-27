# Compatebility mapped storage I/O review

See [implementation and verification results](compat_mapped_query_batch.md) for the current status of this original plan.

This pass adds 23 ordinary runtime cases and one strengthening to an existing Storage body. No historical MISSING parent is retired. The cases target the two compatibility entry points in [Compatebility_storage_memory_mapped.cpp](../../Modules/Compatebility/Compatebility_storage_memory_mapped.cpp) and keep caller-level transaction and publication tests in the Storage and File ledgers.

## Mapped write

Use a regular disposable fixture opened through `cmp_open` on Windows so a successful CRT descriptor also has the tracked HANDLE needed by the adapter. Verify native resources acquired by the adapter separately from the caller-owned descriptor, which the adapter must leave open.

| ID | Independent test case |
|---|---|
| CMW-01 | Pass a negative descriptor with a valid buffer and count. Verify INVALID_ARGUMENT before a native call. |
| CMW-02 | With a valid descriptor, pass null buffer and positive count. Verify INVALID_ARGUMENT and exact fixture contents unchanged. |
| CMW-03 | Pass a length above the signed native offset limit with a live regular descriptor. Verify OUT_OF_RANGE before resize or buffer access. Establish the observed native call count through the fixture rather than attempting a real oversized write. |
| CMW-04 | On Windows pass a live untracked CRT descriptor from the native open API. Verify INVALID_HANDLE and the file remains unchanged. This tests the tracking check, not an already-closed descriptor. |
| CMW-05 | On Windows force the native seek to fail before the resize attempt. Verify IO, no resize or mapping call and an unchanged file. Use a one-shot test-build seam with an otherwise valid descriptor. |
| CMW-06 | Use a read-only regular descriptor and verify the resize stage fails with IO and the original file contents remain intact. Observe the actual native call reached. On Windows this case requires successful seek followed by a failed `SetEndOfFile`. |
| CMW-07 | Pass a null buffer with count zero on a writable tracked descriptor for a nonempty file. Verify SUCCESS, actual length zero and no mapping attempted. |
| CMW-08 | Write a shorter binary payload containing embedded zeroes to an existing disposable file. Verify exact bytes after reopening, exact shortened length, and that the caller can still close its descriptor. |
| CMW-09 | On Windows allow successful seek and resize, then force `CreateFileMappingA` to fail. Verify IO, no view, no mapping handle published, and caller descriptor still usable. |
| CMW-10 | Force view creation failure after successful resize. Verify IO and confirm any native mapping handle is closed. Observe `MapViewOfFile` on Windows or `mmap` on POSIX. |
| CMW-11 | Permit successful map and exact data transfer, then fail the map-view flush through its native adapter. Verify IO and that unmap and mapping-handle cleanup are attempted. This is separate from the caller's later durable file sync. |
| CMW-12 | Permit successful map and flush, then simulate an unmap failure at the corresponding stage. Verify IO and that the Windows mapping-handle close is still attempted. Independently arrange fixture cleanup of the test mapping. |

Resize occurs before mapping, so post-resize failure can modify the descriptor's underlying file. The low-level assertions use disposable files. Preserving an already published snapshot belongs to the staging caller. CMW-05 and CMW-09–12 require exact native failure seams at those calls. Using a write hook for a different API or a file descriptor that fails the initial guard would not cover these rows.

## Mapped read

Keep the callback context alive throughout the call and copy observed payload during invocation. Never dereference a view after return. Capture callback call count and resource release evidence separately.

| ID | Independent test case |
|---|---|
| CMR-01 | Pass null path and a valid callback. Verify INVALID_ARGUMENT and zero callback invocations. |
| CMR-02 | Pass a valid file path and null callback. Verify INVALID_ARGUMENT without opening a native handle. |
| CMR-03 | Pass a missing leaf in an existing test directory. Verify NOT_FOUND and no callback. |
| CMR-04 | Pass a path beneath a missing parent directory. Verify NOT_FOUND and no callback consistently across the platform adapters. The Windows source currently special-cases only `ERROR_FILE_NOT_FOUND`, unlike the other file wrappers which also recognize `ERROR_PATH_NOT_FOUND`. |
| CMR-05 | Pass an existing empty file. Verify EMPTY, no callback and closure of the opened descriptor or handle. |
| CMR-06 | Read a known binary file containing embedded zeroes. Verify exactly one callback, the exact length and bytes, and identity of the supplied context pointer. |
| CMR-07 | Return a distinct error from a callback invoked on a valid nonempty view. Verify the callback status is propagated and the mapping is released before returning. |
| CMR-08 | Throw a distinct exception from a successfully invoked C++ callback. Verify it propagates and the view is released. The current unmap is reached only after normal callback return. |
| CMR-09 | Let native open succeed and force length-query failure. Verify INVALID_OPERATION, no callback or mapping, and that the opened file is closed. |
| CMR-10 | On Windows force mapping object creation failure after a successful open and nonzero length query. Verify INVALID_OPERATION, closed input handle and no callback. |
| CMR-11 | Force the native view creation to fail after open and size discovery succeed. Verify INVALID_OPERATION, no callback and closure of all previously acquired handles or descriptors. |

Separate mapped-read failure cleanup from callback-output correctness. Verify view release with a scoped native-call observation on supported builds, rather than treating successful pathname deletion as proof that no mapped view survives. The callback type is not `noexcept`; CMR-08 records the cleanup requirement for a throwing callee. The precedence of a callback result and a subsequent native unmap failure is unresolved because the current reader ignores the release result.

## Existing caller evidence

The Storage snapshot round trip reaches successful mapped reads and writes with serialized JSON. `test_storage_kv_store_mapped_flush_preserves_snapshot_on_sync_failure` injects the durable file-sync error in the staging caller, then verifies that its previously published contents survive. Add a scoped witness that the injected sync operation was reached before relying on its returned IO status, then verify the prior snapshot as the body already does. Do not reuse that injection as evidence of a native view flush failure.

The higher-level mapped writer uses `file_replace_stream(..., FT_TRUE)`. The adapter's own flush does not, by itself, establish durable publication. Native Windows builds and execution of all proposed fixtures remain pending.
