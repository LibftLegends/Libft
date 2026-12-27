# Advanced allocation helper review

[Updated Windows verification and case index](advanced_case_index.md) covers 82 Advanced and eight System_utils locale cases. The original review or batch notes follow.

Source reviewed against [Advanced memory tests](../../Test/Test/test_advanced_memory.cpp), [span tests](../../Test/Test/test_basic_additional_coverage.cpp), [length tests](../../Test/Test/test_basic_strlen.cpp), [mapping tests](../../Test/Test/test_basic_strmapi.cpp), and [hash tests](../../Test/Test/test_basic_hash_string31.cpp). This adds eight ordinary cases, two lifecycle cases, and seven existing-body corrections to the [Advanced core inventory](advanced_core.md).

## Missing cases

| ID | Independent behavior | Fixture and assertions |
|---|---|---|
| ADV-AL-01 | `ft_span_dup` preserves data after an embedded NUL | Duplicate a three-byte span containing a NUL in the middle, assert each copied byte and the new final terminator, then free the result. The existing byte-span success body uses four nonzero bytes. |
| ADV-AL-02 | `ft_span_dup` rejects unrepresentable terminator space | Arm the CMA controller to deny any allocation, then pass a nonnull pointer with length `FT_SYSTEM_SIZE_MAX`. Assert null, zero allocation attempts, and zero new allocation slots. The controller prevents a copy if a regression reaches allocation. |
| ADV-AL-03 | `adv_strndup` at the source length | Use a terminated source whose text length equals the bound. Verify the full text and its final terminator. |
| ADV-AL-04 | `adv_strndup` with a bound beyond the source terminator | Use initialized nonzero sentinel bytes after the source terminator and a bound that includes those bytes. Verify allocation size matches only the prefix plus NUL and that the returned string contains exactly the prefix. This exercises the underlying length scan's terminator stop before the bound. |
| ADV-AL-05 | `adv_memdup` with a nonnull source and zero length | Verify an owned allocation is returned and the allocator sees the normalized one-byte request. Free the result. The existing zero-length case uses a null source. |
| ADV-AL-06 | `adv_memdup` allocation failure with zero length | Inject failure into the normalized one-byte allocation, verify one attempt, exact failed request size and null result, and ensure the fixture records no live allocation. The existing failure body requests four bytes. |
| ADV-AL-07 | `ft_strmapi` destination allocation failure | With a nonempty string and a counting callback, inject the sole destination allocation failure. Assert the exact prefix-length-plus-one request failed, the result is null, and callback count is zero. Existing rejection tests pass invalid arguments and never reach allocation. |
| ADV-AL-08 | `ft_hash_string31(const ft_string &)` C-string termination | Initialize a string from three counted bytes with a NUL in the middle. Confirm the stored size is three, then verify the hash equals the C-string prefix hash. The existing parity bodies use ordinary text or an empty string. |
| ADV-AL-L01 | `ft_hash_string31(const ft_string &)` on a fresh object | In an isolated abort fixture, call the overload on a constructed object before initialization. Require the lifecycle diagnostic for `ft_string::c_str` and expected abort evidence. The test target is the public hash wrapper through the accessor, whose own guard can be tested independently. |
| ADV-AL-L02 | `ft_hash_string31(const ft_string &)` on a destroyed object | Initialize and destroy the string before invoking the overload. Verify successful setup, then require the destroyed-state lifecycle diagnostic for `ft_string::c_str` and expected abort evidence. |

## Existing bodies to strengthen

Capture controller counters and diagnostic markers while the fixture is active, then end it before assertions that could exit the test. Verify allocation sizes either from the controller record on success or the CMA failure record on injected direct allocation failure.

| ID | Existing body | Evidence to add |
|---|---|---|
| ADV-AL-S01 | `test_adv_calloc_zeroes_memory` | Use a backend that pre-fills the returned bytes with a nonzero pattern. Use both count and element size greater than one, and verify every byte in the exact requested product becomes zero. A freshly zeroed page can let the current body pass even if the clearing loop is removed. |
| ADV-AL-S02 | `test_adv_calloc_rejects_invalid_sizes` | Split the covered zero-count, zero-size, and rejected-product inputs into independent registrations. Assert zero allocation attempts for each, so an allocator refusal cannot stand in for the helper's argument check. |
| ADV-AL-S03 | `test_adv_calloc_allocation_failure` | Record one attempt and the requested product before ending the controller. Check no allocation remains. The body currently only asserts null after ending the fixture. |
| ADV-AL-S04 | `test_adv_strdup_allocation_failure` | Verify the six-byte request for `hello` failed at the intended allocator call. The cap and null result alone omit that evidence. |
| ADV-AL-S05 | `test_adv_strndup_allocation_failure` | Verify the four-byte bounded result request failed. That distinguishes the expected length from an incorrect full-string allocation, which also exceeds the current cap. |
| ADV-AL-S06 | `test_adv_memdup_allocation_failure` | Verify the recorded request equals the four-byte source length and that the injected failure is the reason for the null result. |
| ADV-AL-S07 | `test_basic_span_dup_allocation_failure` | Verify the four-byte request includes space for the terminator and fails at the planned allocation call. Keep this coverage assigned to the Advanced owner. |

`ft_span_dup` is the exported name. The Config suite calls `adv_strdup("")` to initialize sections that it later uses, so this pass does not add an empty-source allocation case for that wrapper. The span-to-string fixture that fails its owner instead of the append remains AC-08 in the core inventory.

In [the mapping implementation](../../Modules/Advanced/advanced_string.cpp), the input length is `ft_size_t` and the loop counter is `uint32_t`. A length beyond the 32-bit index range has no defined callback index policy and the loop counter cannot reach that length. Settle the API behavior before specifying a regression. The test names claiming errno changes do not assert errno, and the source has no such explicit error contract. Those names are not evidence of errno coverage.
