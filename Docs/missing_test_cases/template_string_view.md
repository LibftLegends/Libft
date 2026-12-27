# Template string view lifecycle and subview boundaries

[Template string view draft registrations](template_string_view_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 28 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_string_view-28) lists their IDs and registrations and supersedes their original missing labels below.

Source evidence comes from [string_view.hpp](../../Modules/Template/string_view.hpp) and the [Template README](../../Modules/Template/README.md). The Test tree has a single direct file, [test_string_view.cpp](../../Test/Test/test_string_view.cpp). It asserts basic construction, nonempty substring and out-of-range results, signed comparison after binary prefixes, moving a synchronized source into a fresh receiver, replacing an initialized receiver, and explicitly reinitializing moved-from source views. Same-thread compare bodies and two threads comparing the same argument order do not establish lock ordering for reversed pairs.

Each new ID denotes one registration. U is default constructed, I is initialized and D follows checked explicit destruction. All valid views borrow from real live arrays. Use test-build inspection for exact private-state assertions, keeping release visibility. Attach a valid synchronized view before arming `pt_recursive_mutex_lock_override_error_code`. Restore it before cleanup and read diagnostics before other public operations reset the TLS error.

## Lifecycle abort guards

Use the existing checked abort fixture with real constructed objects and valid arguments. Where an argument is separately invalid, make the receiver valid. Check method context when available.

| U case | D case | Invalid receiver call |
| --- | --- | --- |
| TV-G01-U | TV-G01-D | `data()` aborts |
| TV-G02-U | TV-G02-D | `size()` aborts |
| TV-G03-U | TV-G03-D | `empty()` aborts |
| TV-G04-U | TV-G04-D | `operator[](0)` aborts |
| TV-G05-U | TV-G05-D | `compare(I argument)` aborts |
| TV-G06-U | TV-G06-D | `substr(position, count, I output)` aborts |
| TV-G07-U | TV-G07-D | `substr(position, I output)` aborts |
| TV-G08-U | TV-G08-D | `enable_thread_safety()` aborts |
| TV-G09-U | TV-G09-D | `is_thread_safe()` aborts |
| TV-G10-U | TV-G10-D | `lock(&acquired)` aborts |

| Case | Invalid outcome |
| --- | --- |
| TV-G11-U | get_error on U aborts. |
| TV-G12-U | get_error_str on U aborts. |
| TV-G13-U | Compare with a valid receiver and U argument aborts at the other-operand guard. |
| TV-G13-D | Compare with a valid receiver and D argument aborts at the other-operand guard. |
| TV-G14-U | Counted subview from I into U output aborts. |
| TV-G14-D | Counted subview from I into D output aborts. |
| TV-G15-U | Two-argument subview from I into U output aborts. |
| TV-G15-D | Two-argument subview from I into D output aborts. |

## View lifecycle, move and mutex ownership

| Case | Action | Expected outcome |
| --- | --- | --- |
| TV-L01 | Initialize from null C-string pointer | Succeeds as an empty I view with null data. |
| TV-L02 | Initialize counted null zero | Succeeds as I with null data and length zero. |
| TV-L03 | Initialize counted nonnull zero | Succeeds as I with original borrowed pointer and length zero. |
| TV-L04 | Initialize from char string | Explicit overload borrows the exact pointer and computes its length. |
| TV-L05 | Initialize from non-char string | Use a real terminated wchar_t buffer and verify length and borrowed pointer in the non-char path. |
| TV-L06 | Initialize counted binary view | Explicit overload borrows the exact bounded span and retains length across an embedded zero. |
| TV-L07 | Duplicate plain initialize | The plain method on I aborts at its own guard. |
| TV-L08 | Duplicate C-string initialize | The one-argument method on I aborts at its own guard. |
| TV-L09 | Duplicate counted initialize | The counted method on I aborts at its own guard. |
| TV-L10 | Destroy U | Returns success and preserves U. Use test-build state visibility. |
| TV-L11 | Destroy D again | Returns success and preserves D. |
| TV-L12 | Destroy I holding an optional mutex | Releases the owned mutex, clears pointer and length and enters D while live backing data is unchanged. |
| TV-L13 | Destructor releases optional mutex | Using test-only field visibility and a CMA controller, observe release of the exact owned outer mutex when I goes out of scope. Native backing release requires separate evidence. |
| TV-L14 | Reinitialize D | After explicit destroy, initialize with a different live buffer and verify the new pointer and length. |
| TV-L15 | Move counted empty I into U | Transfers the null/zero view without losing I and moves source to D. |
| TV-L16 | Move I into D | Transfers live data pointer and length and leaves source D. |
| TV-L17 | Move D into U | Propagates D and leaves no data or optional mutex. |
| TV-L18 | Move D over I | Destroys the old receiver's mutex and replaces its state with D. |
| TV-L19 | Move D into D | Preserves D on both views. |
| TV-L20 | Self-move I | Preserves exact pointer, length and optional recursive mutex. |
| TV-L21 | Self-move D | Success leaves D unchanged. |
| TV-L22 | Move distinct U source into U | Aborts at the source guard. |
| TV-L23 | Move distinct U source into I | Aborts before destroying the receiver. |
| TV-L24 | Move distinct U source into D | Aborts at the source guard. |
| TV-L25 | Repeated enable while I | Returns success and preserves original mutex pointer. |
| TV-L26 | Direct disable while I with a mutex | Returns success, releases owned mutex and retains view pointer and length. |
| TV-L27 | Disable repeatedly while I | Success leaves the mutex absent. |
| TV-L28 | Enable with outer mutex allocation denied | Use a cap that denies the exact outer pt_recursive_mutex request. Confirm FT_ERR_NO_MEMORY with no published mutex and successful retry. |
| TV-L29 | Enable with nested native allocation denied | Use the one-shot native recursive allocation flag and confirm it is consumed, the outer candidate is gone and retry succeeds. |

## Subviews, proxies and locking

| Case | Action | Expected outcome |
| --- | --- | --- |
| TV-O01 | Explicit zero-count subview within storage | Success produces an empty view borrowing the expected element address. |
| TV-O02 | Explicit empty subview at end | Use nonnull, valid backing storage and position equal to length. Success publishes its one-past-end pointer with zero length. |
| TV-O03 | Counted subview with a large finite count | Use an in-range nonzero position and npos minus one as count. Success clips to remaining length without adding position and count. |
| TV-O04 | Count npos | A valid nonzero position returns the full remaining suffix. |
| TV-O05 | Two-argument subview | The distinct overload returns the full suffix and exact borrowed pointer. |
| TV-O06 | Position one beyond end | Returns FT_ERR_INVALID_ARGUMENT and leaves a previously populated output unchanged. |
| TV-O07 | Maximum position | Returns FT_ERR_INVALID_ARGUMENT before subtraction and preserves output. |
| TV-O08 | Subview to same owner | With the view backed by a live array, shrinking into itself preserves the new subrange and existing mutex. |
| TV-O09 | Successful index access proxy | Returns exact selected character and FT_ERR_SUCCESS on the proxy. |
| TV-O10 | Index equal to size | Returns zero-valued proxy and FT_ERR_INVALID_ARGUMENT without accessing an element. |
| TV-O11 | Index into empty valid bounded view | Returns zero-valued proxy and its FT_ERR_INVALID_ARGUMENT. |
| TV-O12 | Empty and nonempty comparison | With valid nonnull backing for both, the empty view sorts before the nonempty view. |
| TV-O13 | Nonempty then empty comparison | With valid backing for both, the nonempty view sorts after the empty view. |
| TV-O14 | Non-char comparison uses element order | Compare two wchar_t arrays with a common prefix and differing final element. Verify the sign selected by the scalar path. |
| TV-O15 | Self-comparison with safety enabled | Returns equality and preserves a caller-owned recursive acquisition. |
| TV-O16 | Data lock error | On a live thread-safe view returns null and records injected status. |
| TV-O17 | Size lock error | On a live nonempty thread-safe view returns zero and records injected status. |
| TV-O18 | Empty lock error | On a live nonempty thread-safe view returns true and records injected status. |
| TV-O19 | Index lock error | Valid in-range index returns a zero proxy with the injected status. |
| TV-O20 | Compare receiver-side lock failure | Enable safety on receiver only. Returns the injected status before comparing data. |
| TV-O21 | Compare argument-side lock failure | Enable safety on the argument only. Receiver bypasses its nullable mutex and the hook targets the other lock. |
| TV-O22 | Counted subview receiver-lock failure | Returns the injected status and leaves a separate populated output unchanged. |
| TV-O23 | Two-argument subview receiver-lock failure | Delegates the error intact and leaves the output unchanged. |
| TV-O24 | Public lock without mutex | Returns success and clears a true acquired sentinel. |
| TV-O25 | Public lock with injected error | Returns the injected status and clears a true acquired sentinel without claiming ownership. |
| TV-O26 | Unlock false while caller owns acquisition | No ownership is released and normal cleanup releases the original acquisition. |
| TV-O27 | get_error_str after known bad index | Returns the text for FT_ERR_INVALID_ARGUMENT before an ordinary accessor can reset the TLS diagnostic. |

## Source and fixture prerequisites

| Pending case | Independent behavior to verify after the contract or implementation is resolved |
| --- | --- |
| TV-X01 | Reject a null pointer with positive length in counted initialize and establish the documented failed state. The current implementation accepts the pair. |
| TV-X02 | Apply the same pointer/count validation to the counted convenience constructor with a defined observable result. |
| TV-X03 | Constructing a subview of a null/zero empty view keeps empty-state semantics with no pointer arithmetic on null. |
| TV-X04 | Self-move of U reaches the required source-state guard before self handling. |
| TV-X05 | Define and test numeric error query behavior on D. Current implementation aborts and the shared contract permits queries. |
| TV-X06 | Define and test text error query behavior on D. |
| TV-X07 | Reconcile disable on U with the guard policy. |
| TV-X08 | Reconcile disable on D with the guard policy. |
| TV-X09 | Reconcile unlock on U with the guard policy. |
| TV-X10 | Reconcile unlock on D with the guard policy. |
| TV-X11 | For two synchronized views, reversed comparison uses consistent lock ordering and completes. First resolve locking order and then add bounded, controlled concurrency coverage. |
| TV-X12 | Independently inject failure of the second actual compare acquisition and confirm the first is released. The current constant override cannot reach that stage after a successful actual lock. |
| TV-X13 | Resolve whether the output view is protected during a subview assignment. The current implementation locks the input only. |
| TV-X14 | An injected failure releasing the old destination during move leaves the source intact. No deterministic teardown seam is established. |

**TV-S01.** Strengthen the existing out-of-range substring body by replacing its unchecked heap allocation with a real local backing array and replacing the duplicate empty assertion with preservation of a previously populated output. Keep its beyond-end offset distinct from TV-O06's exact one-beyond boundary.

## Historical disposition and count

TPL-L32 is replaced by the explicit ownership and null/zero cases and the separately recorded positive-count null contract question. TPL-O12 is replaced by the explicit empty, clipped-count and beyond-end subview cases. The method clips an oversized count before calculating the output range. The old expectation of a rejection triggered by offset-plus-count arithmetic is superseded by the actual bounded behavior.

84 new missing cases (57 lifecycle and 27 ordinary). Two historical parents are replaced and one existing registration needs stronger evidence. Fourteen separate source/fixture cases do not add to the accepted totals.
