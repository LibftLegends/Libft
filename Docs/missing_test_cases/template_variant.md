# Variant test inventory

[Template variant draft registrations](template_variant_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 26 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_variant-26) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/variant.hpp`, the Template compile fixtures, the three registered direct test files, and production references. U means default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration.

The explicit compilation fixture uses `ft_variant<int32_t, const char *>`. Test dispatch also uses a three-alternative specialization to exercise recursive selection beyond the second type, and tracked nontrivial alternatives to distinguish element destruction from storage release. This is a variadic template with no fixed global alternative list. There is no public runtime index setter or lookup by arbitrary integer index. Empty `npos` behavior and requesting a declared but inactive type are separately observable through the public API.

## Receiver guards

Use ordinary default construction for U and verify successful initialize followed by explicit destroy for D. Use a valid declared type for the template argument and a nonthrowing visitor. Attribute termination to the lifecycle guard, capturing the method diagnostic when available in the Windows child runner.

| U ID | D ID | Operation that must abort |
|---|---|---|
| VAR-G01U | VAR-G01D | `emplace<T>(value)` |
| VAR-G02U | VAR-G02D | `holds_alternative<T>()` |
| VAR-G03U | VAR-G03D | Mutable `get<T>()` |
| VAR-G04U | VAR-G04D | Const `get<T>()` |
| VAR-G05U | VAR-G05D | `visit(visitor)` |
| VAR-G06U | VAR-G06D | `reset()` |
| VAR-G07U | VAR-G07D | `enable_thread_safety()` |
| VAR-G08U | VAR-G08D | `disable_thread_safety()` |
| VAR-G09U | VAR-G09D | `is_thread_safe()` |
| VAR-G10U | VAR-G10D | `lock(&acquired)` |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| VAR-L01 | A second empty initialize on I aborts. |
| VAR-L02 | A typed initializer on I aborts before constructing the proposed alternative. |
| VAR-L03 | Destroy on U succeeds and the same owner remains eligible for initialization. |
| VAR-L04 | Repeated destroy on D performs no additional free. |
| VAR-L05 | Same-owner empty reinitialization after destroy of an engaged variant has no active alternative. |
| VAR-L06 | Typed reinitialization on D selects the specified second alternative and stores the supplied value. |
| VAR-L07 | Exact empty initialize allocation failure returns `FT_ERR_NO_MEMORY` and leaves usable destroyed diagnostic access. |
| VAR-L08 | Same-owner empty initialization retry after allocation failure succeeds. |
| VAR-L09 | Exact typed lvalue initialize allocation failure occurs before copying the alternative. |
| VAR-L10 | Exact typed rvalue initialize allocation failure occurs before moving the alternative and leaves its argument unchanged. |
| VAR-L11 | Retrying typed initialization on the same owner after backing allocation failure stores the requested alternative. |
| VAR-L12 | Explicit destroy invokes the active nontrivial alternative destructor once and frees its backing storage. |
| VAR-L13 | Destructor on I engaged destroys the active alternative and frees its storage. |
| VAR-L14 | Destructor on D does not release already destroyed storage again. |
| VAR-L15 | Destructor on U completes normally and preserves a same-specialization peer's prior diagnostic. |
| VAR-L16 | Explicit move from a distinct U source aborts. |
| VAR-L17 | U self-move aborts because the source guard precedes identity handling. |
| VAR-L18 | I self-move preserves the active alternative and original stored address. |
| VAR-L19 | D self-move succeeds and leaves destroyed diagnostic access valid. |
| VAR-L20 | Move from distinct D to U makes the destination D. Immediate diagnostic access distinguishes D from U. |
| VAR-L21 | Move from D to engaged I destroys the old destination element exactly once, leaving the destination D. |
| VAR-L22 | Move of an engaged I owner into D transfers the original alternative storage without constructing another alternative. |

## Alternative dispatch and operational failures

| ID | Expected result |
|---|---|
| VAR-O01 | Const read of the active second alternative in `ft_variant<int32_t, const char *>` returns a valid proxy to the stored pointer. |
| VAR-O02 | Const read of an inactive second alternative while the first is active returns a null proxy with `FT_ERR_INVALID_OPERATION`. |
| VAR-O03 | With the third alternative active, mutable get selects it and returns its stored address. |
| VAR-O04 | With the third alternative active, const get selects it and returns its stored address. |
| VAR-O05 | Visit an active second alternative and invoke its type-specific visitor exactly once. |
| VAR-O06 | Visit an active third alternative and invoke its type-specific visitor exactly once. |
| VAR-O07 | An empty I visit leaves the visitor call count at zero, even when it could handle every alternative. |
| VAR-O08 | Fresh I empty reports false for a declared alternative with a success diagnostic. |
| VAR-O09 | Compatibility construction from a const lvalue of the second declared type stores an independent copy. |
| VAR-O10 | Typed initializer of a move-only third alternative transfers the original value and selects that alternative. |
| VAR-O11 | Cross-type emplace destroys the former tracked alternative exactly once before publishing the replacement. |
| VAR-O12 | Same-type emplace destroys the former tracked value exactly once and publishes the new value. |
| VAR-O13 | Reset destroys the active alternative once and retains backing storage for a later emplace. |
| VAR-O14 | Reset on I empty succeeds without an element destructor or backing free. |
| VAR-O15 | Forced emplace lock failure leaves the prior alternative and its value intact. |
| VAR-O16 | Forced holds-alternative lock failure returns false with the injected status. Seed the requested active type. |
| VAR-O17 | Forced mutable get lock failure publishes the injected status in a null proxy. |
| VAR-O18 | Forced const get lock failure publishes the injected status in a null proxy. |
| VAR-O19 | Forced visit lock failure publishes the injected status without invoking the visitor. |
| VAR-O20 | Forced reset lock failure leaves the active alternative intact. |
| VAR-O21 | Forced public lock failure returns the injected error and clears the acquired flag. |
| VAR-O22 | Exact mutex wrapper allocation failure leaves thread safety disabled and records `FT_ERR_NO_MEMORY`. |
| VAR-O23 | Repeated enable on an enabled owner makes no new mutex allocation. |
| VAR-O24 | Initialized error-string query returns text for an inactive-alternative access. |

Arm the allocator after constructing inputs and observe each intended attempt. Typed initialization allocates backing storage through the empty initializer before calling emplace. Failed allocation and a throwing element constructor are different sites. Exercise nontrivial alternatives with separate counters for stored objects and arguments. For lock failures install the mutex and seed the alternative before injecting the recursive lock error. Read the status before any later call replaces it, restore the override, then inspect the preserved alternative. For VAR-O22 establish the build's routing of wrapper `nothrow` allocation. Normal successful initialize has backing storage, so emplace itself reuses storage. The internal null-storage allocation path requires a separately justified reachable state before it becomes a test case.

## Existing evidence

- The registered two-alternative emplace test switches from first to second, checks both payloads, and validates mutable access requesting the inactive first type. The fallback test checks mutable and const get on an active first type and their empty failure diagnostics after reset.
- The visit/reset test covers first-type visit, successful reset and the empty visit error. The visitor body only updates a sum, so VAR-O07 counts invocations independently from returned status.
- The two populated move tests call explicit move despite legacy names that mention constructors or assignment. They cover adoption into U and into populated I, source reuse and transfer with a mutex. Another move body covers the disabled path. The diagnostics body already validates U termination and valid D access.
- The compile-only usage helper in `template_variant.cpp` uses mutating methods before initialization, but it is never invoked and only evidences template compilation. The trait test covers deleted move construction and move assignment. Public owner copy and move construction/assignment are deleted; copying an alternative into the wrapper is a distinct supported operation.

## Source decisions and fixture needs

- VAR-H01 and VAR-H02 track `unlock(false)` in U and D respectively. Current code returns silently in both states. Resolve the cleanup convention against the lifecycle policy.
- VAR-H03 tracks I-source diagnostic propagation into I and VAR-H04 tracks D-source diagnostic propagation into I. Destination cleanup can overwrite the shared slot before move samples it.
- VAR-H05 tracks destroy after a lock acquisition failure. Current destroy returns before element and storage cleanup. Define safe ownership and cleanup when the mutex cannot be acquired.
- VAR-H06 tracks busy disable, which detaches and deletes the mutex wrapper despite an unsuccessful destroy. Define safe unlock and retry ownership.
- VAR-H07 tracks destruction after mutex teardown failure, including whether the wrapper may remain I after its storage was freed. Resolve the resulting state before testing subsequent operations.
- VAR-H08 tracks old-destination destroy failure during explicit move and the source-preservation guarantee.
- VAR-H09 tracks a native mutex allocation failure after wrapper allocation. Verify a separate exact injection site.
- VAR-H10 tracks null acquired-flag output with a live mutex. Resolve the public lock contract first.
- VAR-H11 and VAR-H12 track throws from alternate lvalue copy and rvalue move during typed initialization, after backing allocation succeeds. The exception bypasses the cleanup based on the returned error.
- VAR-H13 and VAR-H14 track throwing lvalue and rvalue replacement in emplace. Old alternative destruction precedes construction, while the mutex is held. Establish the defined state and ownership outcome after each failure.
- VAR-H15 tracks throwing contained construction through a compatibility constructor. The owner destructor does not run when its constructor throws. Verify backing release once initializer and constructor guarantees are settled.
- VAR-H16 tracks a throwing visitor with thread safety enabled. Define lock cleanup and visitor exception support.
- VAR-H17 tracks alignment support for over-aligned alternatives. Storage follows the most-aligned declared type and allocation uses plain CMA allocation. Establish the allocator alignment guarantee before exercising construction.
- VAR-H18 tracks direct reference conversion from a proxy of a genuinely non-default-constructible alternative. Its fallback expression requires a default constructor. Establish the supported access contract separately from pointer-valued proxy access.

The 66 accepted cases comprise 42 lifecycle and 24 ordinary cases. Eighteen more source or fixture decisions are tracked separately. TPL-L20 and TPL-O18 map to the state and access cases, backing allocation and the distinct pending alternative-construction failures.
