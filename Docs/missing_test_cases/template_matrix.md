# Template matrix test inventory

[Template matrix draft registrations](template_matrix_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 38 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_matrix-38) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/matrix.hpp`, its placement construction and allocation helpers, and the three registered direct test files. This is the heap-backed Template matrix. The Math module's fixed-size linear-algebra types have separate evidence. U means default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration.

## Receiver and operand guards

Use ordinary scalar elements. For D, initialize successfully and explicitly destroy before the tested call. For binary operations keep the other operand I so the intended guard is the one reached. Capture method diagnostics where supported by the Windows child runner.

| U ID | D ID | Operation that must abort |
|---|---|---|
| TMX-G01U | TMX-G01D | `enable_thread_safety()` |
| TMX-G02U | TMX-G02D | `is_thread_safe()` |
| TMX-G03U | TMX-G03D | `lock(&acquired)` |
| TMX-G04U | TMX-G04D | `unlock(FT_FALSE)` |
| TMX-G05U | TMX-G05D | `init(rows, cols)` |
| TMX-G06U | TMX-G06D | Mutable `at(row, column)` |
| TMX-G07U | TMX-G07D | Const `at(row, column)` |
| TMX-G08U | TMX-G08D | `rows()` |
| TMX-G09U | TMX-G09D | `cols()` |
| TMX-G10U | TMX-G10D | `add` on inactive receiver |
| TMX-G11U | TMX-G11D | `add` with inactive right operand |
| TMX-G12U | TMX-G12D | `multiply` on inactive receiver |
| TMX-G13U | TMX-G13D | `multiply` with inactive right operand |
| TMX-G14U | TMX-G14D | `transpose()` |
| TMX-G15U | TMX-G15D | `determinant()` |
| TMX-G16U | TMX-G16D | `clear()` |
| TMX-G17U | TMX-H01 | `get_error()` on U. D needs the source fix below. |
| TMX-G18U | TMX-H02 | `get_error_str()` on U. D needs the source fix below. |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| TMX-L01 | A second configured initialize on I aborts. |
| TMX-L02 | Explicit-dimension initialize on I aborts. |
| TMX-L03 | Destroy on U succeeds and permits first initialization. |
| TMX-L04 | Repeated destroy on D succeeds without another free. |
| TMX-L05 | Configured 0×0 initialize and destroy complete without allocating backing storage. |
| TMX-L06 | Reinitialize after explicitly destroying a populated matrix and observe value-initialized elements. |
| TMX-L07 | Exact initial backing allocation failure returns `FT_ERR_NO_MEMORY` without constructing elements. |
| TMX-L08 | Initialization retry on the same owner after backing allocation failure succeeds at the configured dimensions. |
| TMX-L09 | Explicit destroy invokes each stored element destructor once and releases the allocation. |
| TMX-L10 | Destructor on I releases the stored elements and backing allocation. |
| TMX-L11 | Destructor on D does not release previously destroyed storage again. |
| TMX-L12 | Destructor on U completes normally and preserves a same-specialization peer's prior diagnostic. |
| TMX-L13 | Move from a distinct U source aborts. |
| TMX-L14 | I self-move preserves the original element addresses and shape. |
| TMX-L15 | D self-move succeeds and preserves the configured dimensions for later initialization. |
| TMX-L16 | Move from D to U transfers configured dimensions, visible after later initialization. |
| TMX-L17 | Move from distinct D to D transfers the source configuration for later initialization. |
| TMX-L18 | Move from D into populated I destroys the previous elements and backing storage, and permits reinitialization with the source configuration. |
| TMX-L19 | Move from populated I to D transfers the original element storage without reconstructing the elements. |
| TMX-L20 | Move into populated I releases each old destination element exactly once. |
| TMX-L21 | Disable thread safety on U with no mutex succeeds. |
| TMX-L22 | Disable thread safety on D with no mutex succeeds. |

## Dimensions, arithmetic and failure cases

| ID | Expected result |
|---|---|
| TMX-O01 | Const at on a populated rectangular matrix aliases the last valid element. |
| TMX-O02 | Mutable at with row equal to row count returns a fallback and records `FT_ERR_INVALID_ARGUMENT`. |
| TMX-O03 | Mutable at with column equal to column count returns a fallback and records `FT_ERR_INVALID_ARGUMENT`. |
| TMX-O04 | Const at with row equal to row count records `FT_ERR_INVALID_ARGUMENT`. |
| TMX-O05 | Const at with column equal to column count records `FT_ERR_INVALID_ARGUMENT`. |
| TMX-O06 | At on I with zero rows and positive columns rejects index zero. |
| TMX-O07 | At on I with positive rows and zero columns rejects index zero. |
| TMX-O08 | Init rejects dimension multiplication overflow on a populated I matrix before allocation and retains its previous elements. |
| TMX-O09 | Init rejects byte-size overflow when the element count itself fits, before any backing allocation. |
| TMX-O10 | Retrying `init` on I after backing allocation failure accepts a valid replacement and yields usable elements. The old-data retention contract is tracked separately. |
| TMX-O11 | Clear destroys live elements once and resets both dimensions to zero while the owner remains I. |
| TMX-O12 | Clear preserves an installed mutex, verified by reacquiring it. |
| TMX-O13 | Multiplication rejects unequal inner dimensions before creating a result. |
| TMX-O14 | Multiplying 0×2 by 2×3 yields a 0×3 result with no element array. |
| TMX-O15 | Determinant of a nonsquare matrix returns the zero fallback with `FT_ERR_INVALID_ARGUMENT` before scratch allocation. |
| TMX-O16 | Determinant of a singular square floating-point matrix returns zero with success. |
| TMX-O17 | Determinant of an invertible floating-point matrix requiring a row swap returns the signed determinant and preserves inputs. |
| TMX-O18 | Exact determinant scratch allocation failure reports `FT_ERR_NO_MEMORY` and preserves the matrix. |
| TMX-O19 | Add result-wrapper allocation failure returns null without modifying either operand. |
| TMX-O20 | Add result-backing allocation failure releases the successfully created wrapper and returns null. |
| TMX-O21 | Multiply result-wrapper allocation failure returns null without modifying either operand. |
| TMX-O22 | Multiply result-backing allocation failure releases the successfully created wrapper and returns null. |
| TMX-O23 | Transpose result-wrapper allocation failure returns null without modifying the operand. |
| TMX-O24 | Transpose result-backing allocation failure releases the successfully created wrapper and returns null. |
| TMX-O25 | Init lock failure returns false and retains earlier dimensions and data. |
| TMX-O26 | Mutable at lock failure returns a fallback and records the injected diagnostic. |
| TMX-O27 | Const at lock failure returns a fallback and records the injected diagnostic. |
| TMX-O28 | Rows lock failure returns zero and records the injected diagnostic. Seed positive rows. |
| TMX-O29 | Cols lock failure returns zero and records the injected diagnostic. Seed positive columns. |
| TMX-O30 | Clear lock failure preserves existing elements. |
| TMX-O31 | Public lock failure reports the injected status and clears the acquired flag. |
| TMX-O32 | Exact mutex wrapper allocation failure leaves thread safety disabled and existing elements usable. |
| TMX-O33 | Repeated enable on an enabled matrix makes no additional mutex allocation. |
| TMX-O34 | Initialized error-string query returns text for the last rejected index. |
| TMX-O35 | Add fails at the first operand lock, reports the injected diagnostic and makes no result allocation. |
| TMX-O36 | Multiply fails at the first operand lock, reports the injected diagnostic and makes no result allocation. |
| TMX-O37 | Transpose lock failure returns null and preserves the operand. |
| TMX-O38 | Determinant lock failure returns zero with the injected status and makes no scratch allocation. |

For result allocation cases use positive result dimensions and arm the observer after preparing all operands. Wrapper creation is allocation one and initialization of its backing array is allocation two, provided the test binary routes global `nothrow` new through CMA. For scratch failure use a nonempty square arithmetic matrix and confirm a single scratch attempt. Observe status before checking dimensions or elements. For lock failures enable the mutex and seed the matrix before injecting the override. Restore it before using the matrix for verification or cleanup.

## Existing evidence

- The registered arithmetic body checks a rectangular product, self-add under a live mutex, transpose, and rejected addition of mismatched shapes. The zero-width body covers both N×0 and 0×N initialization, positive-dimensional output with zero inner dimension, row-times-column overflow on resize, and byte-size overflow at initialization. TMX-O08 adds preservation of populated data, and TMX-O09 distinguishes byte overflow in a live resize from initial rejection.
- The dedicated move bodies call explicit move and cover transfer into U and into populated I, with mutex adoption, source reinitialization and content assertions. The thread-safety bodies cover normal enable/disable, contention and ordinary locking.

## Source decisions and fixture needs

- TMX-H01 and TMX-H02 track both diagnostics on D. The implementation aborts there, contrary to Libft's lifecycle rules.
- TMX-H03 tracks U self-move. The implementation checks identity before validating the source.
- TMX-H04 and TMX-H05 track I-source and D-source diagnostic propagation, since move currently writes success after transfer.
- TMX-H06 tracks default element construction throwing during initialize after part of the array was constructed. Dimensions and lifecycle state are committed late, and construction has no rollback handler. Count successful constructions and destruction of exactly those elements separately from backing storage release after the fix.
- TMX-H07 tracks throwing default element construction in live resize, including mutex release.
- TMX-H08 tracks allocation failure in live resize after the prior array has already been cleared. Decide the required retention or empty-state guarantee before asserting it.
- TMX-H09 tracks add result assignment or element addition throwing. TMX-H10 tracks multiplication's arithmetic and result-assignment failure. TMX-H11 tracks throwing copy assignment during transpose. Define the supported element contract and clean up partial results and operand locks before these regressions.
- TMX-H12 tracks determinant scratch lifetime for nontrivial element types. The scratch buffer is raw storage and the loop uses assignment. Establish supported element types and correct scratch lifetime before testing them.
- TMX-H13 tracks non-exact integer elimination. Integer division truncates factors in the current determinant algorithm. Agree the integer arithmetic contract before adding a mathematical regression.
- TMX-H14 tracks 0×0 determinant semantics. The implementation attempts a zero-byte CMA allocation before initializing the mathematical result.
- TMX-H15 and TMX-H16 track add and multiply failure when acquisition of the second operand mutex fails after the first was acquired. The existing global override cannot target that second acquisition with both mutexes enabled. Require a selective fixture that can also verify release of the first.
- TMX-H17 tracks native mutex setup failure after successful wrapper allocation. Establish a distinct failure fixture.
- TMX-H18 tracks busy disable deleting a mutex wrapper after unsuccessful destruction. Establish safe unlock and retry ownership.
- TMX-H19 tracks move following failed old-destination cleanup, once busy handling has safe ownership semantics.
- TMX-H20 tracks null acquire output to public lock with an installed mutex. Establish the ownership reporting contract.

The 94 accepted cases comprise 56 lifecycle and 38 ordinary. Twenty source or fixture decisions are tracked separately. TPL-L30 and TPL-O16 map to the state, access, dimension and allocation cases, with throwing element handling recorded separately.
