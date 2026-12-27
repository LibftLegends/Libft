# ft_string initialization and ownership follow-up

[CPP_class string ownership draft registrations](cpp_class_string_ownership_drafts.md) are awaiting compilation and execution. The original audit follows.

The [constructor implementation](../../Modules/CPP_class/cpp_class_string_constructors.cpp) and [ownership helpers](../../Modules/CPP_class/cpp_class_string_methods.cpp) were compared with the [existing lifecycle bodies](../../Test/Test/test_cpp_class_string_lifecycle_abort.cpp), the [copy/move matrix](cpp_string_lifecycle.md), and the [boundary inventory](cpp_string_boundary_failures.md). These rows exclude existing copy/move and C-string allocation-failure IDs.

## Initialization, teardown and mutex ownership

| ID | Single operation or transition | Required observation |
|---|---|---|
| CSW-01 | Fill-initialize a default-constructed owner with count zero. | Initialized empty result with a one-byte allocated terminator and success. This overload calls fill assignment even for zero length. |
| CSW-02 | Fill-initialize a default owner with count zero and fail the one-byte ordinary allocation. | Return and store no memory, destroyed receiver and zero live backing slots. Retry after consuming the failure. |
| CSW-03 | Fill-initialize a default owner with count three and fail its backing allocation. | Initial capacity 16 requests 17 bytes. Observe one reallocation callback on null storage and one ordinary allocation attempt, no remaining live blocks and destroyed receiver. |
| CSW-04 | Fill-initialize a destroyed receiver with three ordinary characters. | Initialize successfully and publish all characters and the terminator. |
| CSW-05 | Fill-initialize an already initialized receiver. | A real live receiver reaches the lifecycle abort helper. Keep separate from the existing parameterless repeated-initialize test. |
| CSW-06 | C-string initialize an already initialized receiver. | Lifecycle abort before modifying data. The existing parameterless body does not invoke this overload. |
| CSW-07 | Call parameterless initialize on a destroyed receiver whose previous value had storage. | Success and an initialized empty receiver, no stale block, no new allocation and success diagnostic. |
| CSW-08 | Create an owner through `ft_string::from_error(FT_ERR_NOT_FOUND)`. | One allocation of `sizeof(ft_string)`, initialized empty object with the supplied diagnostic, and explicit release of the returned owner. |
| CSW-09 | Fail the owner allocation in `ft_string::from_error`. | Return null after one ordinary wrapper allocation attempt and leave no live slots. No receiver exists to query. |
| CSW-10 | Enable thread safety and fail allocation of `pt_recursive_mutex`. | Return and store no memory, no mutex published, and unchanged usable string. One failed ordinary wrapper allocation. |
| CSW-11 | Enable thread safety, allowing the outer wrapper and failing the native backing hook. | Verify `pt_recursive_mutex_fail_native_allocation_for_test` was consumed. The wrapper is released before controller cleanup, the string is unchanged, and enable can be retried. |
| CSW-12 | Enable thread safety again on an already enabled object. | Success with the same mutex identity, zero new allocation attempts, and intact contents. |
| CSW-13 | Disable thread safety on an initialized object that has no mutex. | Success, no allocation or release, unchanged value, and an initialized receiver. |
| CSW-14 | Call enable thread safety on an initialized-then-destroyed owner. | Lifecycle abort. The existing direct test uses a default-constructed receiver. |
| CSW-15 | Call disable thread safety on an initialized-then-destroyed owner. | Lifecycle abort. The existing direct test uses a default-constructed receiver. |
| CSW-16 | Let a live string with storage and an enabled mutex leave its C++ scope. | The ordinary destructor releases the backing block and outer mutex wrapper. Compare tracked live slots before construction and after scope exit. |
| CSW-17 | Destroy a live string with an enabled mutex whose teardown reports an injected error. | Return and store the first teardown error, release the data and mutex wrapper, reset length/capacity, and end destroyed. |
| CSW-18 | Explicitly disable the mutex on a live string whose teardown reports an injected error. | Return and store the error, clear the mutex, preserve the string allocation and bytes, and keep the receiver initialized. |

For CSW-17 and CSW-18 use a scoped test seam that completes native teardown and then reports the chosen error once. This verifies error propagation and wrapper cleanup without destroying a genuinely locked native mutex. Use the existing native-allocation hook only for CSW-11. It cannot fail the earlier outer wrapper allocation.

## Existing owned-buffer transfer API

All incoming buffers in these cases come from CMA with an actual terminator and stay under the observer until transferred or explicitly freed. Use a valid nonnull out-pointer sentinel when checking the displacement contract. The existing alias-growth test invokes adoption as setup and does not check the ownership transitions below.

| ID | Single handoff operation | Required observation |
|---|---|---|
| CSW-19 | Adopt into a default-constructed destination. | Initialize the destination, adopt the exact pointer without copying, and let destroy release the handed-off allocation. |
| CSW-20 | Adopt into a destroyed destination. | Reinitialize and adopt the exact pointer, with no prior owner to release. |
| CSW-21 | Adopt into an initialized destination without a previous-buffer output. | Replace the exact owned pointer and release the previous allocation during the call. |
| CSW-22 | Adopt into an initialized destination with a previous-buffer output. | Adopt the new pointer and transfer the previous pointer to the caller. Both remain live until each owner releases its allocation. |
| CSW-23 | Pass the same already adopted buffer with a previous-buffer output. | Success, the output receives null and the existing owned allocation remains live exactly once. |
| CSW-24 | Pass the same already adopted buffer without a previous-buffer output. | Success, no deallocation, and one live buffer. Treat it as owned by the destination after the call. |
| CSW-25 | Provide null as the incoming buffer to an initialized destination. | Invalid argument, original value and storage unchanged and displacement output unchanged. |
| CSW-26 | Provide a real CMA buffer to an enabled destination and inject its lock failure. | Exact returned lock error, original destination retained, displacement output unchanged, and incoming buffer remains the caller's responsibility. |
| CSW-27 | Provide an ordinary allocated buffer and an input length equal to the explicit rejected limit. | The documented preflight rejects the scalar length before touching either buffer. Check no mutation, no ownership transfer, and unchanged displacement output. |

## Existing fixture corrections

The four existing copy/move uninitialized-source abort bodies fabricate `ft_string` from zeroed byte storage. Replace these four source fixtures with a real, default-constructed string. In each body, ensure the destination state is appropriate, then use the Windows child abort harness and assert the source-method diagnostic. Do not count these as four new registration gaps.

**27 lifecycle or ownership cases and four existing-body corrections.**
