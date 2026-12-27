# Circular buffer test inventory

[Template circular buffer draft registrations](template_circular_buffer_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 28 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_circular_buffer-28) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/circular_buffer.hpp`, Libft's lifecycle and thread-safety rules, and the three dedicated registered test files. U means constructed but not initialized, I initialized, and D explicitly destroyed. Each ID denotes one registration.

## Lifecycle guards

Use scalar elements and capacity two for the death fixtures. Initialize and explicitly destroy before D calls. Check the lifecycle abort route and, where captured by the child runner, the diagnostic naming the tested method. In particular, select the lvalue and rvalue overloads explicitly.

| U ID | D ID | Method that must abort |
|---|---|---|
| CBUF-G01U | CBUF-G01D | Lvalue `push` |
| CBUF-G02U | CBUF-G02D | Rvalue `push` |
| CBUF-G03U | CBUF-G03D | `pop()` |
| CBUF-G04U | CBUF-G04D | `is_full()` |
| CBUF-G05U | CBUF-G05D | `is_empty()` |
| CBUF-G06U | CBUF-G06D | `size()` |
| CBUF-G07U | CBUF-G07D | `capacity()` |
| CBUF-G08U | CBUF-G08D | `enable_thread_safety()` |
| CBUF-G09U | CBUF-G09D | `is_thread_safe()` |
| CBUF-G10U | CBUF-G10D | `lock(&acquired)` |
| CBUF-G11U | CBUF-G11D | `clear()` |
| CBUF-G12U | CBUF-H01 | `get_error()` on U. The D outcome needs the source fix below. |
| CBUF-G13U | CBUF-H02 | `get_error_str()` on U. The D outcome needs the source fix below. |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| CBUF-L01 | A second `initialize()` on I aborts. |
| CBUF-L02 | Destroy on U succeeds and the same owner remains eligible for first initialization. |
| CBUF-L03 | Repeated destroy on D succeeds without another free. |
| CBUF-L04 | Same-owner reinitialization after explicit destroy of a populated buffer restores configured capacity and starts empty. |
| CBUF-L05 | Exact backing allocation failure returns `FT_ERR_NO_MEMORY` and leaves no live allocation. Check the returned error and allocator evidence, since diagnostics on D currently abort. |
| CBUF-L06 | Retrying initialization on the same owner after the forced allocation failure produces an empty buffer of the configured capacity. |
| CBUF-L07 | Positive-capacity initialize reserves storage without constructing elements. |
| CBUF-L08 | Zero-capacity initialize makes no backing allocation. |
| CBUF-L09 | Explicit destroy of a wrapped nontrivial range destroys each live element exactly once. |
| CBUF-L10 | Destructor on I releases the backing allocation and the elements still in it. |
| CBUF-L11 | Destructor on D does not release previously destroyed storage again. |
| CBUF-L12 | Destructor on U completes normally and preserves a prior diagnostic of an I peer of that specialization. |
| CBUF-L13 | Move from a distinct U source aborts. |
| CBUF-L14 | I self-move preserves a wrapped FIFO sequence. |
| CBUF-L15 | D self-move completes and leaves the configured capacity intact on reinitialization. |
| CBUF-L16 | Move from distinct D to U transfers configured capacity for later initialization and leaves the destination inactive. |
| CBUF-L17 | Move from distinct D to D transfers the source configuration for later initialization. |
| CBUF-L18 | Move from D to a populated I destination destroys its old elements and takes the source's configured capacity. |
| CBUF-L19 | Move a wrapped source into D and read the complete FIFO order from the original allocation without moving the stored elements. |
| CBUF-L20 | Move an empty zero-capacity I source into U, leaving the destination initialized and empty at capacity zero. |
| CBUF-L21 | Disable thread safety on U returns `FT_ERR_INVALID_STATE`. |
| CBUF-L22 | Disable thread safety on D without a mutex returns success. |

## Operational cases

| ID | Expected result |
|---|---|
| CBUF-O01 | Full buffer rejects an lvalue push without copying the input or replacing the oldest entry. |
| CBUF-O02 | Full buffer rejects an rvalue push without consuming the input or changing FIFO order. |
| CBUF-O03 | Zero-capacity buffer rejects an rvalue push with `FT_ERR_FULL` and leaves the input unmoved. |
| CBUF-O04 | Capacity one supports pop followed by push into the same slot and returns the replacement value. |
| CBUF-O05 | Successful lvalue push into reserved space constructs the copy without another backing allocation. |
| CBUF-O06 | Successful rvalue push into reserved space moves the input without another backing allocation. |
| CBUF-O07 | Pop destroys the stored element as it transfers the payload to the caller. Distinguish the storage object from temporary return objects. |
| CBUF-O08 | Clear of a wrapped nontrivial range destroys each live element exactly once. Track per-element counts instead of a bitmask. |
| CBUF-O09 | After clear, pushing and reading a fresh full FIFO sequence reuses the reserved allocation. |
| CBUF-O10 | Clear preserves an enabled mutex. |
| CBUF-O11 | Repeated clear on an already empty I buffer causes no element destruction or backing free. |
| CBUF-O12 | Lvalue push lock failure leaves the existing sequence and input intact. |
| CBUF-O13 | Rvalue push lock failure leaves the input unmoved. |
| CBUF-O14 | Pop lock failure returns the fallback and preserves the front element. |
| CBUF-O15 | Is-full lock failure returns false and publishes the injected status. Seed an actually full buffer. |
| CBUF-O16 | Is-empty lock failure returns true and publishes the injected status. Seed a populated buffer. |
| CBUF-O17 | Size lock failure returns zero and publishes the injected status. Seed a populated buffer. |
| CBUF-O18 | Capacity lock failure returns zero and publishes the injected status. Seed positive capacity. |
| CBUF-O19 | Clear lock failure preserves the wrapped sequence. |
| CBUF-O20 | Public lock failure reports the injected status and clears the acquired flag. |
| CBUF-O21 | Mutex wrapper allocation failure in enable leaves mutex ownership absent. |
| CBUF-O22 | Repeated enable on an enabled owner makes no new mutex allocation. |
| CBUF-O23 | `get_error_str()` on I returns the text for a previously recorded full-buffer error. |
| CBUF-O24 | At capacity zero, both the full and empty predicates return true. |

For CBUF-L05/06 use a positive, multiplication-safe capacity and arm the CMA controller immediately before initialization. Prove a single backing allocation attempt at the intended call, and restore the controller before later checks. Keep failure and recovery as separate registrations. CBUF-O21 targets wrapper `nothrow` allocation and requires the test build's CMA routing. For CBUF-O12–20 install the recursive mutex and prepare the queue before injecting a lock error. Observe the method status before any query overwrites it, reset the override, then check preserved data. For explicitly counted lifetimes, track observed constructors and destructors on stored objects independently of stack arguments and return values.

## Existing evidence

- The registered cycle and wraparound bodies cover capacity three and two respectively. They fill, pop, push the capacity-plus-one item, then drain in order. The error-state body directly covers ordinary rvalue rejection while full and an empty pop. It clears immediately after rejection, so it leaves preservation of the old FIFO sequence unasserted.
- The zero-capacity/overflow body covers empty zero-capacity push and pop, and arithmetic rejection before backing allocation. It does not force the allocation call itself. The wrapped clear body checks that the two expected element identities were destroyed. Its bitmask cannot show exact-once lifetime, which CBUF-O08 exercises separately.
- The two move bodies call explicit `move`, covering a populated source into U and into populated I, mutex transfer and source initialization after move. The thread-safety bodies cover install, contended lock and ordinary disable.

## Source decisions and fixture needs

- CBUF-H01 and CBUF-H02 track `get_error()` and `get_error_str()` on D respectively. Both currently abort on D. The authoritative contract allows both methods in D. Include both explicit destroy and failed initialization in the final diagnostic matrix once the source is corrected.
- CBUF-H03 tracks U self-move. Current execution checks identity before validating the source, contrary to the lifecycle ordering.
- CBUF-H04 and CBUF-H05 track diagnostic propagation from I and D sources respectively. Explicit move writes success after transferring state, while the lifecycle rules specify source diagnostic propagation.
- CBUF-H06 and CBUF-H07 track `unlock(false)` in U and D respectively. Establish whether the no-op cleanup convention or lifecycle guard applies.
- CBUF-H08 tracks enable with native recursive mutex storage allocation failure. It needs a fixture for the native allocation after wrapper allocation.
- CBUF-H09 tracks busy disable. The implementation detaches the wrapper and deletes it even when its destroy reports busy. Define safe lock ownership and retry before running that regression.
- CBUF-H10 tracks explicit move when old destination cleanup returns busy. Establish safe cleanup and source preservation first.
- CBUF-H11 tracks public lock with null acquire output and a live mutex. The implementation can acquire without a returned ownership flag. Settle the null-output contract first.
- CBUF-H12, CBUF-H13 and CBUF-H14 track throwing lvalue push copy, rvalue push move, and pop-result assignment respectively. Element transfers occur with the recursive mutex held. Decide supported throwing-element semantics and safe cleanup before writing regressions for these distinct sites.

This adds 70 independent cases (46 lifecycle and 24 ordinary). TPL-L15 maps to the lifecycle guard, move and recovery cases. TPL-O04 maps to existing wrap evidence, exact allocation failure, full-buffer preservation and the separate throwing-element decision. Fixed-capacity push itself does not allocate backing storage. The 14 CBUF-H issues are excluded from the accepted total.
