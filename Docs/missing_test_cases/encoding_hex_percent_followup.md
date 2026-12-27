# Encoding hex and percent outcomes

[Windows verification and case index](encoding_implementation_batch.md) covers all 105 planned cases and five earlier test corrections. The inventory below records the original review.

The [third implementation batch](lifecycle_implementation_batch_2000.md#encoding_hex_percent_followup-5) lists 5 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

The [implementation](../../Modules/Encoding/encoding.cpp) has separate allocating hex/percent routines and a fixed-buffer hex encoder. The [existing bodies](../../Test/Test/test_encoding.cpp) cover uppercase hex, a low invalid nibble, caller-buffer capacities, percent round trips with mixed escaped data and one truncated escape. The case IDs in [the initial ledger](encoding.md) continue to own invalid pointers, ordinary allocation failures and the first complete malformed escape.

| ID | Single call or condition | Required observation |
|---|---|---|
| EHP-01 | `encoding_hex_encode` with lower-case output and bytes `{0xAB, 0x05}` | Return an owned `"ab05"` C string and success TLS status. |
| EHP-02 | `encoding_hex_encode_into` with lower-case output for those same bytes and exactly five writable bytes | Emit `"ab05"` and its terminator, preserve the following guard, and record no CMA allocation attempts. Existing into success uses upper-case. |
| EHP-03 | `encoding_hex_decode("aB0f", 4, &size)` | Return the bytes `{0xAB, 0x0F}`, size two, and success TLS. This checks mixed-case alphabet acceptance through the allocating decoder. |
| EHP-04 | `encoding_hex_decode("4142G5", 6, &size)` with a successful tracked allocation | Return null, set invalid argument and reset the size sentinel to zero. Verify the one result buffer is freed after decoding earlier valid pairs. Source rejects the high nibble, whereas the existing test supplies a failing low nibble. |
| EHP-05 | `encoding_percent_encode` with unreserved bytes `"AZaz09-._~"` | Return those bytes unchanged plus a terminator. This isolates the all-unreserved copy route and verifies the whole punctuation set. |
| EHP-06 | `encoding_percent_encode` on four explicit bytes `{0x00, 0xFF, '%', '+'}` | Return `"%00%FF%25%2B"` with a terminator. The byte span continues after the first NUL. |
| EHP-07 | `encoding_percent_decode` with four explicit bytes `{'a', '+', '\0', 'b'}` | Return the four bytes unchanged and length four. Use a valid size pointer and check success TLS. This takes the no-escape route, unlike the existing mixed-span test. |
| EHP-08 | `encoding_percent_decode("x%41%2G", 7, &size)` | Return null and invalid argument, reset size to zero, and free the allocated buffer after decoding the prefix and earlier escape. EN-M41 covers a complete escape with an invalid high nibble. |
| EHP-09 | `encoding_percent_decode("x%4", 3, &size)` | Return null and invalid argument, reset size to zero, and free the result buffer. The existing short-escape body covers zero digits after the percent, instead of one digit. |
| EHP-10 | Pointer-free percent-size calculation with input count `FT_SYSTEM_SIZE_MAX - 3` and escaped count one | The allocation size exactly equals `FT_SYSTEM_SIZE_MAX` and the calculation succeeds. Assert only the arithmetic result. |
| EHP-11 | Pointer-free percent-size calculation with input count `FT_SYSTEM_SIZE_MAX - 2` and escaped count one | The requested allocation size is out of range once the terminator is included. Report out of range and leave the size output sentinel unchanged. |

EHP-10 and EHP-11 specify a pure checked-size helper shared by the production preallocation path after the real scan. The helper accepts scalar counts and produces the checked allocation size including the terminator. These specifications resolve EN-P01 without passing an oversized span to an encoder or attempting a large allocation.

For EHP-04, EHP-08 and EHP-09, start an allocation observer before the call and leave allocation enabled. Verify one result-buffer allocation and zero live slots before ending the observer. Use nonzero decoded-size sentinels. Narrow EN-M41 to a complete escape with an invalid high nibble after a valid prefix, so its branch and its previous fixture remain explicit.

## Existing-body corrections

| ID | Body | Improvement |
|---|---|---|
| EHP-S01 | `test_encoding_hex_decode_rejects_invalid_input` | Seed a nonzero decoded size and capture the expected single allocation and cleanup. The present zero-initialized variable does not prove publication of the reset. |
| EHP-S02 | `test_encoding_percent_decode_rejects_short_escape` | Seed a nonzero decoded size and verify rollback after the owned result allocation. The current zero-initialized size can pass without an explicit reset. |
| EHP-S03 | `test_encoding_hex_caller_buffer_checks_capacity` | Replace the global size cap with an observer that asserts zero allocation attempts during each call. A cap of one would still allow a one-byte allocation or a swallowed failure. |

**11 ordinary registrations and three existing-body corrections.**
