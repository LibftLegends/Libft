# Vector lifecycle and element construction follow-up

[Template vector draft registrations](template_vector_drafts.md) are awaiting compilation and execution. The original audit follows.

This review accepts 14 individual tests (six lifecycle, eight ordinary) and one existing-body correction. No historical parent is retired in this pass. The [vector ledger](template_vector.md) owns existing VEC identifiers, including the seven admitted here. The [previous failure-site review](vector_remaining.md) describes the other accepted injections.

## Lifecycle cases

| ID | Setup and expected outcome |
|---|---|
| VEC-009 | Use a constructed, uninitialized source and a fresh destination. Copy initialization must abort through the source-state guard. The guard is currently missing. |
| VEC-010 | Copy-initialize a fresh destination from a distinct source explicitly destroyed after being populated. Verify DESTROYED propagation. The current path instead returns an initialized empty vector. |
| VEC-031 | Replace a populated destination from a distinct staged inline vector with the nonthrowing relocation callback. Verify the callback transfers the staged values, the source becomes empty and initialized, and both vectors retain their own mutexes. |
| VEC-032 | Call the rvalue replacement overload with an initialized vector as both operands. Verify success, preserved contents and no relocation callbacks. |
| VF-L01 | Replace a populated destination from a staged heap-backed vector with both owners initialized and their mutexes enabled. Verify the original staged buffer transfers, the source returns to empty inline storage, the destination's prior heap buffer is released, and neither mutex transfers. This path does not invoke relocation. |
| VF-L02 | Let an initialized heap-backed vector of tracked elements go out of scope without an explicit destroy. Verify the destructor releases the live elements and restores the tracked CMA allocation baseline before any fixture sweep. |

## Ordinary cases

| ID | Setup and expected outcome |
|---|---|
| VEC-078 | During reserve, allow one relocation construction in the new block, then return a distinct error from the second. Use an element with deleted copy/move constructors and a fallible `initialize(const T&)` that reads its source. Verify the returned diagnostic, original values and capacity, and disposal of both the partial element construction and replacement allocation. |
| VEC-080 | Resize a nonempty vector with an external fill object. Allow buffer allocation and relocation to succeed. Let one suffix element initialize, then fail the next. Verify the exact diagnostic, original prefix and size, and cleanup of the partial suffix. Capacity need not roll back. |
| VEC-082 | Insert into a populated vector with spare capacity. Return a failure from the second shifted-element initialization after confirming the first succeeded. Use an element lifetime tracker to verify that the vector still has exactly the original live slots, with no live extra slot. This requires source correction. |
| VF-O01 | Grow a heap-backed scalar vector with `resize()` and a fill value from the same vector. Verify the suffix holds the original fill value and the prefix is preserved. |
| VF-O02 | Grow a heap-backed vector of lifecycle elements with `resize()` and a fill element from the same vector. Verify the suffix contains initialized copies of the original value and the prefix remains intact. |
| VF-O03 | Shrink a vector of tracked elements to a nonzero size. Verify only the removed suffix is destroyed and prefix elements remain live and in order. |
| VF-O04 | Pop an empty initialized vector. Verify success, zero size and unchanged capacity. |
| VF-O05 | Copy-initialize a fresh destination from a heap-backed source. Fail the destination block allocation with a one-shot CMA hook armed after populating the source. Verify the allocation attempt, NO_MEMORY, destroyed destination and unchanged source capacity and values. |

## Evidence and implementation follow-up

- The registered resize test named `test_template_vector_resize_initialise_failure_sets_instance_error` caps allocation before calling `resize(1024)` on an empty vector. It reaches the vector-buffer failure before any element's `initialize()` runs. Its name needs to identify the allocation site. The nonempty buffer failure VEC-079 and the suffix construction failure VEC-080 have their own cases.
- Count VEC-011 as a correction to `test_ft_vector_preserves_element_copy_errors_after_unlock`. Capture the DESTROYED state after the failed initialization and reinitialize before success-path retry. The current assertion calls `size()` immediately, which assumes a live vector. VEC-020 already tracks the separate move postcondition in that body.
- `resize()` grows storage before consuming the fill reference. Other vector operations already rebase aliases across growth. VF-O01 and VF-O02 cover the scalar and lifecycle element outcomes expected at this public entry point.
- `insert()` can destroy an original element after a successful shift, then return on a later construction failure without restoring slot lifetimes. Before running VEC-082, fix the cleanup path or use a fixture that accounts for slot lifetime without relying on the vector destructor to walk inconsistent slots. VEC-083 stays provisional pending the intended postcondition for failure in final inserted-value construction.
- For any injected element error, begin with a successful setup and record that the intended stage was reached. Give the fixture's failure a distinct error value and capture it before any query changes the vector's shared diagnostic. For VF-O05, identify the requested size or allocation attempt from the controller and restore it before assertions.
- The legacy resize and clear functions in `test_template.cpp` have no registration or caller in the test tree. Registered string growth and relocation cases exercise successful push and insert, while registered scalar erase already covers invalid `erase_at(size())`, so no duplicate is added for that outcome.
- `release_at()` is protected and used through RNG's deck API. Finish caller-level verification with the RNG review. Missing vector guards, constructor setup mismatch, and second-lock injection limitations remain recorded in the existing ledgers.
