# `ft_string` accessor, lookup, comparison, and proxy follow-up

[CPP_class string accessors draft registrations](cpp_class_string_accessors_drafts.md) are awaiting compilation and execution. The original audit follows.

This inventory covers query/accessor and proxy/operator overloads in `cpp_class_string_methods.cpp`. Each row is one independent `FT_TEST` fixture. It excludes lifecycle construction/destruction, thread-safety setup/teardown, mutations, `operator+=`, and non-proxy assignment. Existing coverage was checked in the focused `test_cpp_class_string*.cpp` files; no tests/builds were run.

| ID | Exact fixture and oracle | Evidence / status |
|---|---|---|
| SA-01 | Initialize `abc`; call `at(1)`. | Points to the owned byte `'b'`. Verify success diagnostic independently from out-of-range results. |
| SA-02 | Parameterless initialize and call `c_str()`. | Return an empty terminated C string even before backing storage exists. |
| SA-03 | Initialize `"abc"`; assert `data()` returns the same pointer as `_data`, and its bytes are `"abc"`. | **UNCOVERED** — focused tests use `c_str`; none exercise the mutable `data()` overload directly. |
| SA-04 | Initialize an empty string; assert `back()` returns `'\0'`. | **UNCOVERED** — empty branch exists; no focused test calls `back()`. |
| SA-05 | Initialize `"abc"`; assert `back()` returns `'c'`. | **UNCOVERED** — nonempty branch exists; no focused test calls `back()`. |
| SA-06 | Initialize `"abc"`; assert `find(static_cast<const char *>(ft_nullptr)) == ft_string::npos`. | **UNCOVERED** — the C-string overload has a null guard; existing `find` coverage uses nonnull needles. |
| SA-07 | Initialize `"abc"`; assert `find("z") == ft_string::npos`. | **UNCOVERED** — existing find assertions cover a present byte, empty needle, and string-needle miss, but not the C-string miss branch. |
| SA-08 | Initialize `"abc"`; call `substr(4, ft_string::npos)` and assert a nonnull, initialized empty result with size zero; destroy and delete it. | **UNCOVERED** — `index > _length` returns the freshly initialized empty allocation. Existing substring test covers allocation failure only. |
| SA-09 | Initialize `"abc"`; call `substr(3, ft_string::npos)` and assert a nonnull initialized empty result; destroy and delete it. | **UNCOVERED** — `index == _length` follows the range-valid path with zero available bytes, distinct from SA-08's out-of-range path. |
| SA-10 | Initialize `"abc"`; call `substr(1, 1)` and assert returned bytes `"b"`, length one, then destroy and delete. | **UNCOVERED** — no focused success test exercises substring copying and ownership cleanup. |
| SA-11 | Initialize a source with `"abc"`, enable its thread safety, set the recursive-mutex lock override to `FT_ERR_SYS_MUTEX_LOCK_FAILED`, then assert `at(0)` returns null; clear the override before cleanup. | **UNCOVERED** — no focused accessor test injects a lock error for `at`. |
| SA-12 | As in SA-11, assert `size()` returns zero under the lock error, then clear the override before cleanup. | **UNCOVERED** — no focused accessor test injects the `size` lock-error sentinel. |
| SA-13 | Initialize a receiver, enable thread safety, inject `FT_ERR_SYS_MUTEX_LOCK_FAILED`, and assert `c_str()` returns an empty C string; clear override before cleanup. | **UNCOVERED** — no focused test asserts the locked `c_str` sentinel. |
| SA-14 | As in SA-13, assert mutable `data()` returns `ft_nullptr` under the lock error; clear override before cleanup. | **UNCOVERED** — no focused test asserts the mutable `data` lock-error sentinel. |
| SA-15 | Initialize and enable thread safety on two distinct strings; inject `FT_ERR_SYS_MUTEX_LOCK_FAILED`; compare with `==`, assert false and receiver `get_error()` equals the injected code; clear override before cleanup. | **UNCOVERED** — no focused comparison test injects the first ordered-lock failure. |
| SA-16 | Compare two initialized strings with enabled mutexes, and fail the second acquisition using a selected-mutex seam. | Return false with the exact error, verify the first lock was released and preserve both values. |
| SA-17 | Initialize `"abc"`; assert `value == static_cast<const char *>(ft_nullptr)` is false and `get_error()` is `FT_ERR_INVALID_ARGUMENT`. | **UNCOVERED** — source has explicit null handling in `operator==(const char *)`; no focused test checks it. |
| SA-18 | Initialize `"abc"`; assert `value != static_cast<const char *>(ft_nullptr)` is true and the receiver error remains `FT_ERR_INVALID_ARGUMENT`. | **UNCOVERED** — `!=` delegates through equality; no focused test checks null-input diagnostic forwarding. |
| SA-19 | Initialize and enable thread safety on a receiver, set the recursive lock override, call `value == "abc"`, assert false and receiver error equals the injected code; clear override before cleanup. | **UNCOVERED** — no focused test covers the C-string comparator's lock-error result. |
| SA-20 | Compare one initialized receiver with its mutex enabled and one initialized source without a mutex. Reject the sole real lock. | The null first slot is skipped and the callback rejects the real second slot. Verify returned false, exact error and unchanged owners. SA-15 fails the first of two live mutexes. |
| SA-21 | Initialize/destroy a receiver in the abort helper; assert `at(0)` aborts on destroyed state. | **UNCOVERED** — lifecycle abort suite has no destroyed-state query check. |
| SA-22 | As in SA-21, assert `c_str()` aborts on destroyed state. | **UNCOVERED**. |
| SA-23 | As in SA-21, assert mutable `data()` aborts on destroyed state. | **UNCOVERED**. |
| SA-24 | As in SA-21, assert `size()` aborts on destroyed state. | **UNCOVERED**. |
| SA-25 | As in SA-21, assert `back()` aborts on destroyed state. | **UNCOVERED**. |
| SA-26 | As in SA-21, assert `find(const char *)` aborts on destroyed state. | **UNCOVERED**. |
| SA-27 | As in SA-21, assert `substr(0, 1)` aborts on destroyed state. | **UNCOVERED**. |
| SA-28 | As in SA-21, assert `operator[](0)` aborts on destroyed state. | **UNCOVERED**. |
| SA-29 | As in SA-21, assert `operator==(const ft_string &)` aborts on destroyed receiver. | **UNCOVERED**. |
| SA-30 | As in SA-21, assert `operator==(const char *)` aborts on destroyed receiver. | **UNCOVERED**. |
| SA-31 | Use a default uninitialized receiver; assert `at(0)` aborts. | **UNCOVERED**. |
| SA-32 | As in SA-31, assert `c_str()` aborts. | **UNCOVERED**. |
| SA-33 | As in SA-31, assert mutable `data()` aborts. | **UNCOVERED**. |
| SA-34 | As in SA-31, assert `size()` aborts. | **UNCOVERED**. |
| SA-35 | As in SA-31, assert `back()` aborts. | **UNCOVERED**. |
| SA-36 | As in SA-31, assert `find(const char *)` aborts. | **UNCOVERED**. |
| SA-37 | As in SA-31, assert `substr(0, 1)` aborts. | **UNCOVERED**. |
| SA-38 | As in SA-31, assert `operator[](0)` aborts. | **UNCOVERED**. |
| SA-39 | As in SA-31, assert `operator==(const ft_string &)` aborts on uninitialized receiver. | **UNCOVERED**. |
| SA-40 | As in SA-31, assert `operator==(const char *)` aborts on uninitialized receiver. | **UNCOVERED**. |
| SA-41 | Initialize the receiver and compare it using `find(const ft_string &)` with a default uninitialized needle; assert abort. | **UNCOVERED** — this overload guards the needle state separately. |
| SA-42 | Initialize the receiver and compare it using `find(const ft_string &)` with an initialized then destroyed needle; assert abort. | **UNCOVERED** — destroyed source-state guard is independent of the uninitialized-source guard. |
| SA-43 | Initialize the receiver and compare it with a default uninitialized `ft_string` using `operator==(const ft_string &)`, assert abort. | **UNCOVERED** — operand guard has no focused lifecycle test. |
| SA-44 | Initialize the receiver and compare it with an initialized then destroyed `ft_string` using `operator==(const ft_string &)`, assert abort. | **UNCOVERED** — destroyed operand guard is separate. |
| SA-45 | Initialize `abc` and call `at(3)`. | Return null at exactly the logical end. |
| SA-46 | Initialize `abc` and call `at(FT_SYSTEM_SIZE_MAX)`. | Return null from the scalar argument guard before any pointer arithmetic. |
| SA-47 | Parameterless initialize and read the implicit conversion to `const char *`. | Its result is a valid empty C string. |
| SA-48 | Parameterless initialize and call mutable `data()`. | Return null for the absent backing allocation without changing ownership. |
| SA-49 | Call `substr(1, 2)` on `abcd`, allow the owner allocation and reject the backing allocation. | One owner allocation followed by a null reallocation with an ordinary allocation attempt of five bytes. Return null, store no memory on the source, retain its bytes and restore live slots before controller cleanup. |
| SA-50 | Call `substr(1, 2)` with a live enabled source and reject its first lock after allowing the result owner allocation. | Return null, publish the lock error and free the result owner before teardown. Verify the source is unchanged and remains usable. |
| SA-51 | Call `find(const ft_string &)` on a real default receiver with a live needle. | Abort with the method diagnostic. |
| SA-52 | Call `find(const ft_string &)` on a previously destroyed receiver with a live needle. | Abort with the method diagnostic. |
| SA-53 | Call `get_error()` on a real default receiver. | Abort with the method diagnostic. |
| SA-54 | Call `get_error_str()` on a real default receiver. | Abort with the method diagnostic. |
| SA-55 | Call `get_error()` on a destroyed receiver with a known stored error. | Return the diagnostic unchanged. Use the existing test-only setter before the accessor. |
| SA-56 | Call `get_error_str()` on a destroyed receiver with a known stored error. | Return the matching `ft_strerror` text and leave the underlying diagnostic unchanged. |

## Existing coverage reconciliation

- `test_ft_string_operator_index_valid_sets_success` and `test_ft_string_operator_index_out_of_range_sets_error` cover valid `operator[]` and its out-of-range diagnostic.
- `test_cpp_class_string_find_and_compare_include_embedded_nul_bytes` covers binary-safe find with a string needle, C-string hit and empty needle, plus string/string and string/C-string comparisons. It does not cover C-string `find` miss/null, comparison null input, or comparator lock failures.
- `test_ft_string_global_char_pointer_equals_operator_works` covers global C-string left-hand equality/inequality.
- `test_cpp_class_string_substr_failure_returns_null` covers substring allocation failure and cleanup; it does not cover successful/empty results.
- `test_cpp_class_string_plus_proxy_failure_converts_to_string` covers allocation failure for `ft_string + ft_string`, error propagation through proxy conversion, and successful retry. `test_ft_string_operator_plus_char_left_and_right` and `test_ft_string_operator_plus_chain_from_char_prefix_succeeds` cover char prefix/suffix success and one failed char-prefix chain.
- `test_cpp_class_string_destroy_cleans_thread_safety_state` observes `is_thread_safe()` after destroy. The lifecycle abort suite checks uninitialized `is_thread_safe()`.

## Unresolved cases

- SA-16 specifies a new selected-mutex or fail-on-second-acquisition seam. The current always-fail hook cannot exercise its second lock.
- Proxy `operator+` forwards three operand variants (`ft_string`, C string, and char). Current focused coverage exercises successful char and string combinations and one allocation-failure conversion chain; it does not establish a distinct uncovered state/failure scenario for every forwarding overload. Add overload-specific cases only if the proxy contract requires distinct forwarding verification.
- `operator const char *`, `print`, const `data`, `empty`, and `!=` are forwarding wrappers (`c_str`, `data`, `size`, `==`); test their public distinction only where they add a separate observable result, rather than duplicating the delegated method's exact oracle.

**56 independently specified missing cases**, including 30 lifecycle cases. Some require the scoped hooks described above. No source or test files were changed.
