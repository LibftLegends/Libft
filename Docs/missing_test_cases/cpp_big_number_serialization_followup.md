# Big-number serialization follow-up inventory

[CPP_class number formatting and serialization draft registrations](cpp_class_number_formatting_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: `cpp_class_big_number_serialization.cpp` and direct `FT_TEST` bodies that call its helpers. This follow-up records distinct, source-backed outcomes not asserted by the existing checklist. No source or test code was changed, and no builds or tests were run.

## Verified uncovered cases

| ID | Input / operation | Exact expected outcome | Evidence and gap |
|---|---|---|---|
| BN-S01 | Call `big_number_from_hex_string("G")` using the overload without `error_out`. | Return a non-null initialized `ft_big_number` whose value is canonical zero and whose `get_error()` is `FT_ERR_INVALID_ARGUMENT`. Destroy and delete the returned object. | The overload delegates to the `error_out` overload and discards only the separate status variable. `test_big_number_hex_parser_reports_malformed_inputs_with_zero_result` checks `"G"` only via the overload with `error_out`; no direct malformed-input assertion calls the no-`error_out` overload. This is missing despite BN-O27's blanket coverage description. |
| BN-S02 | Call `big_number_from_hex_string(ft_nullptr)` using the overload without `error_out`. | Return a non-null initialized zero object with `get_error() == FT_ERR_INVALID_ARGUMENT`; destroy and delete it. | The helper's no-status overload is directly used for successful parses, but the null-input test calls only the `error_out` overload. This is a separate input outcome from BN-S01 and the explicitly tested status overload. |

## Unresolved items

- The direct `big_number_to_hex_string` calls in `test_big_number_hex.cpp` and `test_big_number_errno.cpp` all succeed. `test_big_number_base_conversion_retries_after_failed_workspace` injects failure into `number.to_string_base(16)`, then calls the wrapper only after injection is cleared. A wrapper-level formatting failure/retry may be uncovered, but this scoped review did not inspect `format_base`'s exact failure contract or allocation checkpoints, so no expected output or failure count is proposed.
- The current `cpp_big_number.md` BN-O27 row overstates direct coverage for malformed and null inputs on the no-`error_out` overload. The input/output cases above are new overload-specific proposals and were not assigned existing IDs.
