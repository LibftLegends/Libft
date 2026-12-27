# JSON document state and mutex contracts

[JSON document lifecycle draft registrations](json_document_drafts.md) are awaiting compilation and execution. The original audit follows.

The [document implementation](../../Modules/JSon/json_document.cpp), [declarations](../../Modules/JSon/document.hpp), and [Libft lifecycle rules](../../AGENTS.md) support these cases. The scope tracker previously counted only the 37 lifecycle rows whose expected behavior was already present in the implementation.

## Required guards with source changes

Promote the 52 independently specified JDL guard cases below. Each ID selects exactly one public method or overload and one receiver state. These are required regressions that need guard implementation. Use real constructed receivers and a dedicated child invocation for each abort, following the [native lifecycle fixture](errno_diagnostic_cases.md). Prepare valid input, dependency objects, and owned backing storage first. Verify the actual receiver state and method context in the production-linked diagnostic. For `add_item` and `append_group`, use ordinary detached nodes and valid unrelated fixture ownership; a fault in argument setup must never satisfy the abort assertion.

| Uninitialized | Destroyed | Public call |
|---|---|---|
| JDL-36 | JDL-60 | create_group |
| JDL-37 | JDL-61 | create_item with string value |
| JDL-38 | JDL-62 | create_item with initialized big-number value |
| JDL-39 | JDL-63 | create_item with signed integer value |
| JDL-40 | JDL-64 | create_item with boolean value |
| JDL-41 | JDL-65 | add_item |
| JDL-42 | JDL-66 | append_group |
| JDL-43 | JDL-67 | write_to_file |
| JDL-44 | JDL-68 | write_to_backend |
| JDL-45 | JDL-69 | write_to_string |
| JDL-46 | JDL-70 | read_from_file |
| JDL-47 | JDL-71 | read_from_file_streaming |
| JDL-48 | JDL-72 | read_from_backend |
| JDL-49 | JDL-73 | read_from_string |
| JDL-50 | JDL-74 | find_group |
| JDL-51 | JDL-75 | find_item |
| JDL-52 | JDL-76 | find_item_by_pointer |
| JDL-53 | JDL-77 | get_value_by_pointer |
| JDL-54 | JDL-78 | remove_group |
| JDL-55 | JDL-79 | remove_item |
| JDL-56a | JDL-80a | update_item with string value |
| JDL-56b | JDL-80b | update_item with signed integer value |
| JDL-56c | JDL-80c | update_item with boolean value |
| JDL-56d | JDL-80d | update_item with initialized big-number value |
| JDL-57 | JDL-81 | clear |
| JDL-58 | JDL-82 | get_groups |

Use the ordinary function guard policy without requiring `set_manual_error` to share a new duplicate fixture. JDL-59/83 already count its state guards. JDL-85/86 retain the separately documented safe state-query outcomes for `is_thread_safe`.

## Lifecycle and failure checks

The diagnostic getters currently reject a destroyed receiver. The intended lifecycle contract permits its diagnostic queries. For mutex-stage cases observe the selected hook or exact CMA request, restore the hook before inspection, and confirm the old tree or temporary allocations have the intended owner. The [global allocation overloads](../../Modules/CMA/cma_global_overloads.cpp) route ordinary nothrow allocation through CMA. The existing native recursive-mutex allocation seam is separate from the outer object allocation.

| ID | Independent test |
|---|---|
| JDL-26 | Explicitly destroy an initialized document and require `get_error()` to return the post-destroy diagnostic successfully. |
| JDL-27 | Repeat the destroyed-state check for `get_error_str()` and compare against the string for that error code. |
| JLC-01 | Deny the outer recursive mutex allocation during `enable_thread_safety`. Verify exact request, no published mutex and intact tree; then retry. |
| JLC-02 | Permit the outer allocation, deny native recursive mutex allocation, and require temporary outer object cleanup before retry. |
| JLC-03 | Enable thread safety twice on an initialized document and verify the same mutex identity. |
| JLC-04 | Disable thread safety on an already-disabled initialized document. Require success and no allocation/resource change. |
| JLC-05 | Inject a source lock failure in copy initialization from an initialized, synchronized source into a fresh receiver. Require the exact status, untouched source and destroyed destination before a valid retry. This requires destination-state correction on the current early-return path. |
| JLC-06 | Inject the same source lock failure through rvalue initialization. Use a destination with no mutex so no earlier destination lock consumes the test distinction. Require destroyed destination and unchanged source. |
| JLC-07 | Exercise the source lock failure independently through the named `move` entry point, checking the same ownership roles. |
| JLC-08 | Copy a synchronized source and deny the destination's nested native mutex allocation after cloning succeeds. Require the cloned tree and temporary mutex to be released, source intact, and destination D. |
| JLC-09 | Deny the destination's nested native mutex allocation before rvalue ownership transfer. Require source ownership and mutex identity unchanged, destination D, and successful retry. |
| JLC-10 | Verify the corresponding exact nested failure through named `move`. |

JDL-12 remains an existing-body contract correction. The current copy test asserts retention of an initialized destination on clone failure. The repository rule requires D after a failed copy. Preserve the existing known allocation stage and replace the old postcondition when fixing the lifecycle. Review transactional callers for compatibility before changing behavior. On destroy, the current lock-error exit can abandon the remaining cleanup. Keep the cleanup observable and use a bounded, staged fault seam capable of checking the first cleanup error and overall resource release. A global lock override alone does not establish mutex teardown ordering.

**Count.** 64 additional lifecycle cases, including 52 operation guards and two diagnostic rules. JDL-12 adds no second registration.
