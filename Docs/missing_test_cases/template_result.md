# Result and status test inventory

[Template result draft registrations](template_result_drafts.md) are awaiting compilation and execution. The original audit follows.

Reviewed `Modules/Template/result.hpp`, its compile fixture, Libft's lifecycle rules, and the direct registered tests. The wrapper currently distinguishes empty success, a stored value, and an error. It uses inline value storage and allocates only when a caller invokes a heap factory. The operations below use the observed value/ownership contract. The source decisions record where that contract needs reconciliation with the repository's general lifecycle rules.

## Value lifetime and state transitions

| ID | Isolated operation and expected result |
|---|---|
| RES-L01 | Empty initialize on a fresh result yields success with no stored value or allocation. |
| RES-L02 | Empty initialize on an engaged result destroys its stored value exactly once and yields empty success. |
| RES-L03 | Empty initialize on an error result clears the error and yields empty success. |
| RES-L04 | Lvalue initialize on a fresh result constructs an independent value in inline storage. |
| RES-L05 | Lvalue initialize from an external value replaces the old stored value and destroys it exactly once. |
| RES-L06 | Rvalue initialize from an external value replaces the old stored value and destroys it exactly once. |
| RES-L07 | Lvalue initialize after an error clears the old error and publishes the copied value. |
| RES-L08 | Rvalue initialize after an error clears the old error and publishes the moved value. |
| RES-L09 | Error initialization with the success code replaces a stored value with `FT_ERR_INVALID_ARGUMENT` and destroys the old value once. |
| RES-L10 | Error initialization replaces an existing error with the newly supplied code. |
| RES-L11 | Explicit destroy of an engaged result destroys the stored value exactly once and leaves empty success. |
| RES-L12 | Explicit destroy of an error result clears the error without invoking any value destructor. |
| RES-L13 | Repeated explicit destroy makes no extra destructor call after releasing the prior stored value. |
| RES-L14 | Result destructor with a live value destroys that value exactly once. |
| RES-L15 | Same-owner lvalue initialize after explicit destroy stores a new independent value. |
| RES-L16 | Same-owner rvalue initialize after explicit destroy stores the new moved value. |

Use separate lifetime counters for the old stored value and the external arguments. Keep aliasing cases distinct from normal replacement. Check error and engagement immediately after the operation under test.

## Access and factory cases

| ID | Isolated operation and expected result |
|---|---|
| RES-O01 | A default result reports success and exposes no value through mutable get. |
| RES-O02 | Const get on an engaged result aliases the same stored object as mutable get. |
| RES-O03 | Const get on an empty success returns null. |
| RES-O04 | Const get on an error result returns null and preserves the exact error code. |
| RES-O05 | Error-string query on an error result returns the text for its own stored code. |
| RES-O06 | Two same-type results can hold different error codes independently. |
| RES-O07 | Lvalue success factory owns a copied value independent of the original. |
| RES-O08 | Rvalue success factory can own a noncopyable movable value and transfers the original payload. |
| RES-O09 | Failure factory with a valid error returns a record containing that error and no value. |
| RES-O10 | Exact wrapper allocation failure in the lvalue success factory returns null without copying the input. |
| RES-O11 | Exact wrapper allocation failure in the rvalue success factory returns null without moving the input. |
| RES-O12 | Exact wrapper allocation failure in the failure factory returns null without a surviving allocation. |

For RES-O10–12 use a CMA fixture that verifies the global `nothrow` allocation route for this test build. Prepare all input and observer state before arming the failure. Verify one wrapper allocation attempt and zero surviving storage. For the success factories, compare the input's copy/move counters before and after the target call. There is no separate allocator call for the in-place value.

## Existing evidence

- The `ft_status` assertions cover success and ordinary failure, and a compile-time assertion verifies that using the success code with the failure factory normalizes to invalid argument. There is no new runtime count for those assertions.
- The result bodies already verify ordinary rvalue value initialization, error state with exact code and no mutable value, scalar rvalue factory creation, and invalid error normalization in the failure factory. The test named `test_ft_result_destroy_releases_previous_value` invokes `initialize_error` to release its tracked value. Its destructor count establishes the value-to-error transition; RES-L11 checks the separate explicit destroy call.
- The compile fixture instantiates `ft_result<int32_t>`. The public owner copy and move constructors and assignments are deleted, and the source has no explicit owner `move` helper. A moved contained value is observable in the rvalue paths. A moved-from wrapper test must wait for an explicit owner transfer contract.

## Source decisions

- RES-H01 tracks whether `ft_result` needs the general lifecycle state and move helper or a documented value-semantics exemption. The current methods allow repeated initialization and return empty success after destroy, while `AGENTS.md` classifies owners with explicit initialize/destroy as lifecycle classes. Resolve guards and moved-from guarantees before writing those cases.
- RES-H02 and RES-H03 track contained copy and move construction exceptions during explicit value initialization. The `noexcept` wrapper destroys any old value first, and a throwing constructor terminates. Establish the supported element contract before testing either exception.
- RES-H04 and RES-H05 track the same throwing element paths reached from the lvalue and rvalue heap factories. Factory cleanup for a returned failure is present, but the current value initializers return only success after construction. Define whether failures return status or require nonthrowing constructors before asserting factory cleanup behavior.
- RES-H06 and RES-H07 track lvalue and rvalue initialization when the argument aliases the current stored value. The implementation destroys that storage before constructing the replacement. Establish safe alias handling before adding regressions.

The 28 accepted cases comprise 16 lifetime/state transitions and 12 ordinary cases. Seven source decisions are tracked separately. TPL-L33 and TPL-O20 map to the state and access cases, distinct exact allocation failures, and the pending owner move and construction contracts.
