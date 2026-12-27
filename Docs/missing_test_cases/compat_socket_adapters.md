# Compatebility socket adapters

See the [socket adapter results](compat_socket_batch.md) for current Compatebility test coverage.

This review adds **20 ordinary MISSING cases** and **one existing-body correction**, with no historical MISSING retirements. The [socket adapters](../../Modules/Compatebility/Compatebility_networking.cpp) were matched to the [direct send tests](../../Test/Test/test_compatebility_socket_send.cpp), [connection-pool timeout test](../../Test/Test/test_api_connection_pool.cpp), and [poll adapter](../../Modules/Networking/networking_select.cpp). Use ordinary fixture-owned sockets or isolated native-call shims. POSIX cases have source and test-body evidence only under the current Windows-only execution requirement.

## Send progress

The existing Windows loopback datagram verifies binary payload and count for one successful send. It supplies no evidence about repeated stream writes. Use a send shim to capture each socket, flags, buffer offset, and requested size. Script failures on fixture-owned data and assert that the designated call consumes the planned result. The separate [CrossProcess transfer inventory](cross_process.md) covers a different sender and receiver.

| ID | Test and assertion |
|---|---|
| CSK-01 | On a POSIX build where the parameter type is wider than a descriptor, pass a handle greater than the descriptor maximum and a valid one-byte buffer. Assert invalid handle, zero progress, and no native call. |
| CSK-02 | Omit the optional progress output on success. Assert success and a complete capture of the requested data. |
| CSK-03 | Script positive short progress followed by completion. Assert that the second native send is for exactly the remaining bytes and the original flags. Assert the exact total. |
| CSK-04 | On POSIX, script interruption after positive short progress. Assert the next attempt is for the same unsent suffix and the transfer completes. |
| CSK-05 | Return a known terminal native error before any progress. Assert the mapped error and a zero count. |
| CSK-06 | Return a known terminal native error after positive progress. Assert the mapped error and the prior count. |
| CSK-07 | Report native failure with zero native error. Assert generic I/O error and the transferred prefix count. |
| CSK-08 | Report zero from the first send while data remains. Assert generic I/O error, a zero count, and no retry. |
| CSK-09 | Report zero from send after positive progress. Assert generic I/O error and the prior count. |
| CSK-10 | Pass a length one byte above the per-call native count limit. Let the first shim invocation record the count without touching the placeholder and terminate the transfer with an error. Assert the wrapper sent exactly the per-call maximum as its requested size. |
| CSK-11 | Omit the optional progress output on a forced terminal error. Assert the native failure is still mapped and the call returns normally. |

**CSK-S01** verifies that the output is actively reset in every assertion in the existing validation body. Reset its sentinel before each call. The initial assertion already leaves the count at zero, making the later zero assertions insensitive to failures to write the output.

## I/O timeout setup

The API pool integration reads back receive and send options after applying whole-second timeouts. Its passive reuse step passes zero to the API wrapper, which checks that the original values are preserved. That step does not verify setting native options to zero through the compatibility adapter.

| ID | Test and assertion |
|---|---|
| CSK-12 | Pass a negative timeout. Assert invalid argument and no native option calls. |
| CSK-13 | Pass 1,234 ms. Verify both native calls receive the same correctly sized value, 1,234 milliseconds on Windows or one second plus 234,000 microseconds on POSIX. |
| CSK-14 | Pass zero directly to the adapter. Assert both native options are set to zero with success. |
| CSK-15 | Fail setting the receive option. Assert configuration error and no send option attempt. |
| CSK-16 | Let receive setup succeed and fail the send option. Assert configuration error and verify the call reached the second option with the intended input. |

The adapter changes receive first. If send setup fails, callers can receive an error after the socket has already changed. API callers need an explicit policy for discarding, reusing, or restoring the socket after partial configuration before adding an ownership or rollback assertion.

## Windows descriptor-set construction

The internal fast path selects the helper for event-loop snapshots intended to contain unique descriptors. The helper does not deduplicate its input. Wide public poll tests take the separate polling path. Keep duplicate-descriptor behavior under review at the snapshot producer before assigning the helper a deduplication contract.

| ID | Test and assertion |
|---|---|
| CSK-17 | Pass a null descriptor list with a positive count into a populated set. Assert that the resulting set is empty. |
| CSK-18 | Pass a non-null descriptor list with zero count into a populated set. Assert that the resulting set is empty. |
| CSK-19 | Feed negative placeholders interleaved with distinct nonnegative descriptors. Assert only the nonnegative values are copied and their order is preserved. |
| CSK-20 | Feed more than the maximum number of distinct valid values into the helper. Assert the count stops at capacity and adjacent canaries remain intact. |
