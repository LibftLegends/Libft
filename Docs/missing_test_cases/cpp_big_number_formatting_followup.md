# Big-number formatting and conversion follow-up inventory

[CPP_class number formatting and serialization draft registrations](cpp_class_number_formatting_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: `ft_big_number::format_base` and its conversion/serialization entry points. Reviewed the exact test bodies in `test_big_number_basics.cpp`, `test_big_number_hex.cpp`, and `test_big_number_errno.cpp`, plus the allocation helpers used by formatting. Arithmetic algorithm coverage and lifecycle/ownership state matrices are excluded. No source or test code was changed, and no builds or tests were run.

## Verified uncovered cases

| ID | Input / operation | Exact expected outcome | Evidence and gap |
|---|---|---|---|
| BN-F01 | Format decimal zero with `to_string_base(10)` and fail its first allocation, the output buffer. | Return an allocated error `ft_string` and report `FT_ERR_NO_MEMORY` on both classes. After clearing the fault, retry and get `0`. | Extend `test_big_number_decimal_format_preserves_sign_zero_and_allocation_errors`. Replace its size cap with a one-shot failure so construction of the error object can succeed. |
| BN-F02 | Format a short nondecimal value of at most 128 groups. Fail the output-buffer allocation on the inline-workspace path before conversion. | Return an error string with `FT_ERR_NO_MEMORY`, preserve the number value, then retry to the exact base representation. | The existing nondecimal allocation test uses the heap workspace. |
| BN-F03 | Format a nondecimal value requiring more than 128 groups and fail the heap group-workspace allocation. | Return an error string with `FT_ERR_NO_MEMORY`, preserve the number value, and retry successfully with exact formatted output. | Extend `test_big_number_base_conversion_retries_after_failed_workspace`. The 599-character hex fixture has 722 decimal digits and needs 181 groups, or 724 bytes. The 500-byte cap already rejects the workspace. Use a one-shot ordinary allocation fault, verify the 724-byte request at the hook entry, assert the returned string diagnostic, and retry the same entry point. |
| BN-F04 | Format a nondecimal value requiring more than 128 groups; allow the group-workspace allocation, then fail the output-buffer allocation. | Return an error string with `FT_ERR_NO_MEMORY`; verify the workspace allocation is released (tracked slots/bytes return to the pre-call baseline); preserve the number and allow retry. | This exercises the second nondecimal allocation checkpoint and cleanup of the already allocated groups. Existing conversion injection does not distinguish it. |
| BN-F05 | Allow the formatting output buffer allocation, then fail `new (std::nothrow) ft_string` in `format_base`. | Return `ft_nullptr`, set the number diagnostic to `FT_ERR_NO_MEMORY`, and return tracked CMA bytes/slots to baseline because the output buffer must be freed. A later retry returns the exact output. | `format_base` explicitly frees `output` when the result-object allocation fails. No formatting body asserts this exact checkpoint, null return, cleanup, and retry. Use the CMA failure controller to target this allocation after the output-buffer call. |
| BN-F06 | Call `big_number_to_hex_string(number)` while the shared formatter's hex output-buffer allocation fails, then retry through the same wrapper. | Failure returns an error `ft_string` carrying `FT_ERR_NO_MEMORY` and sets `number.get_error()` to that error; retry through `big_number_to_hex_string` returns the exact uppercase hex output. | The serialization follow-up explicitly left this wrapper-level formatting failure unresolved. `test_big_number_base_conversion_retries_after_failed_workspace` fails `number.to_string_base(16)` and calls the wrapper only after clearing injection, so the wrapper failure path is not observed. The wrapper directly delegates to `format_base`, whose buffer-failure path returns `ft_string::from_error(error_code)`. |

## Existing-body corrections

| ID | Existing body | Correction |
|---|---|---|
| BN-F01 | `test_big_number_decimal_format_preserves_sign_zero_and_allocation_errors` | Replace the previous BN-O23 strengthening entry with the correctly identified decimal output-buffer checkpoint. BN-F05 owns the separate result-object case. |
| BN-F03 | `test_big_number_base_conversion_retries_after_failed_workspace` | Check the heap workspace checkpoint and the returned error object directly. |

## Allocation checkpoint map

For short decimal formatting, the order is output-buffer `cma_malloc`, then nothrow result-object allocation, then non-allocating buffer transfer into the initialized `ft_string`. For nondecimal formatting with at most 128 groups, the order is output buffer, then result object. Above 128 groups it is heap group workspace, output buffer, then result object. The current successful conversion tests establish values across bases; the current allocation-error tests do not independently assert all of these checkpoints and cleanup effects. `ft_string_take_owned_buffer` has no allocation on the fresh result object in this call path, so no separate allocation-failure case is proposed for it.

The formatting follow-up adds **four missing cases and one existing-body correction**. BN-F01 reuses the already counted BN-O23 correction. BN-F03 adds the correction to the workspace test. For a case that returns an error string, use one-shot injection and allow the subsequent `ft_string::from_error` allocation. BN-F06 independently checks the public hex wrapper under failure.
