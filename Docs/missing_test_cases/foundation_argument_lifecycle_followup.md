# Foundational module lifecycle-class arguments

[SCMA direct proxies draft registrations](scma_direct_proxies_drafts.md) are awaiting compilation and execution. The original audit follows.

This pass checks typed public operands against the [lifecycle contract](lifecycle_contract_cross_reference.md). Existing native diagnostics and boundary cases remain in their original ledgers.

| Module | Declarations and related source | Argument-state coverage decision |
|---|---|---|
| Basic | [Public declarations](../../Modules/Basic/basic.hpp), [UTF-8](../../Modules/Basic/utf8.hpp), [null utility](../../Modules/Basic/class_nullptr.hpp) | Text/buffer inputs are scalars, C strings, raw byte ranges, or callbacks. The ft_string forward declaration is unused in the callable declarations. Platform cast helpers accept primitive or native values at their actual sites. The null utility is explicitly exempt. No incremental lifecycle-class argument cases. |
| Errno | [Public declarations](../../Modules/Errno/errno.hpp), [diagnostic helpers](../../Modules/Errno/errno_internal.hpp) | Diagnostic helpers receive scalar state and C strings. Their native abort and stderr checks remain part of the [Errno ledger](errno_diagnostic_cases.md). No incremental lifecycle-class argument cases. |
| CMA | [Allocator declarations](../../Modules/CMA/CMA.hpp) | Backend hooks and leak reports are plain configuration and result records. Blocks are addressed by raw pointers with allocator ownership rules. The existing allocation, callback, and partial-result cases remain applicable. No incremental lifecycle-class argument cases. |
| SCMA | [Allocator and typed accessor declarations](../../Modules/SCMA/SCMA.hpp), [accessor ledger](scma_accessor.md), [accessor and proxy follow-up](scma_accessor_proxy_followup.md) | Handle arguments carry index and generation values. Existing cases check stale handles and move source states. Direct proxy construction takes an accessor pointer and has four additional cases below. Byte-transfer arguments accept trivially copyable payloads; lifecycle-class instances are outside that supported representation contract. |

## Direct SCMA proxy construction

These calls construct a mutable or const proxy directly from a live non-null accessor pointer, separately from the accessor's existing dereference, arrow and subscript cases. U means default uninitialized. D means successfully initialized and then explicitly destroyed. Use the [native lifecycle child fixture](errno_diagnostic_cases.md) and index zero. The proxy constructors forward to `read_at()`, whose lifecycle check reaches `scma_handle_accessor::is_initialised()` before inspecting the handle or reading storage.

| ID | Constructor | Argument state | Independent outcome |
|---|---|---|---|
| SCMA-ARG-01U | Mutable element proxy | Accessor U | Abort through the accessor guard. |
| SCMA-ARG-01D | Mutable element proxy | Accessor D | Abort through the accessor guard. |
| SCMA-ARG-02U | Const element proxy | Accessor U | Abort through the accessor guard. |
| SCMA-ARG-02D | Const element proxy | Accessor D | Abort through the accessor guard. |

Both proxy types are themselves exempt from the class lifecycle requirements. The guarded object here is their supplied accessor. Null accessor pointers have their existing status-returning behavior. The registered uninitialized accessor move test already supplies a real default source, and SACC-L43 tracks the self-move guard-order correction.

**Count.** Four additional SCMA lifecycle cases. Native execution is pending.
