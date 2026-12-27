# Callable wrapper test inventory

[Template function draft registrations](template_function_drafts.md) are awaiting compilation and execution. The original audit follows.

Reviewed `Modules/Template/function.hpp`, the callable-wrapper exemption in `AGENTS.md`, the dedicated test bodies and allocation failure references in the registered consumer tests. `ft_function` has callable value semantics, so the accepted cases are ordinary cases. The wrapper has no explicit initialize/destroy protocol, diagnostics or thread-safety controls.

## Allocation and callable lifetime

| ID | Isolated operation and expected result |
|---|---|
| FN-O01 | Fail the callable wrapper's storage allocation during construction from a copyable lvalue. The result is empty, the original callable remains valid, and no new allocation survives. |
| FN-O02 | Fail cloning a populated wrapper in the copy constructor. The result is empty and the source remains callable. |
| FN-O03 | Fail cloning a populated source in copy assignment into an empty destination. The destination remains empty and the source remains callable. |
| FN-O04 | On failed copy assignment into a populated destination, the source remains callable and the operation leaks no allocation. Old destination policy is tracked separately in FN-H01. |
| FN-O05 | Throw from the callable's move into wrapper storage, after successful allocation. Verify the exception reaches the caller and the allocation is released. |
| FN-O06 | Throw from the callable's clone copy constructor while copy-constructing a wrapper. Verify the clone allocation is freed and the source remains callable. |
| FN-O07 | Throw from the clone copy constructor during copy assignment into a populated destination. Verify the destination retains its old callable because clone throws before replacement. |
| FN-O08 | Successful copy assignment into a populated destination destroys its previous stored callable exactly once. |
| FN-O09 | Successful move assignment into a populated destination destroys its previous stored callable exactly once. |
| FN-O10 | Successful move construction transfers the existing callable without allocating or moving the stored callable object. |
| FN-O11 | Successful move assignment transfers the existing callable without allocating or moving the stored callable object. |
| FN-O12 | Destruction of a populated wrapper destroys the stored callable exactly once. Distinguish it from the constructor parameter. |

For FN-O01–04, use a copyable, nonthrowing callable with class-local `nothrow` allocator hooks and a one-shot failure counter, or use the CMA observer after confirming the test binary links the global overrides. Seed sources and destinations before arming the failure. Record one intended attempt, no callable storage construction after null allocation, and no surviving auxiliary allocation. For FN-O05–07, count one successful allocation and one matching deallocation after the injected callable exception. Build arguments before arming counters. FN-O05 should pass a prvalue or otherwise prove the throw comes from movement into allocated storage, rather than creation of the by-value constructor parameter. Snapshot ownership outcomes after restoring the hooks. For the move transfer cases, observe allocation and copy/move counters without invoking the callable or allocating test objects inside the observation window.

## Empty, assignment and dispatch

| ID | Isolated operation and expected result |
|---|---|
| FN-O13 | Copy construction from an empty wrapper yields an empty wrapper without a clone allocation. |
| FN-O14 | Move construction from an empty wrapper yields an empty wrapper and keeps the source empty. |
| FN-O15 | Copy assignment from an empty wrapper clears the populated destination and destroys its old callable once. |
| FN-O16 | Move assignment from an empty wrapper clears the populated destination and destroys its old callable once. |
| FN-O17 | Populated self-copy assignment preserves callable state without cloning. |
| FN-O18 | Populated self-move assignment preserves callable state without destroying the stored callable. |
| FN-O19 | Calling an empty void wrapper returns normally. |
| FN-O20 | Calling an empty wrapper with a default-constructible non-scalar return yields its default-constructed value. |
| FN-O21 | Calling a populated void wrapper invokes a visible side effect once. |
| FN-O22 | A non-const lvalue reference parameter lets the target update the original argument. |
| FN-O23 | With a const lvalue reference signature, the target sees the exact original object's address. |
| FN-O24 | A target exception propagates from invocation and the wrapper can be called again. |
| FN-O25 | A const wrapper can invoke a stored mutable callable and that callable's state persists to the next invocation. |

## Existing evidence

- The registered basic cases cover empty scalar return, truthiness, direct lambda invocation, absence of an extra non-scalar parameter copy into dispatch, and forwarding an explicit rvalue-reference parameter. The thread-safety-named file exercises direct invocation through a free-function pointer and default-empty invocation. It does not exercise synchronization.
- The copy bodies establish that each wrapper's callable state is cloned independently. The move body checks that the moved-from wrapper is empty and the destination carries existing callable state. It moves into an empty destination, so it does not prove old-callable destruction.
- The consumer allocation tests validate their enclosing objects and operations. They do not establish which exact wrapper allocation was attempted or settle the wrapper-specific postconditions above.

## Source decisions

- FN-H01 tracks whether failed copy assignment from a populated source should retain the old destination. The null-allocation path currently clears it while the throwing clone path retains it. Decide the intended postcondition before writing the regression.
- FN-H02 tracks typed null callable pointers. The wrapper allocates a holder for the pointer and truthiness checks the holder. Decide whether construction should yield an empty wrapper before adding the truthiness regression.
- FN-H03 tracks reference returns. The implementation instantiates a default-return expression for the empty branch. Establish whether reference-return signatures are supported and define the empty-call behavior before adding compilation and runtime coverage.
- FN-H04 tracks move-only by-value arguments. Dispatch transports non-scalar value parameters as lvalues to the stored callable, while explicit rvalue references are covered. Define the by-value forwarding contract before adding a compilation regression.
- FN-H05 tracks move-only stored callables. Installation instantiates a copy-based clone function for the stored type. Decide whether the owning wrapper intentionally requires a copyable target and test the corresponding compile-time contract.

This adds 25 ordinary cases and separately records five source decisions. Historical TPL-L35 was provisional. The counted cases resolve its allocation, copy, move and empty-call scope without subtracting a historical missing entry.
