# Compatebility memory protection and file-size fixtures

See [implementation and verification results](compat_io_batch.md) for the current status of this original plan.

This pass adds 20 ordinary runtime cases and two corrections to existing bodies. No historical MISSING parent is retired. Earlier descriptor I/O cases remain in the [file I/O ledger](compat_file_io.md).

## Platform memory mapping and protection

| ID | Independent test case |
|---|---|
| CMF-01 | Map one system page with `cmp_cma_memory_map_read_write()`. Verify the fresh page is zeroed and writable before unmapping. The current protection cycle seeds bytes before checking contents. |
| CMF-02 | Map two Windows pages, protect only one full page and query both via `VirtualQuery`. Verify the target becomes inaccessible and its neighbor remains writable. Restore the target and release the entire mapping before asserting. |
| CMF-03 | Try restoring read/write access to a Windows region reserved without committing pages. Verify INVALID_STATE and release the original reservation. The existing native failure registration calls the no-access wrapper. |
| CMF-04 | Pass a page-aligned interior address of a two-page Windows mapping to the release wrapper. Verify INVALID_STATE and release through the original base address. Detect an unexpected success before attempting cleanup. |
| CMF-05 | Inject a native allocation failure at the Windows `VirtualAlloc` call for a small valid request. Verify the native site is reached and the wrapper returns null. A deterministic test-build seam is pending, so this is not credited to the zero-size guard. |

Use the real native page-size query for the fixtures. The existing combined guard registration already covers zero-size and null-argument behaviors. The source's Windows page-size failure guard requires a zero native report despite a non-null result structure. It has no deterministic seam today. Keep the 32-bit-only native size narrowing checks separate from the current x64 runtime schedule.

## Descriptor and stream length

| ID | Independent test case |
|---|---|
| CMF-06 | Call `cmp_file_descriptor_size` on a valid regular-file descriptor with a null output. Verify INVALID_ARGUMENT. |
| CMF-07 | Call `cmp_file_descriptor_size` with a negative descriptor and a nonzero output sentinel. Verify IO and output reset to zero without invoking the platform descriptor conversion. |
| CMF-08 | Read the length of a real empty regular file through `cmp_file_descriptor_size`. Verify SUCCESS replaces a nonzero sentinel with zero. |
| CMF-09 | Call `cmp_file_stream_size` with a live regular stream and null output. Verify INVALID_ARGUMENT. |
| CMF-10 | Wrap the read endpoint of a real pipe in a live stream. Call `cmp_file_stream_size` and verify IO and a cleared size output. This passes the pointer guards and tests the native size path on a non-file device. |
| CMF-11 | Pass a null stream to `cmp_file_stream_seek_absolute`. Verify INVALID_ARGUMENT. |
| CMF-12 | Pass an open pipe stream to `cmp_file_stream_seek_absolute` with a small representable position. Verify IO from the native seek. |
| CMF-13 | Pass a live regular stream a position beyond the native signed range. Verify OUT_OF_RANGE and the next read remains at the original position. |
| CMF-14 | Seek a live regular stream to a small nonzero byte position through `cmp_file_stream_seek_absolute`. Verify successful return and that the next byte matches that position. The existing position-preservation test uses the separate descriptor seek helper. |
| CMF-15 | In native Windows, use an explicitly sparse disposable regular file with logical length above the signed 32-bit boundary. Verify `cmp_file_descriptor_size` returns the full extent. Establish sparse support before extending the logical length. Do not write a large payload. |

The existing `test_cmp_file_stream_size_preserves_position` asserts exact size, byte position and valid-argument stream behavior, as well as a null-stream rejection. Its setup and cleanup should remain independent of other tests using the same file.

## Path metadata and destination preparation

| ID | Independent test case |
|---|---|
| CMF-16 | Ask `cmp_file_get_size_and_mtime` for both outputs on a missing file inside an existing directory. Verify NOT_FOUND in the return and explicit error output, plus zeroed size and time. |
| CMF-17 | Ask `cmp_file_get_size_and_mtime` for neither output on a valid file path. Verify INVALID_ARGUMENT in the return and error output. |
| CMF-18 | Call `cmp_file_get_size_and_mtime` with a null path and both result fields set to sentinels. Verify INVALID_ARGUMENT and both fields reset. |
| CMF-19 | For a native Windows sparse regular file with logical length beyond the signed 32-bit boundary, verify `cmp_file_get_size_and_mtime` returns the full size and a valid modification time. The path adapter uses `_stat`; establish the actual selected CRT layout during implementation and use an explicit wide-size variant if needed. CMF-15 targets the different descriptor implementation. |
| CIO-29 | On Windows, pass an invalid source descriptor to `cmp_prepare_file_copy_destination` with a valid writable, disposable destination. Verify failure and preserved destination contents and size, consistent with the POSIX preflight. The Windows source currently does not reject failure at the source-handle query before proceeding to truncation. Use an isolated invalid-parameter fixture or validate the negative descriptor before entering the CRT. |

CIO-29 was provisional and excluded from the earlier rollup. Its destination is a disposable test fixture. It does not duplicate CIO-25, which fails destination validation, or CIO-26, which targets the separate POSIX implementation. Use guards and cleanup that preserve the test runner's CRT invalid-parameter handling.

## Existing-body corrections

- In `test_compatebility_cma_platform_maps_protects_restores_and_unmaps`, use the Windows native query to assert inaccessible state before restoring protection, then assert writable protection after restoration. The current status and data checks also pass if the no-access step returns success without changing protection. Do not read the protected page.
- In `test_cmp_file_stream_size_preserves_position`, reinitialize the size sentinel before the null-stream call and separate the reported stream and descriptor results before asserting. Its cited ledger entry incorrectly says the body does not assert read payload. It checks both the pre-query byte and the next byte after querying size.

The Windows allocation, protection and file-size fixtures are specified from repository source. Native execution and the proposed allocation failure seam are pending.
