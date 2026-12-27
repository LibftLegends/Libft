# GetNextLine file wrapper follow-up

[All 18 file wrapper cases](get_next_line_wrapper_batch.md) passed on Windows and Linux.

This static audit covers [the file wrappers](../../Modules/GetNextLine/get_next_line_stream_helpers.cpp), their [compatibility open and close calls](../../Modules/Compatebility/Compatebility_file_io.cpp), and the [direct GetNextLine tests](../../Test/Test/test_get_next_line.cpp). It accepts 13 ordinary cases. Six retain prior provisional IDs from the [C API inventory](get_next_line_c_api.md).

## Argument validation and open failures

| ID | Independent fixture and required outcome |
|---|---|
| GFW-01 | Call `ft_read_file_lines` with an open descriptor and buffer size `SIZE_MAX`. Require invalid argument before a read, with the caller's vector and descriptor position unchanged. The current wrapper omits the upper bound checked by `get_next_line` and can report success. |
| GFW-02 | Call `ft_open_and_read_file` with a valid temporary path and buffer size `SIZE_MAX`. Require invalid argument before path opening. Count calls at the wrapper's open boundary. |
| GNL-CA-OFR-P05 | Read a known absent name inside a fresh temporary directory. Require `FT_ERR_NOT_FOUND` and unchanged vector contents. On Windows, verify the failed native open was recorded and distinguish it from CRT state left by an earlier call. The fixed wrapper needs to consume the compatibility open status. |
| GFW-03 | Fail the native path-open call with a mapped access-denied status. Require that exact mapped failure, an unchanged vector, and no read or close attempt. Use the existing status-returning System_utils open path or a seam that observes the actual wrapper open call. |

On Windows, `cmp_open` records a failed `CreateFileA` status separately from CRT `errno`. Reading only `errno` in the wrapper can return an unrelated error or generic I/O failure. The [System_utils open status wrapper](../../Modules/System_utils/System_utils_file_open.cpp) already queries the compatibility status. Its test hook applies only to `su_open_with_error`. Using it against the current direct `cmp_open` route would leave the intended call untested.

## Line construction and error propagation

Make the output vector initialized and seed it with a sentinel string. When the fixture needs an earlier successfully read line, assert the prefix already present at the targeted failure. The counter snapshot must show the exact operation failed before any cleanup. Use a scoped fixture that identifies the phase by call and operation, or replay a pinned successful allocation trace to select the matching call. Warming the descriptor cache by consuming fixture text would change the target offset. If using the CMA failure controller, release controller-owned cache and vector storage before ending it because its end routine frees outstanding slots.

| ID | Independent fixture and required outcome |
|---|---|
| GNL-CA-RFL-P01 | Allow a complete C line to be returned, then fail the first string-data reallocation inside `ft_string::initialize(line_buffer)`. Require the conversion error to be returned, the C line to be freed, and the previous vector entries to remain intact. Observe that the descriptor cache is cleared and the borrowed descriptor remains open. |
| GNL-CA-RFL-P02 | Fill vector capacity before reading. Let one line buffer and its temporary `ft_string` allocate successfully, then deny the vector's new element-storage allocation on push. Verify the target is an allocation for vector elements, the temporary line storage is released, earlier entries remain present, and the descriptor cache is cleared. |
| GFW-04 | Let the first line be appended, then have the read seam return an I/O failure on the next descriptor read. Require the exact read error, preserved successful prefix, and cleared descriptor cache. The borrowed descriptor must remain valid. |
| GFW-05 | Let the first line be appended, then fail the next line's read-buffer allocation before reading further data. Require `FT_ERR_NO_MEMORY`, preserved successful prefix, no read during the failed attempt, and cleared cache. Use a phase-specific allocation observation so the failure cannot be confused with line conversion or vector growth. |
| GFW-06 | Call `ft_read_file_lines` on an empty open file with a preexisting vector entry. Require success, unchanged vector, and a still-open descriptor. This establishes normal EOF behavior independently of read or allocation failure. |

GFW-04 and GFW-05 split the previously unestimated GNL-CA-RFL-U01. The C API intentionally uses null for both EOF and failure. The status-returning vector wrapper needs an internal status path so it can distinguish failure from successful EOF while preserving completed lines. The proposed cases do not change the public C API's null return.

## Owned descriptor and return precedence

Observe the open and close operations using a scoped wrapper-boundary seam that records the returned descriptor and checks the corresponding close call. Use native descriptor validity to distinguish actual closure from a close attempt. Avoid relying on file deletion or opening a new descriptor and inferring a match from reuse.

| ID | Independent fixture and required outcome |
|---|---|
| GNL-CA-OFR-P01 | Open and read a valid file successfully, then have the paired close report a recognizable failure. Require the close error and the complete read output. Use a scripted close that closes the descriptor for fixture safety and reports the injected status at the boundary. |
| GNL-CA-OFR-P02 | Allow open, force a line-conversion failure, then report a different close error. Require one close attempt on the opened descriptor and the conversion error as the final result. |
| GNL-CA-OFR-P06 | Allow open and fail line conversion, with a successful real close. Require the original reading error, retained completed vector entries, and demonstrated closure of the exact opened descriptor. This covers the previously separate closure assertion OFR-P04. |
| GFW-07 | Open an empty file by path. Require success with no added entries and closure of the observed descriptor. Keep the existing OFR-M04 nonempty success case and include the OFR-P03 closure assertion in that same case. |

The existing `test_read_file_lines_keeps_moved_strings_in_order` covers nonempty reading and a final line without a newline. No existing tests need rewriting to reach the 13 cases above. Passing a vector in an inactive state and the behavior if cache cleanup itself fails need separate contract review.
