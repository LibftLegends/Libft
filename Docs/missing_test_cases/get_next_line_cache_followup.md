# GetNextLine descriptor-cache follow-up

[13 cache, read and join cases plus two support tests](get_next_line_cache_batch.md) passed on Windows and Linux. The support tests are separate from the production count.

This static audit checks the [descriptor-cache implementation](../../Modules/GetNextLine/get_next_line.cpp), [direct tests](../../Test/Test/test_get_next_line.cpp), and [prior C API inventory](get_next_line_c_api.md). It adds seven missing production cases, one existing-body correction, and two test-support cases. The ten previously accepted C API cases retain their IDs.

The original C API ledger listed five unestimated sites. The [file wrapper follow-up](get_next_line_file_wrapper_followup.md) resolves the fifth, post-prefix read/allocation failure, as two separate cases. Four sites remain unestimated.

## Corrected fixtures for previously accepted cases

- **GNL-CA-CLR-M03:** Use a regular file with two distinct lines. After the first result, check the native offset to establish that read-ahead reached the second line's bytes. Clear the entry and verify the offset is unchanged. Seek explicitly to the start, then require the first line again. A surviving leftover would return the second line. Clear and close during cleanup.
- **GNL-CA-RST-M03:** Populate two regular files with distinct first and second lines. Verify each descriptor read ahead, reset the cache, and check both offsets remain unchanged. Reposition both descriptors explicitly to the start and require each first line. Clear and close both descriptors and reset afterward.

The cache operations do not rewind native descriptors. The existing allocation tests use clear/reset during cleanup but do not assert populated-cache discard and reuse.

## Newly accepted cases

| ID | Independent fixture and required outcome |
|---|---|
| GNL-CA-STR-P01 | Under a CMA controller, own both input strings and fail the single result allocation. Require null, the combined byte count plus terminator as the failed request, and both inputs still live and unchanged. Free both explicitly. The function consumes only the first input, on success. |
| GNL-CA-CLR-P01 | Start with both caches cold. Fail the first storage allocation for leftover-map initialization. Require the exact initialization error, no stream-map initialization and no lookup or descriptor action. Clear the fault and retry. |
| GNL-CA-CLR-P02 | Warm only the leftover map with a controlled setup in which stream-map initialization was deferred. Deny the stream map's first storage allocation on clear. Require the exact error and unchanged leftover map. The next clear must initialize only the stream map and succeed. |
| GNL-CA-CLR-P07 | Clear an absent descriptor in an isolated cold cache. Observe initialization of each map once, then success without descriptor I/O. |
| GNL-CA-CLR-P08 | Clear an absent descriptor with both maps already initialized. Require success without cache initialization or descriptor I/O. Verify a separate populated descriptor still returns its own leftover. |
| GNL-CA-RST-P01 | Reset an isolated cold cache. Observe both initializations and no descriptor actions. Verify the next valid line read works through the initialized maps. |
| GNL-CA-RST-P02 | Reset with both maps initialized and empty. Verify the maps remain usable and there is no initialization, descriptor I/O or resource release. |

Use the CMA controller to deny storage at the targeted map initialization. Verify call order with a test-only observation of the initializer identity or an independently pinned allocation trace. Use separate fixture state for cold and warm cache cases. The seven cases comprise six cache lifecycle cases and one ordinary allocation case.

Strengthen `test_ft_strjoin_gnl_concatenates_inputs` with ownership evidence. Under the controller, verify exactly the first input leaves the live slots on success, the second input remains live, and the returned bytes occupy a distinct allocation.

## Test-support teardown

The suite cleanup entrypoint calls `destroy()` on maps of raw pointers. Unlike the public reset path, it does not explicitly free the pointed-to leftover strings or stream objects. Observe live ownership independently of CMA leak-report exclusions.

| ID | Independent test-support case |
|---|---|
| GNL-SUP-01 | Populate leftover and stream entries under an observing allocator, then invoke suite cleanup. Verify map storage and cached payload allocations are released. |
| GNL-SUP-02 | Invoke suite cleanup with both maps cold. Verify it returns without allocating or attempting descriptor operations. This constrains the cleanup fix to work without initializing missing maps. |

Four provisional paths remain, CLR-P03 through CLR-P06. They need a map-operation seam and a settled failure cleanup contract. The four unestimated sites are join-size arithmetic, the two distinct void-reset initialization failures, and embedded NUL semantics.
