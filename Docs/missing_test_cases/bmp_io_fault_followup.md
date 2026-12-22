# BMP file I/O and allocator fault follow-up

The [BMP implementation](../../Modules/BMP/bmp.cpp), [file stream wrappers](../../Modules/System_utils/System_utils_file_stream.cpp) and [BMP tests](../../Test/Test/test_bmp.cpp) establish which operations the fixtures reach. This replaces the overlapping provisional descriptions BMP-F08, BMP-P42 and BMP-P43 with individual cases. Keep BMP-F01–07, BMP-D23 and BMP-E15/E16 counted in the [original ledger](bmp.md).

## Allocation origin for existing rows

- **BMP-F07** uses a valid test-owned regular BMP file. Windows path translation allocates the filename, then stream construction allocates the outer `pt_mutex` and the native `std::mutex` before BMP allocates the file staging buffer. A per-request cap must permit all three requests. With the seek seam, prefer arming the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) just after the successful rewind so the next allocation is the staging buffer. Observe the rejected file-length request, one close, empty D state and retry. The current staging failure closes the stream but leaves a fresh object in U. The expected D state after partial work follows [AGENTS.md](../../AGENTS.md).
- **BMP-D23** can decode a 58-byte 1×1 BMP from memory. Deny the 4-byte RGBA buffer request after preparing the receiver and check that exact size. This reaches the allocation without opening a stream.
- **BMP-E15** can save a 1×1 initialized image at 32 bits per pixel and deny the 58-byte encoded buffer. Verify the output path was never opened.
- **BMP-F06** already covers a file larger than the caller's maximum. Assert D and release of the opened stream in that case, because the rejection occurs after file setup. The current path closes the stream without updating U.

## Independent transfer and stream fault cases

Use a scoped test-build seam for seek, tell, read and close. Count real stream open/close pairs and keep actual cleanup enabled. To exercise short native reads, forward a bounded portion of a request to the actual adapter. For read errors, select exactly the requested stage. For synthetic close-result tests, release the stream through the real close path before reporting the injected result. Those rows verify BMP's handling of a reported failure. Whether a stream remains caller-owned after an actual native close error is a separate System_utils contract.

Save writes already have a seam. `su_fwrite` calls `su_write`, whose `LIBFT_TEST_BUILD` syscall hook can limit or fail the underlying writes. Use only a temporary regular file and reset the hook before asserting or retrying. Use the existing stream-allocation override and close-result observation for wrapper construction failures. Inspect live CMA slots before fixture cleanup when checking release of staging bytes.

| ID | Independent case | Exact outcome and fixture |
|---|---|---|
| BMP-FIO-01 | Load end-seek failure | Fail the first seek after opening a valid test-owned regular file. Require exactly one close, no tell or read, FT_ERR_IO and an empty D receiver. The current early return omits the state transition. |
| BMP-FIO-02 | Load tell failure | Let the end-seek work and fail only tell. Require one close, no rewind/read, FT_ERR_IO and an empty D receiver. The current early return omits the state transition. |
| BMP-FIO-03 | Load rewind failure | Let the size query finish, then fail SEEK_SET. Require one close, no staging/read, FT_ERR_IO and an empty D receiver. |
| BMP-FIO-04 | Load short reads complete | Limit each native read to a small positive span of the real file. Observe the remaining count decrease and the buffer advance. Require correct pixels and one close. |
| BMP-FIO-05 | Load first read returns zero | Allow staging and return zero to a positive read request. Require FT_ERR_IO, empty D receiver, one close and staging release before cleanup. |
| BMP-FIO-06 | Load first read fails | Return a hard I/O error for the first native read. Require FT_ERR_IO, empty D receiver, one close and staging release. |
| BMP-FIO-07 | Load zero after progress | Read a small real prefix and return zero on the next read. Require FT_ERR_IO, empty D receiver, one close and release of the partially filled staging buffer. |
| BMP-FIO-08 | Load read error after progress | Read a small real prefix and fail the next read with a hard error. Verify the remaining request, FT_ERR_IO, empty D receiver, one close and staging release. |
| BMP-FIO-09 | Load close error after a full read | Use a test seam that releases the real stream and reports a synthetic close error. Require FT_ERR_IO, empty D receiver and released staging storage before decoding. The current read path ignores the close result. |
| BMP-FIO-10 | Save completes positive short writes | Use the write hook to forward short slices to the real adapter. Verify requested count and pointer progression, FT_ERR_SUCCESS and exact encoded file bytes. |
| BMP-FIO-11 | Save first write returns zero | Return zero for the first positive write. Require FT_ERR_IO, no further write and unchanged image. Closing and staging release still run. |
| BMP-FIO-12 | Save hard write error after progress | Write a small real prefix, then return a negative result with EIO. Require FT_ERR_IO, one close, released staging storage and unchanged image. Verify normal retry overwrites the partial file. |
| BMP-FIO-13 | Save close error after a full write | Use a test seam that releases the real stream and reports a synthetic close error. Require FT_ERR_IO, released staging storage and unchanged image. |
| BMP-FIO-14 | Path load decoded-pixel allocation failure | Permit the stream setup and file staging, then arm the CMA controller after the successful close so it denies only the 4-byte RGBA allocation for an ordinary 1×1 fixture. Require FT_ERR_NO_MEMORY, D with empty fields, and staging release. Verify exact failed request and retry. |
| BMP-FIO-15 | Path load stream-wrapper allocation failure | Force the System_utils stream wrapper allocation failure after successful open. Require FT_ERR_FILE_OPEN_FAILED, no BMP staging allocation, and recorded descriptor-close success from the stream fixture. |
| BMP-FIO-16 | Save stream-wrapper allocation failure | Permit encoding and opening the test-owned file, then fail stream wrapper construction. Require FT_ERR_FILE_OPEN_FAILED, released encoded buffer and successful descriptor close. The file may already have been truncated. |
| BMP-FIO-17 | Load empty regular file | Use an actual zero-length temporary file. Require the exact size rejection, a closed stream and an empty D receiver after the decode rejects the empty input. |

**Count.** 17 additional ordinary cases. The older I/O proposals were provisional, so promoting their individual cases adds no MISSING-parent retirement. Native execution and the new read/seek/close seams are pending.
