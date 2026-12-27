# Advanced join and range follow-up

[Updated Windows verification and case index](advanced_case_index.md) covers 82 Advanced and eight System_utils locale cases. The original review or batch notes follow.

Static audit of `adv_strjoin`, `adv_strjoin_multiple`, `adv_split`, `adv_strtrim`, and `adv_substr` source against registered `FT_TEST` bodies. This supplements [advanced_core.md](advanced_core.md); its accepted AC/FND IDs are not counted again. No implementation or tests were changed or run.

## Verified independent gaps

| ID | Independent behavior | Source and current body evidence | Proposed test |
|---|---|---|---|
| AJR-01 | `adv_strtrim` output allocation failure | [`advanced_strtrim.cpp`](../../Modules/Advanced/advanced_strtrim.cpp) always delegates the result to `ft_span_dup`; no `test_adv_strtrim_*` body injects allocation failure. | Deny the one `cma_malloc` for a nonempty trimmed result. Assert null and that exactly one allocation request of `trimmed_length + 1` failed. |
| AJR-02 | `adv_substr` in-range output allocation failure | [`advanced_substr.cpp`](../../Modules/Advanced/advanced_substr.cpp) delegates an in-range slice to `ft_span_dup`; current substring bodies exercise success, clamp, zero, null, and past-end, but no allocation failure. | Fail the one result allocation for a nonempty in-range slice; assert null and one failed request of slice length plus terminator. |
| AJR-03 | `adv_substr` start exactly at terminator | Current `test_adv_substr_handles_bounds` tests a start beyond end. The source distinguishes `start == strlen(source)` (valid empty slice) from `start > strlen(source)` (past-end branch); neither current body tests equality. | Call with `"abc"`, start `3`, positive length; assert a nonnull allocated empty string. |

## Existing-body evidence corrections

| Existing body | What it establishes | Correction / strengthening |
|---|---|---|
| `test_adv_strjoin_allocation_failure` in [`test_advanced_strings.cpp`](../../Test/Test/test_advanced_strings.cpp) | With `"foo"` + `"bar"`, source reaches its single result `cma_malloc(7)` and null is expected. | Current cap-based injection and null assertion do not verify the failed request or allocator call count. Capture the failure marker/counter while active and assert exactly one 7-byte result-buffer request failed. This is a strengthening, not a new independent behavior. |
| `test_adv_split_allocation_failure` in the same file | For `"a,b"`, the pointer table is the first allocation and a cap of 1 blocks it. | Assert one failed pointer-table request of `3 * sizeof(char *)` and no token-allocation attempt. Null alone would not pin which site failed. |
| `test_adv_split_late_allocation_failure_releases_all_memory` in the same file | The 32-byte cap admits the three-pointer table (24 bytes on the current 64-bit target), then blocks the first token allocation (long token plus NUL). No token has succeeded, so rollback of an earlier token is untested. | Keep this first-token failure case; add a separate `"a,<long token>"` case where table and first token succeed, later token allocation fails, and the allocation balance returns to baseline. This is the existing FND-05b correction already recorded in advanced_core, not a new ID or count. |
| `test_adv_strtrim_trims_from_both_sides` | Both-end trim and null input/set results. | Use `***he*llo***` as the input and expect `he*llo` to check that the same call trims only the edges. |

## Held behavior and exclusions

- `adv_strjoin` null-second behavior, `adv_split` empty input and post-success rollback, and `adv_strjoin_vector` null separator / uninitialized-vector behavior already have accepted AC/FND entries in `advanced_core.md`; this follow-up assigns no duplicate IDs.
- `adv_strjoin` and `adv_strjoin_multiple` overflow guards have no practical stable C-string fixture at `FT_SYSTEM_SIZE_MAX`; retain the existing provisional/held treatment rather than inventing a test.
- AC-14 in [the Advanced core ledger](advanced_core.md) specifies that a destroyed vector must abort before the join allocates output, alongside the uninitialized-vector case AC-04.
- The empty trim-set body and both-end trim body cover trim retention and ordinary trimming; no separate gap was verified for set ordering, duplicate set characters, or interior matching.

## Count

Three new independent gaps and three existing-body corrections are identified. The FND-05b rollback scenario is already counted in the core inventory.
