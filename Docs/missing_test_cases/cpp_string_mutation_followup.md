# ft_string mutation failure and publication

[CPP_class string mutation results draft registrations](cpp_class_string_mutation_results_drafts.md) are awaiting compilation and execution. The original audit follows.

The [mutation implementation](../../Modules/CPP_class/cpp_class_string_methods.cpp) was compared with the [assignment tests](../../Test/Test/test_cpp_class_string_assignment.cpp), [mutex outcomes](../../Test/Test/test_cpp_class_string_mutex_failure_paths.cpp), and [allocation failures](../../Test/Test/test_cpp_class_string_allocation_failure_paths.cpp). Existing CSI, CSA and CSZ IDs cover constructor and aliasing cases. The new rows use a single mutation and verify return status, stored diagnostic, and owner state as appropriate.

For allocation failures, adopt or allocate the original string with the controller active so growth reaches the correct backend. Capture count and live slots before teardown. With a null previous pointer the current controller first enters its reallocation callback and then delegates to its ordinary callback. With real tracked storage, reallocation enters the reallocation callback only. For pair mutations, record lock order and use a selected-mutex or fail-on-second-acquisition seam when required. An always-fail hook can only verify failure of the first real acquisition.

| ID | Single operation and fixture | Required observation |
|---|---|---|
| CSM-01 | Append one character to an initialized empty owner and fail the ordinary backend allocation after null reallocation. | `FT_ERR_NO_MEMORY` and matching diagnostic, one reallocation callback and one ordinary allocation attempt requesting three bytes, no live slots, and initialized empty value. Retry adds the character. |
| CSM-02 | Append one character to a tracked capacity-six owner holding six bytes and fail reallocation. | One resize request of 13 bytes, unchanged storage, length, capacity, bytes and terminator, plus no-memory status. |
| CSM-03 | Append a nonnull pointer with counted length zero to a live string carrying a recorded error. | Success clears the error, with unchanged payload and no allocation. |
| CSM-04 | Append a typed null pointer with positive counted length to a live string. | Invalid argument is returned and stored. The value stays unchanged and no allocator is reached. The currently covered null call uses the uncounted overload. |
| CSM-05 | Append a live string to another with both mutexes enabled and reject the first acquisition in address order. | Exact injected status, unchanged objects and no allocation. Record the first mutex address using the same address ordering as the implementation. |
| CSM-06 | Append a live string to another with both mutexes enabled and reject the second acquisition. | First acquisition is observed and then released, no bytes change, no allocator is called, and the injected status is published. Verify each mutex can be acquired after restoring the seam. |
| CSM-07 | Assign a fill of length zero to an initialized owner with no backing storage and reject the ordinary allocation. | Exactly one ordinary one-byte request and no reallocation, no-memory status and no live backing block. The owner remains initialized and empty. |
| CSM-08 | Assign three NUL bytes to a populated string with enough existing capacity. | Preserve storage identity, store length three and a separate terminator, clear any prior diagnostic, and attempt no allocation. |
| CSM-09 | Assign a null source with positive counted length. | Return and store invalid argument and preserve the original value. |
| CSM-10 | Assign a nonnull zero-length span to a populated owner, using the counted pointer overload. | Preserve the allocation and capacity, publish zero length and a terminator. The existing empty-source test calls the distinct string overload. |
| CSM-11 | Use `assign(const ft_string&)` with a source longer than the receiver's tracked backing capacity and a nonempty receiver, rejecting the receiver's backing reallocation. | Return and store no memory and retain both values. Verify one reallocation of source length plus one and no earlier unrelated allocation. |
| CSM-12 | Use `assign(const ft_string&)` with two enabled mutexes and fail the second acquisition. | First lock is released, both payloads and owners are unchanged, and the exact error is stored. |
| CSM-13 | Call `clear()` on a populated owner with a prior non-success diagnostic. | Success clears the diagnostic, retains the buffer/capacity, and publishes length zero and the terminator. Current direct implementation leaves the prior diagnostic intact. |
| CSM-14 | Call `clear()` on a live owner with a mutex and reject its acquisition. | Return and store the injected error, retaining the original bytes and owner. The current implementation returns the lock error without storing it. |
| CSM-15 | Erase one byte at `index == size()` on a live owner. | Out-of-range status, matching diagnostic, and unchanged payload. The current erase body covers trimming past the end from a valid index. |
| CSM-16 | Erase two middle bytes at index two of `"abcdef"`. | Publish `"abef"`, length four, unchanged backing pointer, and terminating zero. |
| CSM-17 | Erase zero bytes at a valid interior index while holding a prior error. | Success clears the stored error and does not change content or storage. |
| CSM-18 | Erase one valid byte while injecting the receiver's first mutex acquisition failure. | Exact error and no payload or allocator change. |
| CSM-19 | Grow `resize_length` past a tracked owner's capacity and reject the backing reallocation. | Preserve bytes, capacity, pointer, length and terminator, and publish no memory. The existing oversized scalar case returns before allocation. |
| CSM-20 | Use `resize_length` on a live owner and reject its mutex acquisition. | Exact lock status is returned and stored, with no payload or allocator change. |
| CSM-21 | Call `push_back` with a character on a tracked owner that must grow, rejecting reallocation. | Return and store no memory and retain the original value. Verify one real reallocation attempt through this public delegation path. |
| CSM-22 | Call `append(char)` on an enabled receiver and fail its first mutex acquisition. | Publish the exact error and retain the original value and storage without an allocation. |
| CSM-23 | Call counted `append(const char*, ft_size_t)` with a valid nonempty span and fail the receiver lock. | The guard succeeds before the attempted mutex call. Verify the exact error and unchanged owner. |
| CSM-24 | Call fill `assign(3, 'x')` with an enabled receiver and fail its lock. | Exact stored and returned error, and unchanged content and capacity. |
| CSM-25 | Call counted `assign("abc", 3)` with an enabled receiver and fail its lock. | Exact stored and returned error, and unchanged content and capacity. |
| CSM-26 | Use `assign(const ft_string&)` with two live enabled values and fail the first acquisition. | The only attempted native lock is the first in address order. Preserve both strings and publish the exact error. |

Tighten `test_cpp_class_string_failure_paths_keep_object_usable`: capture the error immediately after the uncounted null append, before the successful retry can overwrite it. The direct return check exists, but the callable diagnostic contract requires the same result in `get_error()`. The current null branch bypasses `set_error()`.

**26 ordinary cases and one existing-body correction.**
