# Shared pointer case reconciliation

[Template sharedptr followup draft registrations](template_sharedptr_followup_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#template_sharedptr_followup-30) lists 30 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Reviewed `Modules/Template/shared_ptr.hpp`, its allocation helpers, the direct shared-pointer bodies, and shared-pointer instantiations in the unique-pointer failure tests. This intake supersedes the [earlier proposal subtotal](template_sharedptr.md). The earlier IDs remain useful for tracing observations. U means default-constructed, I initialized, and D explicitly destroyed. Each new ID denotes one registration.

## Receiver guards

Prepare D by successful initialize and explicit destroy. Read status immediately after each tested operation. For U use a proxy's own error or a valid peer of the same specialization on the same thread to observe the diagnostic. Skip direct diagnostic queries on U except in dedicated child death tests.

| U ID | D ID | Operation and expected result |
|---|---|---|
| SHR-G01U | SHR-G01D | Mutable dereference gives a null proxy with `FT_ERR_INVALID_STATE`. |
| SHR-G02U | SHR-G02D | Const dereference gives a null proxy with `FT_ERR_INVALID_STATE`. |
| SHR-G03U | SHR-G03D | Mutable arrow returns null and records `FT_ERR_INVALID_STATE`. |
| SHR-G04U | SHR-G04D | Const arrow returns null and records `FT_ERR_INVALID_STATE`. |
| SHR-G05U | SHR-G05D | Mutable subscript reports `FT_ERR_INVALID_STATE` in its proxy. |
| SHR-G06U | SHR-G06D | Const subscript reports `FT_ERR_INVALID_STATE` in its proxy. |
| SHR-G07U | SHR-G07D | Mutable get returns null with `FT_ERR_INVALID_STATE`. |
| SHR-G08U | SHR-G08D | Const get returns null with `FT_ERR_INVALID_STATE`. |
| SHR-G09U | SHR-G09D | Mutable retained visit returns `FT_ERR_INVALID_STATE` without executing the callback. |
| SHR-G10U | SHR-G10D | Const retained visit returns `FT_ERR_INVALID_STATE` without executing the callback. |
| SHR-G11U | SHR-G11D | Owner count returns zero with `FT_ERR_INVALID_STATE`. |
| SHR-G12U | SHR-G12D | Unique returns false with `FT_ERR_INVALID_STATE`. |
| SHR-G13U | SHR-G13D | Boolean conversion returns false with `FT_ERR_INVALID_STATE`. |
| SHR-G14U | SHR-G14D | Reset reports `FT_ERR_INVALID_STATE` without adopting an externally owned probe. |

## Lifecycle and ownership

| ID | Isolated expected result |
|---|---|
| SHR-L01 | Empty initialization produces an I handle with zero owners and a success diagnostic. |
| SHR-L02 | Direct null-scalar initialization produces an I empty handle with zero owners. |
| SHR-L03 | Direct scalar adoption produces one owner of the supplied pointer. |
| SHR-L04 | Positive direct allocated-array initialization creates an accessible array with one owner. |
| SHR-L05 | Exact first array allocation failure ends D without attempting element construction. |
| SHR-L06 | Retrying array initialization after a forced first allocation failure succeeds. |
| SHR-L07 | Direct raw adoption on the same owner succeeds after the control-block allocation failure, taking ownership only on retry. |
| SHR-L08 | Destroy on U succeeds and permits first initialization. |
| SHR-L09 | Destroy of I empty makes diagnostic access valid on D. |
| SHR-L10 | Repeated destroy on D releases no additional ownership. |
| SHR-L11 | Destroy of one alias decrements the owner count once and preserves the other alias. |
| SHR-L12 | Direct copy initialize into populated I replaces the old owner and retains the source allocation. |
| SHR-L13 | I self-copy initialization preserves pointer, owner count and mutex. |
| SHR-L14 | Copy initialization from a distinct U source aborts. |
| SHR-L15 | U self-copy initialization aborts. |
| SHR-L16 | Copy initialization from D to U makes the destination D. |
| SHR-L17 | Copy initialization from D into populated I releases the old owner and leaves the destination D. |
| SHR-L18 | Forced copy-initialize source lock failure leaves the source owner count unchanged and the destination destroyed. |
| SHR-L19 | Exact copy-initialize mutex wrapper allocation failure leaves the source owner count unchanged and the destination destroyed. |
| SHR-L20 | Direct move from I to D transfers ownership. |
| SHR-L21 | Direct move from a distinct U source aborts. |
| SHR-L22 | U self-move aborts because source validation precedes the self check. |
| SHR-L23 | I self-move preserves ownership and the installed mutex. |
| SHR-L24 | Direct rvalue initialization from a live source invokes the ownership transfer path. |

For SHR-L05 and SHR-L06 observe failure in the array allocation before the separate control-block allocation. For SHR-L07 preallocate the caller-owned probe, verify failed adoption leaves it owned by the caller, restore allocation, and retry with that same pointer. For SHR-L18 enable the source mutex before injecting the lock error. For SHR-L19 select the first wrapper creation allocation after a source mutex already exists. The native mutex setup path is separate and already exercised by the existing one-shot fixture.

## Operational cases

| ID | Isolated expected result |
|---|---|
| SHR-O01 | Mutable dereference on I empty reports `FT_ERR_INVALID_POINTER`. |
| SHR-O02 | Const dereference on I empty reports `FT_ERR_INVALID_POINTER`. |
| SHR-O03 | Mutable arrow on I empty gives null with `FT_ERR_INVALID_POINTER`. |
| SHR-O04 | Const arrow on I empty gives null with `FT_ERR_INVALID_POINTER`. |
| SHR-O05 | Mutable subscript of an I scalar rejects index zero with `FT_ERR_INVALID_OPERATION`. |
| SHR-O06 | Const subscript of an I scalar rejects index zero with `FT_ERR_INVALID_OPERATION`. |
| SHR-O07 | Const subscript at the last valid array element returns the stored value. |
| SHR-O08 | Const subscript at the array end reports `FT_ERR_OUT_OF_RANGE`. |
| SHR-O09 | Const retained visit on I empty returns `FT_ERR_INVALID_POINTER` without invoking the callback. |
| SHR-O10 | Const retained visit with injected lock failure preserves count and skips its callback. |
| SHR-O11 | Boolean conversion on I empty is false with a success diagnostic. |
| SHR-O12 | Owner-count lock failure returns zero and preserves the injected diagnostic. |
| SHR-O13 | Unique lock failure returns false and retains the underlying owner-count diagnostic. |
| SHR-O14 | Reset range rejection preserves previous ownership and leaves candidate array caller-owned. |
| SHR-O15 | Reset lock failure preserves previous ownership and leaves candidate payload caller-owned. |
| SHR-O16 | Direct copy assignment to an already I handle from an I empty handle clears the destination and releases its former owner. |
| SHR-O17 | I self-copy assignment leaves its owner count unchanged. |
| SHR-O18 | I self-move assignment leaves its owner count unchanged. |
| SHR-O19 | Self-swap leaves the owner count and payload address unchanged. |
| SHR-O20 | Swap with an inactive left receiver preserves the live right owner and records `FT_ERR_INVALID_STATE`. |
| SHR-O21 | Swap with an inactive right operand preserves the live left owner and records `FT_ERR_INVALID_STATE`. |
| SHR-O22 | Exact mutex wrapper allocation failure during enable leaves the handle usable without a mutex. |
| SHR-O23 | Public lock failure reports the injected error and clears the acquired flag. |
| SHR-O24 | Repeated enable on an enabled handle makes no new mutex allocation. |

Use distinctly initialized left and right handles for pair operations. For the lock failures, install the intended mutex before setting the override, inspect the result before any other operation, and restore the override before probing ownership or destroying the fixture. The count helper locks the wrapper. Direct pointer, arrow and dereference accessors do not take that lock.

## Evidence from existing registrations

- The direct bodies verify scalar and array ownership, mutable indexing bounds, ordinary aliases, retained visit through owner reset, and one last release across independent aliases. They already verify raw adoption allocation failure leaves the caller in control, while the compatibility constructor cleans up its own failed adoption.
- Existing array failure bodies check outcomes after a contained constructor throws and after control-block allocation fails. Both assert allocation accounting and retry. They do not force the preceding array allocation itself.
- Existing native copy-setup failure is exact: `pt_recursive_mutex_fail_native_allocation_for_test` in `PThread/pthread_internal.hpp` is consumed by the next `pt_recursive_mutex::initialize()` at native storage allocation in a test build. `test_ft_sharedptr_copy_mutex_failure_keeps_source_available_for_retry` checks the flag was consumed and then tests source count and retry. This fixture can also resolve previously listed native mutex allocation seam questions in other owners after confirming the hook reaches their intended call.
- The busy destroy body explicitly preserves live ownership until unlock. The copy-assignment and swap lock-failure registrations currently exist with direct assertions; retain their drafted execution status until they run on Windows. Do not count TPL-O27/O28 again.
- The original focused ledger's direct copy success, move into U, and move assignment into populated I already have corresponding asserted registrations. This intake covers the gaps that remain.

## Source decisions and fixtures

- SHR-H01, SHR-H02 and SHR-H03 track duplicate empty initialize, duplicate pointer initialize and duplicate size initialize respectively. The three overloads currently return `FT_ERR_INVALID_STATE`, while the general lifecycle rule requires abort in I unless a compatibility exception applies.
- SHR-H04 tracks direct copy assignment to U or D. The assignment implicitly initializes the receiver and is used by existing callers. Resolve the lifecycle exception before changing the contract.
- SHR-H05 tracks copy assignment from a distinct U or D source. Current assignment clears the destination; explicitly reconcile source-state rules with the compatibility path.
- SHR-H06 tracks diagnostic propagation in copy initialize. Move already saves the specialization slot before cleanup. Copy sets success.
- SHR-H07 tracks destruction while busy beyond the existing preserve-and-retry test. Determine how the general cleanup rule applies to ownership that must survive until unlock.
- SHR-H08 tracks exact second-lock failure in pair operations with both mutexes enabled. The ordinary global override is insufficient to target the second live mutex specifically.
- SHR-H09 tracks count saturation at the `int32_t` return boundary. Reach it with an isolated bounded fixture rather than billions of aliases.
- SHR-H10 tracks the contract for reference conversion when a proxy has no element or its element type cannot be default-constructed.
- SHR-H11 tracks synchronization and lifetime expectations of borrowed pointer access with optional thread safety enabled. The retained-visit API has different guarantees.

The 76 accepted cases comprise 52 lifecycle and 24 ordinary cases. Eleven source or fixture decisions are tracked separately. TPL-L16 was provisional, so this intake expands it without subtracting historical missing entries. TPL-L17/O10 retain their narrower covered outcomes, with remaining exact allocation cases recorded individually here.
