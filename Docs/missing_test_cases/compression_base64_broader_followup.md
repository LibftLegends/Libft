# Compression Base64 valid-input and argument follow-up

[Windows verification and case index](compression_implementation_batch.md) covers all 124 accepted cases and 17 existing tests strengthened. The original review follows.

Native-Windows, static inventory of `Compression_base64.cpp` against the exact registered FT_TEST bodies in `test_compression.cpp`, `test_compression_base64.cpp`, and `test_encoding.cpp`, plus `compression.md` and the Encoding Base64 ledgers. No source or test files were changed; no builds or tests were run. Scope is ordinary valid-input behavior, bounded successful allocations/ownership, canonical output, and argument/result-size wrapper behavior. No vulnerability reproduction or exploit inputs were prepared.

## Additional cases

Each row describes one independently runnable outcome. For allocating APIs, assert the returned buffer, exact size and bytes, then `cma_free` it. Use small fixed fixtures.

| ID | One-test behavior / exact fixture | Why uncovered |
|---|---|---|
| CBB-M01 | Encode one byte `{'f'}` with `ft_base64_encode`; require `"Zg=="`, encoded size 4, and NUL at index 4. | Compression's exact-output encoder test uses the two-byte `"hi"` tail (`aGk=`). The seeded round trips and Compression/Encoding agreement do not assert an independent expected spelling for this one-byte remainder. |
| CBB-M02 | Encode `"foo"` (three bytes); require `"Zm9v"`, size 4, and NUL at index 4. | No Compression body asserts a known full three-byte quartet; the exact encoder body covers a padded tail. The cross-module parity body compares two encoders without an independent expected string. |
| CBB-M03 | Decode unpadded three-symbol tail `"Zm8"`; require `{'f','o'}` and size 2. | README promises an unpadded final group. The wrapped-groups test exercises an unpadded two-symbol tail (`Bg`); the current tests do not exercise the valid three-symbol final tail. |
| CBB-M04 | Decode a whitespace-only nonempty input such as `" \r\n\t\f\v"`; require a nonnull allocated result and size zero. | Empty input and whitespace mixed with data are covered. This case scans a nonempty input and must still reach `remaining_symbols == 0`. Require the single returned byte to be zero. |
| CBB-M05 | Call `compression_base64_encode_into` with `"foo"`, capacity 5 and a sentinel after the supplied span. Require `"Zm9v\0"` and the untouched sentinel. | Exact-fit caller buffer, used by internal clients. The allocating wrapper selects its own capacity. |
| CBB-M06 | Call that helper with `"foo"` and capacity 4 into a four-byte sentinel buffer. Require false and all four bytes unchanged. | Exact boundary where there is room for encoded symbols but no terminator. The allocating wrapper always supplies the terminator space. |
| CBB-M07 | Call the helper with null input, a normal count and a valid sentinel output. Require false and unchanged output. | The wrapper checks null input before calling the helper. |
| CBB-M08 | Call the helper with valid input and a null output pointer. Require false. | The wrapper checks allocation before calling the helper. |
| CBB-M09 | Call the helper with a nonnull input, zero input bytes and a one-byte caller buffer. Require true and a NUL in that byte. | The allocating wrapper's empty output test asserts its public ownership and result size; the helper's exact-fit empty caller buffer is independently observable. |

## Argument and result-size behavior already covered

The exact bodies in `test_compression_base64.cpp` cover encode null input with size reset, encode null size pointer, encode allocation failure with size reset, successful empty encode with size zero, decode null input while preserving the preseeded size, decode null size pointer, empty decode, one-symbol invalid short block with size reset, decode allocation failure with size reset, invalid characters in each quartet position, padding mismatch, trailing data after padding, and successful padded decode of `"TQ=="` to `M`. The tests named `*_sets_errno` assert pointer and size outcomes; they do not assert an errno value. `Compression_base64.cpp` itself does not call an errno setter.

`test_compression.cpp` adds a nonempty round trip, exact two-byte encoding plus terminator, ignored whitespace, unpadded two-symbol tail, and invalid-character rejection. `test_compression_base64.cpp` also contains the seeded binary round trip (input lengths 0 through 97) and overflow rejection. These are existing coverage, not new rows.

`test_encoding.cpp::test_encoding_and_compression_base64_agree_on_binary_payloads` compares Compression and Encoding outputs and each module's decode for deterministic nonempty payload lengths 1 through 260. It supplies broad parity and ownership coverage, but not independent canonical output vectors. Encoding's `test_encoding_base64_roundtrip` asserts the canonical five-byte `hello` vector; it calls the Encoding APIs and does not stand in for Compression-specific exact tail cases. The Base64url caller-buffer cases are separate APIs and do not cover `ft_base64_*`.

The public Base64 API comprises `ft_base64_encode` and `ft_base64_decode`. The internal caller-buffer function is declared in [compression_base64_internal.hpp](../../Modules/Compression/compression_base64_internal.hpp) and called directly from API signing and WebSocket code. No registered test calls it directly. CBB-M05–09 specify its local buffer contract using ordinary short fixtures.

## Existing ledger reconciliation

`compression.md` already says that Base64 encode/decode null arguments, allocation failure, empty input, overflow, invalid symbols, malformed padding, trailing bytes, whitespace, unpadded final groups, round trips, and successful encode size are covered. This follow-up retains those as covered and adds the unpadded width branch, independent canonical vectors, whitespace-only ownership, and direct caller-buffer cases.

## Count

- **MISSING follow-up: nine independently counted cases** (CBB-M01–CBB-M09).
