# Basic memory contracts and exact boundary assertions

This audit adds 19 individual runtime cases and four corrections to existing bodies. No historical MISSING parent is retired. The [byte and memory census](basic_byte_memory.md) retains the existing fixed-copy, checked-arithmetic and null-operand cases.

## New runtime cases

| ID | Independent test case |
|---|---|
| BMB-01 | Call `ft_memcpy_s` with destination below an overlapping source in the same live array. Verify OVERLAP, clearing confined to the declared destination, and unchanged bytes outside it. |
| BMB-02 | Call `ft_memcpy_s` on touching ranges in one array, with the destination immediately after the source. Verify success and exact bytes. |
| BMB-03 | Call `ft_memcpy_s` on touching ranges in one array, with the source immediately after the destination. Verify success and exact bytes. |
| BMB-04 | Call `ft_memcpy_s` with usable destination capacity greater than the positive copy length. Verify only the requested bytes are overwritten and the rest of the destination retains its sentinels. |
| BMB-05 | Call `ft_memcpy_s` with non-null pointers, a positive copy count and declared destination capacity zero. Verify INVALID_ARGUMENT and no writes. |
| BMB-06 | Call `ft_memmove_s` with destination below an overlapping source in one live array. The documented overlap-safe contract requires success and the result of moving the original source bytes. |
| BMB-07 | Call `ft_memmove_s` with identical source and destination and a positive count within capacity. The documented overlap-safe contract implies success and unchanged bytes. |
| BMB-08 | Call `ft_memmove_s` on disjoint storage where destination capacity exceeds positive copy length. Verify its declared tail retains sentinels. |
| BMB-09 | Call `ft_memmove_s` with non-null pointers, a positive copy count and declared destination capacity zero. Verify INVALID_ARGUMENT and no writes. |
| BMB-10 | Call `ft_memmove_s` with a zero byte count, a positive-capacity destination filled with sentinels and null source. Verify success and unchanged destination. |
| BMB-11 | Pass a null left pointer and a valid right pointer with positive length to `ft_constant_time_equal`. Verify false. The existing positive-length null case passes null on the right. |
| BMB-12 | Pass equal prefixes with different bytes just outside the requested span to `ft_constant_time_equal`. Verify true. |
| BMB-13 | Pass binary buffers that match through an embedded zero but differ in the last byte of the span to `ft_constant_time_equal`. Verify false. |
| BMB-14 | Supply two mismatches whose XOR differences are identical to `ft_constant_time_equal`. Verify false so an incorrect XOR accumulator cannot cancel two mismatches. |
| BMB-15 | Add two nonzero operands that sum to exactly `FT_SYSTEM_SIZE_MAX` with `ft_size_add_checked`. Verify success and the maximum result. |
| BMB-16 | Multiply `FT_SYSTEM_SIZE_MAX` by one with `ft_size_multiply_checked`. Verify success and the maximum result. |
| BMB-17 | Use `ft_size_multiply_checked` with the smallest multiplier that overflows for a fixed left operand greater than one. Verify OUT_OF_RANGE and a preserved output sentinel. |
| BMB-18 | Call `ft_align_up_checked` with zero alignment and a nonzero value. Verify INVALID_ARGUMENT and a preserved output sentinel. |
| BMB-19 | Call `ft_align_up_checked` with unit alignment and `FT_SYSTEM_SIZE_MAX`. Verify success and the maximum unchanged. |

## Contract and existing test corrections

- The Basic README describes `ft_memmove_s` as overlap-safe. `basic_memmove_s.cpp` currently returns OVERLAP and zeroes the declared destination instead. There is no in-tree production caller of that wrapper outside its declaration and definition. When resolving the source/documentation discrepancy, update `test_basic_memmove_s_basic` in place to assert the documented right-overlap result, with bytes outside the written span preserved. BMB-06 and BMB-07 cover different valid alias layouts.
- `test_basic_memmove_s_destination_too_small` supplies a source range one byte longer than the actual backing region. The capacity rejection occurs first, so that body currently tests rejection and sentinels, but cannot distinguish an unintended source check on that setup. Give it a real source span that overlaps a deliberately undersized declared destination, while preserving the original sentinel assertion. The separate `..._small_buffer_zeroes_entire_destination_size` body already checks clearing for disjoint buffers.
- Extend `test_basic_memcpy_s_overlap_detected` by asserting that the sentinel before the right-overlapping destination survives. Its existing checks already verify every byte in the declared destination is cleared.
- Use two distinct backing arrays in `test_basic_constant_time_equal_reports_equal_buffers`. The current two equal string literals can be pooled and share an address, which would let an incorrect pointer-identity check pass this fixture. These functional checks establish byte comparison semantics. They do not measure timing.
- Refine B-MEM-03b.1 to pass a valid left buffer with a null right pointer and zero size. Its old null/null input returned null in both the intended zero-size branch and the null-error branch. The revised case distinguishes the paths and reuses the same ID.

## Other memory bodies checked

Both fixed-copy threshold cases B-MEM-04a/b and the two positive-length `ft_memmem` null cases retain their existing IDs. The seeded `ft_memmem` registration compares the actual search with a separately implemented reference and includes zero, shorter and longer needle spans. The oversized needle check returns before touching the unneeded range. Existing null, tail, signed-byte and overlap coverage for the ordinary fill, byte search, copy and move functions remains recorded in the byte and memory census.

The add, multiply and alignment error bodies already own BR-18/20/22/23 for output-sentinel assertions. BMB-17 and BMB-18 exercise different input boundaries. No new errno contract is inferred for the byte-fill or copy routines from legacy test names.
