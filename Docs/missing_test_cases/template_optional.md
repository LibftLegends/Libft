# Optional test inventory

[Template optional draft registrations](template_optional_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#template_optional-14) lists 14 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Windows verification on 2026-12-19 covered 17 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_optional-17) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/optional.hpp`, its placement construction helper, and both files with registered direct tests. U means default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration.

## Receiver guards

Use explicit initialize and destroy to obtain D. For abort cases use a scalar element and check the lifecycle termination path. For recoverable guards, inspect the proxy or return value directly. The diagnostic accessors currently abort in U and D, so the scalar recoverable guards can use an I peer of the same specialization on the same thread to observe the diagnostic immediately.

| U ID | D ID | Operation and expected result |
|---|---|---|
| OPT-G01U | OPT-G01D | `has_value()` aborts. |
| OPT-G02U | OPT-G02D | Mutable `value()` aborts. |
| OPT-G03U | OPT-G03D | Const `value()` aborts. |
| OPT-G04U | OPT-G04D | `reset()` aborts. |
| OPT-G05U | OPT-G05D | Mutable dereference returns a proxy with `FT_ERR_INVALID_STATE`. |
| OPT-G06U | OPT-G06D | Const dereference returns a proxy with `FT_ERR_INVALID_STATE`. |
| OPT-G07U | OPT-G07D | Direct mutable arrow returns null and records `FT_ERR_INVALID_STATE`. |
| OPT-G08U | OPT-G08D | Direct const arrow returns null and records `FT_ERR_INVALID_STATE`. |
| OPT-G09U | OPT-G09D | Boolean conversion returns false and records `FT_ERR_INVALID_STATE`. |
| OPT-G10U | OPT-G10D | Enable thread safety returns `FT_ERR_INVALID_STATE`. |
| OPT-G11U | OPT-G11D | Disable thread safety returns `FT_ERR_INVALID_STATE` on U and succeeds with no mutex on D. |
| OPT-G12U | OPT-H01 | `get_error()` aborts on U. D needs the source fix below. |
| OPT-G13U | OPT-H02 | `get_error_str()` aborts on U. D needs the source fix below. |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| OPT-L01 | A second empty initializer on I aborts. |
| OPT-L02 | Lvalue initializer on I aborts before construction of the new element. |
| OPT-L03 | Rvalue initializer on I aborts before construction of the new element. |
| OPT-L04 | Destroy on U succeeds and leaves the owner eligible for first initialization. |
| OPT-L05 | Repeated destroy on D releases no additional storage and invokes no additional element destructor. |
| OPT-L06 | Reinitialize an explicitly destroyed, previously engaged owner with the empty overload. It starts I empty. |
| OPT-L07 | Reinitialize a D owner from an lvalue and observe an independent owned copy. |
| OPT-L08 | Reinitialize a D owner from an rvalue and observe the moved value. |
| OPT-L09 | Exact lvalue initializer allocation failure returns `FT_ERR_NO_MEMORY` before invoking the element copy constructor. |
| OPT-L10 | Exact rvalue initializer allocation failure returns `FT_ERR_NO_MEMORY` before invoking the move constructor, leaving the input unchanged. |
| OPT-L11 | Retrying lvalue initialization on the same owner after the forced failure succeeds. |
| OPT-L12 | Retrying rvalue initialization on the same owner after the forced failure succeeds. |
| OPT-L13 | Explicit destroy of I engaged destroys the stored element and releases its allocation exactly once. |
| OPT-L14 | Destructor on I engaged destroys the stored element and releases its allocation. |
| OPT-L15 | Destructor on D does not release already destroyed storage again. |
| OPT-L16 | Destructor on U completes normally and preserves a same-specialization peer's prior diagnostic. |
| OPT-L17 | Move from a distinct U source aborts. |
| OPT-L18 | U self-move aborts because source validation precedes the self check. |
| OPT-L19 | Engaged I self-move preserves the original stored address. |
| OPT-L20 | D self-move succeeds and permits reinitialization. |
| OPT-L21 | Move an empty I source into U, making the destination I empty. |
| OPT-L22 | Move from D to a populated I destination destroys the old element once and leaves the destination inactive. Verify subsequent initialization succeeds. |
| OPT-L23 | Move from populated I to populated I destroys the old value exactly once and transfers the source allocation. |
| OPT-L24 | Forced source lock failure in move to U leaves the source value owned and allows destination initialization. |
| OPT-L25 | Forced source lock failure in move to populated I destroys the old destination element exactly once, preserves the source and allows destination initialization. |

## Operational cases

| ID | Expected result |
|---|---|
| OPT-O01 | Engaged mutable dereference proxy converts to a reference to the stored element. |
| OPT-O02 | Engaged const dereference proxy converts to a const reference to the stored element. |
| OPT-O03 | Engaged mutable proxy arrow returns the stored address. |
| OPT-O04 | Engaged const proxy arrow returns the stored address. |
| OPT-O05 | Mutable dereference on I empty reports `FT_ERR_EMPTY` through the proxy. Its arrow is null. |
| OPT-O06 | Const dereference on I empty reports `FT_ERR_EMPTY` through the proxy. Its arrow is null. |
| OPT-O07 | Direct mutable arrow on I empty returns null and records `FT_ERR_EMPTY`. |
| OPT-O08 | Direct const arrow on I empty returns null and records `FT_ERR_EMPTY`. |
| OPT-O09 | Direct mutable arrow on I engaged returns the original element address. |
| OPT-O10 | Direct const arrow on I engaged returns the original element address. |
| OPT-O11 | Boolean conversion on I empty is false with a success diagnostic. |
| OPT-O12 | Boolean conversion on I engaged is true with a success diagnostic. |
| OPT-O13 | Reset on I engaged destroys the contained element and frees its allocation exactly once while leaving the owner I empty. |
| OPT-O14 | Reset on I empty succeeds without destroying an element or freeing storage. |
| OPT-O15 | A lock failure in `has_value()` returns false and records the injected error. Seed an engaged optional. |
| OPT-O16 | A lock failure in mutable `value()` records the injected error and returns a fallback reference. |
| OPT-O17 | A lock failure in const `value()` records the injected error and returns a fallback reference. |
| OPT-O18 | A lock failure in reset preserves the owned value and its allocation. |
| OPT-O19 | Exact mutex wrapper allocation failure during enable leaves the owner usable without an allocation leak. |
| OPT-O20 | Repeated successful enable makes no new mutex allocation. |
| OPT-O21 | Error-string query on I reports the text for a previously recorded empty-value error. |

Use a nonthrowing move-observable element for allocation and ownership cases. Seed the source before arming the CMA controller and confirm one targeted attempt. Distinguish wrapper creation from the value allocation. For move lock cases enable the mutex on the source, without enabling it on the destination. For other lock cases install the mutex on the tested owner. Snapshot the status before any later call changes it, then reset the override and inspect membership or ownership. Demonstrating a D owner can reinitialize does not by itself distinguish it from U. The failed-state diagnostic follow-up covers that distinction after the source fix.

## Existing evidence and fixture work

- Registered optional tests prove empty initialization, successful construction and mutable/const value access, ordinary reset, populated source move into U and D, and both mutable and const scalar-compatible fallback construction.
- The test named `test_ft_optional_non_default_constructible` uses a type with a public default constructor and calls an accessor requiring that constructor. Preserve its valid behavior coverage and correct the test's claim in OPT-F01. The genuinely non-default element contract is tracked in OPT-H09.
- The move-thread-safety registration checks successful source enable and successful destination disable. Disable also succeeds without a mutex, so OPT-S01 requires direct evidence that the moved destination uses the original mutex, for example lock override reachability through an accessor after moving.

## Source decisions and fixture needs

- OPT-H01 and OPT-H02 track `get_error()` and `get_error_str()` on D. They currently abort on D. The authoritative contract permits the queries and includes allocation failure and explicit destroy as distinct preparations.
- OPT-H03 and OPT-H04 track contained-element copy and move construction throwing after successful allocation in the corresponding explicit initializer. The slot is assigned before placement construction, with lifecycle state committed only afterwards and no rollback handler. Resolve cleanup and failed-state reporting before regression implementation. Distinguish the allocation and construction attempts.
- OPT-H05 and OPT-H06 track the same two throwing construction sites when reached from the lvalue and rvalue compatibility constructors. The wrapper destructor does not run when construction throws. Verify wrapper allocation ownership separately after fixing the explicit initializer paths.
- OPT-H07 tracks diagnostic propagation when moving an I source into I. Destination cleanup can overwrite the specialization's shared error slot before it is read.
- OPT-H08 tracks the analogous D-source move into I. Settle successful return and saved diagnostic semantics separately.
- OPT-H09 tracks genuinely non-default-constructible element access. The `value()` overloads instantiate a default fallback, while the proxy fallback path can form a reference to raw storage without a live value. Decide the supported access contract and replace the raw fallback before testing that path.
- OPT-H10 tracks native recursive mutex setup failure after successful wrapper allocation. Establish a distinct failure fixture.
- OPT-H11 tracks busy disable, where the wrapper is detached and deleted even on a busy result. Establish safe ownership and cleanup before adding a regression.
- OPT-H12 tracks old-destination cleanup failure in move after defining safe busy behavior.

The 70 accepted cases comprise 49 lifecycle and 21 ordinary. One fixture repair, one strengthening task and 12 source or fixture decisions are tracked separately. TPL-L19 and TPL-O17 map to the state and access cases, actual allocation failure and the distinct pending element-construction rollback cases.
