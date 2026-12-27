# Tuple test inventory

[Template tuple draft registrations](template_tuple_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#template_tuple-21) lists 21 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Reviewed `Modules/Template/tuple.hpp`, its placement construction helper, the Template compilation fixture, and both registered direct test files. U means default-constructed, I initialized, and D explicitly destroyed. R means reset: the owner is still I and its backing tuple has been released. Each runtime ID denotes one registration.

## Receiver guards

Use scalar fields and select the access overload explicitly. For D, initialize successfully and explicitly destroy before the tested call. Attribute termination to the selected lifecycle guard using the diagnostic when supported by the Windows child runner.

| U ID | D ID | Operation that must abort |
|---|---|---|
| TUP-G01U | TUP-G01D | Mutable `get<0>()` |
| TUP-G02U | TUP-G02D | Const `get<0>()` |
| TUP-G03U | TUP-G03D | Mutable `get<T>()` |
| TUP-G04U | TUP-G04D | Const `get<T>()` |
| TUP-G05U | TUP-G05D | `reset()` |
| TUP-G06U | TUP-G06D | `enable_thread_safety()` |
| TUP-G07U | TUP-G07D | `is_thread_safe()` |
| TUP-G08U | TUP-G08D | `lock(&acquired)` |
| TUP-G09U | TUP-G09D | `unlock(FT_FALSE)` |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| TUP-L01 | A second initialize on I aborts. |
| TUP-L02 | Initialize after reset, while still in I, aborts. Rebuild uses an explicit destroy followed by initialization. |
| TUP-L03 | Destroy on U succeeds and the same owner remains eligible for initialization. |
| TUP-L04 | Repeated destroy on D succeeds without another free. |
| TUP-L05 | Same-owner initialization after destroy of a populated tuple builds value-initialized fields. |
| TUP-L06 | Exact `initialize()` allocation failure returns `FT_ERR_NO_MEMORY` and leaves the owner D with no surviving storage. |
| TUP-L07 | Same-owner initialization retry after allocation failure succeeds and constructs the fields. |
| TUP-L08 | Exact compatibility-constructor allocation failure constructs no contained fields and leaves the owner D. Seed a success diagnostic and verify the allocation result independently of it. |
| TUP-L09 | Explicit destroy releases each live tracked field and the tuple allocation exactly once. |
| TUP-L10 | Destructor on I releases the fields and tuple allocation. |
| TUP-L11 | Destructor on D does not release previously destroyed storage again. |
| TUP-L12 | Destructor on U completes normally and preserves a same-specialization peer's prior diagnostic. |
| TUP-L13 | Move from a distinct U source aborts. |
| TUP-L14 | I self-move preserves the original field addresses and values. |
| TUP-L15 | D self-move succeeds and preserves valid destroyed diagnostic access. |
| TUP-L16 | Move from D to U makes the destination D. Immediate diagnostic access distinguishes D from U. |
| TUP-L17 | Move from D to populated I destroys the previous destination fields once and leaves the destination D. |
| TUP-L18 | Move from I to D transfers the storage addresses without constructing fields again. |
| TUP-L19 | Disable thread safety on U returns `FT_ERR_INVALID_STATE`. |
| TUP-L20 | Disable thread safety on D without a mutex returns success. |
| TUP-L21 | After reset and explicit destroy, the same owner can initialize again with usable fields. |

## Access and failure cases

| ID | Expected result |
|---|---|
| TUP-O01 | Const index lookup of the first field aliases its original value. |
| TUP-O02 | Const index lookup of the middle field of a triple aliases its original value. |
| TUP-O03 | Const index lookup of the last field of a triple aliases its original value. |
| TUP-O04 | Const type lookup aliases the matching unique field. |
| TUP-O05 | Mutable first-field type lookup aliases index zero in a three-distinct-type tuple. |
| TUP-O06 | Mutable middle-field type lookup aliases index one in a three-distinct-type tuple. |
| TUP-O07 | Const indexed access distinguishes both fields when their types are identical. |
| TUP-O08 | Successful reset preserves the installed mutex, verified by reacquiring it afterwards. |
| TUP-O09 | After reset, const indexed get returns the fallback and records `FT_ERR_INVALID_OPERATION`. |
| TUP-O10 | After reset, mutable type get returns the fallback and records `FT_ERR_INVALID_OPERATION`. |
| TUP-O11 | After reset, const type get returns the fallback and records `FT_ERR_INVALID_OPERATION`. |
| TUP-O12 | Reset destroys each tracked field and the backing allocation once while the owner stays I. |
| TUP-O13 | Injected lock failure in mutable indexed get reports `FT_ERR_SYS_MUTEX_LOCK_FAILED` and returns a fallback reference. |
| TUP-O14 | Injected lock failure in const indexed get reports `FT_ERR_SYS_MUTEX_LOCK_FAILED` and returns a fallback reference. |
| TUP-O15 | Injected lock failure in mutable type get reports `FT_ERR_SYS_MUTEX_LOCK_FAILED` and returns a fallback reference. |
| TUP-O16 | Injected lock failure in const type get reports `FT_ERR_SYS_MUTEX_LOCK_FAILED` and returns a fallback reference. |
| TUP-O17 | Injected lock failure in reset preserves the tuple storage and the original fields. |
| TUP-O18 | Public lock failure reports `FT_ERR_SYS_MUTEX_LOCK_FAILED` and clears the acquired flag. |
| TUP-O19 | Exact mutex wrapper allocation failure leaves thread safety disabled and the fields usable. |
| TUP-O20 | Repeated enable on an enabled tuple makes no new mutex allocation. |

Prepare tracked inputs before arming a CMA failure observer. TUP-L06–08 each target the single wrapped tuple allocation. Distinguish that attempt from constructors of fields that could allocate, and avoid using field construction order as a portability assumption. Use a valid destroyed-state diagnostic or a separate lifecycle observation to distinguish D from U. For lock failure cases install the mutex and seed the fields before setting the recursive mutex override. Snapshot the mapped error first and restore the override before probing the fields. Confirm TUP-O19 observes the build's wrapper `nothrow` allocation route.

## Already exercised and compile-time scope

- The registered construction test checks mutable indexed reads of three fields and mutable type lookup of the third. The reset test asserts mutable indexed fallback and successful repeated reset but initializes a separate tuple. TUP-L21 targets recovery of the original instance after reset and explicit destroy.
- The dedicated move tests call the explicit helper and assert contents moved into U and into populated I, with source reinitialization. The diagnostic body covers U aborts and D acceptance for both diagnostic methods. The thread-safety tests cover installation, contention and normal disable.
- TUP-C01 through TUP-C03 identify separate compile-time rejection checks for an index beyond the declared arity, a missing type, and an ambiguous duplicate type. The signatures use `std::tuple_element` and `std::get` rather than a runtime index or type discriminator. Use a negative-compilation fixture that instantiates each method body and compares against a valid control. TUP-C04 covers wrong constructor arity, which fails when instantiating the wrapped tuple construction. These four compilation cases are excluded from the runtime count.

## Source decisions and fixture needs

- TUP-H01 tracks U self-move. The implementation returns success before validating the source, contrary to Libft's lifecycle ordering.
- TUP-H02 and TUP-H03 track I-source and D-source diagnostic propagation. Explicit move sets success after state transfer.
- TUP-H04 tracks exception during default field construction in explicit initialize. The `std::tuple` subobjects unwind, but wrapper-owned storage has no cleanup handler and the lifecycle commit is later.
- TUP-H05 and TUP-H06 track throwing field copy and move construction respectively in the compatibility constructor after the wrapped allocation succeeds. The wrapper destructor does not run if its constructor throws. Observe subobject destruction and backing allocation separately. A shared attempt counter across instrumented fields can arrange a failure after at least one successful field construction without relying on the library's construction order.
- TUP-H07 tracks supported access with a genuinely non-default-constructible field. Even a successful access instantiates the default fallback expression.
- TUP-H08 tracks over-aligned field support. The backing `std::tuple` may require stronger alignment than a plain CMA allocation guarantees. Establish that guarantee before testing construction.
- TUP-H09 tracks native recursive mutex setup failure after successful wrapper allocation. Establish a distinct exact fixture.
- TUP-H10 tracks busy disable, which detaches the wrapper and deletes it even when mutex destruction reports busy.
- TUP-H11 tracks old-destination destroy failure during move and source preservation once the busy path has safe ownership semantics.
- TUP-H12 tracks public lock with null acquire output and an installed mutex. Define the intended ownership status before exercising the case.
- TUP-H13 tracks compatibility-constructor allocation failure reporting. It sets D and leaves the previous diagnostic untouched. Decide how callers should discover construction failure before asserting a changed reporting contract.

The 59 accepted runtime cases comprise 39 lifecycle and 20 ordinary cases. Four compile-time cases and 13 source or fixture decisions are tracked separately. TPL-L21 maps to the lifecycle and failure cases. TPL-O19 maps to public field access and compile-time rejection, with contained constructor rollback tracked separately.
