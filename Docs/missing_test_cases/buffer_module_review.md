# Buffer module review

[Verified Buffer results and case index](buffer_implementation_batch.md) cover the 219 planned cases and BUF-OP-22a/b. The review labels below record the original audit.

The [build manifest](../../mk/modules/Buffer.mk) lists the compiled source and two public headers. The two internal headers are included directly by the compiled source and production callers. This pass specifies eight ordinary cases, three lifecycle cases, three existing-body corrections, and two separate compile-time checks.

## Additional independent cases

| ID | Independent fixture | Required outcome |
|---|---|---|
| BMR-01 | Call `slice` at the exact end of a populated source with zero length. Start with a populated, initialized output buffer. | Replace the output with an initialized, empty, fixed-capacity buffer at cursor zero. Keep the source unchanged. The existing slice success bodies request nonempty output. |
| BMR-02 | Call `slice` with an offset beyond the source end and zero length. Start with a populated, initialized output buffer. | Return `FT_ERR_OUT_OF_RANGE` without attempting allocation or replacing output. The existing out-of-range body starts within the source and overruns the remaining length. |
| BMR-03 | Call `shrink_to_fit` when logical size equals capacity and cursor is nonzero. | Return success without reallocating or changing bytes, pointer, size or cursor. |
| BMR-04 | Shrink a fixed-capacity buffer whose nonzero size is below capacity. | Capacity becomes the size and the fixed flag stays set. Verify no loss of bytes or cursor movement, and a subsequent append requiring growth still returns `FT_ERR_FULL`. |
| BMR-05 | Deny growth during `append_buffer` with the same object as source and destination. Use a growable buffer filled to capacity and a nonzero cursor. | Fail one nonnull-pointer reallocation, preserve pointer, prefix, capacity and cursor, then retry after clearing the fault. The cross-buffer allocation-failure case FND-07d.1 does not reach this branch. |
| BMR-06 | Deny growth during `prepend_buffer` with the same object as source and destination. Use a growable buffer filled to capacity and a nonzero cursor. | Confirm one failed reallocation and unchanged source bytes, storage, size and cursor. The existing fixed-capacity self-prepend case returns before allocating. |
| BUF-OP-P1c | Use two distinct append operands with real initialized mutexes. Allow the first address-ordered lock, then inject failure specifically on the second. | Confirm first lock success and second lock failure in that order. Return the exact error, leave both buffers unchanged, and verify the first lock's recorded depth returns to zero. A test-only one-shot selector per mutex or lock attempt is needed. |
| BUF-OP-P2c | Use the same two-mutex pattern on `prepend_buffer`. | Confirm both lock attempts and release of the first real lock. Return the injected error without moving bytes or adjusting the destination cursor. |
| BUF-LC-09 | Initialize the receiver successfully before invoking the explicit `initialize(capacity, fixed)` overload again with different arguments inside an abort fixture. | Require the lifecycle diagnostic and expected termination. FND-06b calls the no-argument overload twice and needs its own fixture correction. |
| BMR-L01 | Start with an initialized destination holding bytes and a separate initialized source with an enabled mutex. Fail the source lock during copy initialization. | Verify old destination storage was released, destination is DESTROYED with no resources, and source pointer, cursor and bytes remain unchanged. BUF-LC-05 starts with a fresh destination and exercises a different state transition. |
| BMR-L02 | Start with an initialized destination and fail the separate source's lock during `move`. | Check that the already owned destination storage was released and nothing was transferred from the source. Require DESTROYED destination and unchanged source. |

For the two-lock cases, collect error and lock observations before any accessor resets `_last_error`. Check the first mutex's lock state or depth after the call completes and the fault is cleared, without blocking on a lock that could still be held. The sticky PThread override cannot skip the first real mutex.

## Exact allocation fixtures for previously counted cases

Create the buffers under the controller before arming the failure. Snapshot the operation counters and live allocation count after setup. For growth and shrink cases, require one additional reallocation attempt on the existing backing pointer and no additional allocation attempts. For slice, require one additional allocation attempt and no reallocation attempt. All six cases require `FT_ERR_NO_MEMORY` and no change to the original owner or live allocations after failure. Clear the fault and retry the same operation before cleanup.

| Existing ID | Setup and exact target |
|---|---|
| FND-07b.1 | Reserve 12 bytes on a growable buffer with capacity eight, existing data and a nonzero cursor. The growth request is a 16-byte reallocation. |
| FND-07c.1 | Fill a growable eight-byte buffer and append four external bytes. The buffer must request a 16-byte reallocation before copying. |
| FND-07d.1 | Append a distinct four-byte source to a full growable eight-byte destination. Deny the 16-byte reallocation of destination storage and verify both buffers remain unchanged. |
| FND-07e.1 | Store three bytes in a buffer of capacity 32 and set a nonzero cursor. Deny the shrink reallocation to three bytes. |
| BUF-OP-13 | Prepend a distinct four-byte source to a full growable eight-byte destination. Deny the 16-byte reallocation and verify destination cursor and both payloads remain unchanged. |
| BUF-OP-30 | Slice four valid bytes into an already initialized output with distinct data. Deny the four-byte allocation for the temporary fixed-capacity buffer. The output's original storage must survive. |

When safety is enabled, verify lock depth is restored after failure before the retry. For the other state assertions, capture values before resetting the controller. These fixtures refine existing IDs and contribute no additional registrations.

## Strengthen current bodies

| Existing body | Evidence to add |
|---|---|
| `test_buffer_byte_buffer_self_append_keeps_source_after_growth` | Split the raw internal-span append and self-buffer append into separate registrations. Ensure the backing allocation actually moves before asserting the copied bytes and retained cursor. Standard reallocation can grow in place, so use a moving test backend for these fixtures. |
| `test_buffer_byte_buffer_self_prepend_preserves_cursor_and_failure` | Split fixed-capacity rejection and growable success into independent registrations. In the success case, require deterministic relocation and retain the existing cursor and byte assertions. |
| `test_buffer_byte_buffer_shrink_to_fit_reduces_capacity` | Set a nonzero cursor first, then verify the exact bytes and cursor survive shrink. The current body checks only size and capacity. |

## Module review cross-reference

| Build source or header | Reviewed behavior |
|---|---|
| `buffer_byte_buffer.cpp` | [Lifecycle and thread safety](buffer_lifecycle_followup.md), [public methods and original cases](buffer.md), [state diagnostics](buffer_state_accessors.md), [typed serialization and sized append](buffer_serialization_followup.md), [transfer lock failures](buffer_transfer_followup.md), [additional fixtures](#additional-independent-cases) |
| `buffer.hpp`, `byte_buffer.hpp` | Wrapper include and [public declaration/guard mapping](buffer.md#lifecycle-guards-independent-methodstate-cases) |
| `byte_buffer_internal.hpp` | Borrowed writer-tail contract and [production sized-append fixtures](buffer_serialization_followup.md#sized-append) |
| `buffer_endian.hpp` | BSR-04/06/10/12 exercise the 32-bit and 64-bit templates through the Buffer wrappers. Game, Voxel, and CardGame also call the internal templates directly. BMR-C01/C02 check the 16-bit path used by voxel chunk records. |

BMR-C01 specifies a compile-time call to `buffer_store_le<uint16_t>` inside a constant expression that starts with guard bytes around the two-byte output span. Assert both little-endian bytes and the unchanged guards. BMR-C02 specifies a separate compile-time assertion for `buffer_load_le<uint16_t>` reading two literal little-endian bytes. These checks cover constant evaluation and add no runtime registrations.

The review leaves the inactive typed-reader validation precedence, empty unallocated varint status, and terminal encoding checks expressly unresolved. Mutex-destruction failure still needs a fixture that avoids destroying a live locked native mutex. The [lifecycle follow-up](buffer_lifecycle_followup.md) specifies the required source corrections for fresh-object destruction and copy/move failure state. No source fixes or tests were implemented or run in this pass.
