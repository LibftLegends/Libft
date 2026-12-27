# Buffer typed serialization and sized append

[Verified Buffer results and case index](buffer_implementation_batch.md) cover the 219 planned cases and BUF-OP-22a/b. The review labels below record the original audit.

This static review compares [the Buffer implementation](../../Modules/Buffer/buffer_byte_buffer.cpp) with [the direct test bodies](../../Test/Test/test_buffer_byte_buffer.cpp) and the [existing Buffer inventory](buffer.md). It adds 41 ordinary cases, two lifecycle cases, and two existing-body corrections. Each ID stands for one independently runnable case.

## Fixed-width bytes

The existing endian round trip checks paired encoders and decoders. Use literal bytes as the independent oracle. The production integration tests inspected use Buffer to create input fixtures or check bytes from their own serializers. These cases isolate the Buffer methods directly.

| ID | Call | Independent fixture and assertion |
|---|---|---|
| BSR-01 | `append_u16_be(0x1234)` | Assert exact new bytes `12 34`. |
| BSR-02 | `append_u16_le(0x1234)` | Assert exact new bytes `34 12`. |
| BSR-03 | `append_u32_be(0x12345678)` | Assert exact new bytes `12 34 56 78`. |
| BSR-04 | `append_u32_le(0x12345678)` | Assert exact new bytes `78 56 34 12`. |
| BSR-05 | `append_u64_be(0x0123456789ABCDEF)` | Assert exact new bytes `01 23 45 67 89 AB CD EF`. |
| BSR-06 | `append_u64_le(0x0123456789ABCDEF)` | Assert exact new bytes `EF CD AB 89 67 45 23 01`. |
| BSR-07 | `read_u16_be` | Seed `12 34` via raw append. Assert value `0x1234` and cursor advance by two. |
| BSR-08 | `read_u16_le` | Seed `34 12`. Assert value `0x1234` and cursor advance by two. |
| BSR-09 | `read_u32_be` | Seed `12 34 56 78`. Assert value `0x12345678` and cursor advance by four. |
| BSR-10 | `read_u32_le` | Seed `78 56 34 12`. Assert value `0x12345678` and cursor advance by four. |
| BSR-11 | `read_u64_be` | Seed `01 23 45 67 89 AB CD EF`. Assert value `0x0123456789ABCDEF` and cursor advance by eight. |
| BSR-12 | `read_u64_le` | Seed `EF CD AB 89 67 45 23 01`. Assert value `0x0123456789ABCDEF` and cursor advance by eight. |

## Variable-width bytes

Use the literal encoding as the oracle. Decode from raw append, with an independent trailing sentinel to check the final cursor. BSR-17 through BSR-20 replace the provisional grouped FND-08c extrema round trip with separate encoding and decoding cases. Existing round-trip values are 300 and -123456789.

| ID | Call | Independent fixture and assertion |
|---|---|---|
| BSR-13 | `append_varuint64(0)` | Assert one byte `00`. |
| BSR-14 | `read_varuint64` at zero | Seed `00`. Assert zero and advance by one byte. |
| BSR-15 | `append_varuint64(UINT64_MAX)` | Assert nine `FF` bytes followed by `01`. |
| BSR-16 | `read_varuint64` at maximum | Seed nine `FF` bytes followed by `01`. Assert `UINT64_MAX` and advance by ten. |
| BSR-17 | `append_varint64(INT64_MIN)` | Assert nine `80` bytes followed by `7F`. |
| BSR-18 | `read_varint64` at minimum | Seed nine `80` bytes followed by `7F`. Assert `INT64_MIN` and advance by ten. |
| BSR-19 | `append_varint64(INT64_MAX)` | Assert nine `FF` bytes followed by `00`. |
| BSR-20 | `read_varint64` at maximum | Seed nine `FF` bytes followed by `00`. Assert `INT64_MAX` and advance by ten. |
| BSR-21 | `append_varint64(64)` | Assert two bytes `C0 00` so the value remains positive. |
| BSR-22 | `read_varint64` at positive sign boundary | Seed `C0 00`. Assert 64 and advance by two. |
| BSR-23 | `append_varint64(-64)` | Assert one byte `40`. |
| BSR-24 | `read_varint64` sign extension | Seed `40`. Assert -64 and advance by one. |

## Argument, capacity and lock evidence

For each null-output case, use a separately initialized buffer containing enough bytes and place the cursor after a prefix. Assert invalid argument and unchanged cursor. These active-object cases resolve BUF-OP-P5a–g without deciding argument precedence on an inactive receiver. Keep the existing FND truncation and continuation cases in their current entries.

| ID | Target call | Expected result |
|---|---|---|
| BSR-25 | `read_u8(nullptr)` | `FT_ERR_INVALID_ARGUMENT`. |
| BSR-26 | `read_u16_be(nullptr)` | `FT_ERR_INVALID_ARGUMENT`. |
| BSR-27 | `read_u16_le(nullptr)` | `FT_ERR_INVALID_ARGUMENT`. |
| BSR-28 | `read_u32_be(nullptr)` | `FT_ERR_INVALID_ARGUMENT`. |
| BSR-29 | `read_u32_le(nullptr)` | `FT_ERR_INVALID_ARGUMENT`. |
| BSR-30 | `read_u64_be(nullptr)` | `FT_ERR_INVALID_ARGUMENT`. |
| BSR-31 | `read_u64_le(nullptr)` | `FT_ERR_INVALID_ARGUMENT`. |
| BSR-32 | `read_varuint64(nullptr)` | `FT_ERR_INVALID_ARGUMENT`. |
| BSR-33 | `read_varint64(nullptr)` | `FT_ERR_INVALID_ARGUMENT`. |
| BSR-34 | `read_varuint64` lock failure | Seed valid bytes and enable the recursive mutex before arming its lock override. Require the exact injected error and unchanged output sentinel and cursor. Clear the override before inspection and cleanup. |
| BSR-35 | `read_varint64` lock failure | Apply the same isolated fixture to the separate signed decoder. Require the exact injected error, unchanged signed sentinel and cursor. |
| BSR-36 | `read_varuint64` exhausted allocated input | Consume all logical bytes while retaining storage. Require `FT_ERR_OUT_OF_RANGE` and unchanged output and cursor. This starts the decoder with zero available bytes, distinct from a continuing value truncated partway. |
| BSR-37 | `read_varint64` exhausted allocated input | Apply the allocated zero-remaining setup to the signed decoder. Require `FT_ERR_OUT_OF_RANGE` and unchanged output and cursor. |

Both variable-width readers can report invalid argument when the buffer is empty and has no backing storage, while an allocated empty buffer reports out of range. Resolve the status contract before adding the unallocated case. The signed and unsigned decoders also need a decision on terminal-byte representability for ten-byte encodings. Keep BUF-OP-P3/P4 and the inactive fixed-width null-output cases held while the contracts are resolved.

## Sized append

The [internal declaration](../../Modules/Buffer/byte_buffer_internal.hpp) restricts the writer to its borrowed tail. Both voxel chunk serialization and world delta use this entrypoint. Existing direct tests cover complete writes and differing writer failures, and [world delta tests](../../Test/Test/test_game_world_delta.cpp) cover fixed-capacity failure and growable allocation failure. Add the previously excluded guard IDs to the production inventory because they cover a separately callable production entrypoint outside the class-method subtotal.

| ID | Independent fixture | Expected result |
|---|---|---|
| BSR-38 | Initialized owner, null writer and nonzero length | Return invalid argument, preserving prefix, cursor and capacity. |
| BSR-39 | Initialized owner, zero length and counting writer | Return success without invoking the writer or changing buffer state. |
| BSR-40 | Enabled owner mutex, valid writer, and injected lock failure | Return the exact injected lock error. No allocation or writer call occurs. Clear the override before checking unchanged state. |
| BSR-41 | Initialized owner, request greater than remaining representable size | Use a validated nonzero prefix and arm the allocator to deny any attempted growth. Verify out of range, no allocation attempt, no callback and unchanged owner state. |
| BUF-G25-U | Fresh owner with a valid writer | Require the uninitialized lifecycle abort diagnostic naming `ft_byte_buffer_append_sized` and platform-specific termination evidence. |
| BUF-G25-D | Destroyed owner with a valid writer | Require the destroyed lifecycle abort diagnostic naming the helper and platform-specific termination evidence. |

Strengthen `test_buffer_byte_buffer_sized_append_commits_only_complete_writes` by checking owner state immediately after each writer failure and short success, including prefix bytes and live allocation balance after the growth path. Split these already exercised setups into separate registrations during implementation. Strengthen `test_game_world_delta_snapshot_append_preserves_prefix_and_cursor` by proving its cap denies the sized helper's growth allocation. Pin the exact expected capacity request and verify it occurs before the writer starts. The combined integration body already verifies error, retained pointer, size and cursor, and retry.
