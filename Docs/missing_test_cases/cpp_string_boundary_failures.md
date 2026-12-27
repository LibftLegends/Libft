# `ft_string` initialization, aliasing, and size boundaries

[CPP_class string boundaries draft registrations](cpp_class_string_boundaries_drafts.md) are awaiting compilation and execution. The original audit follows.

This source and test-body review reconciles CPP-L02, CPP-O01, and CPP-O02. Each ID is one `FT_TEST` specification. Use the existing [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) to assert the exact callback operation and attempts before retry. Capture error values before using public queries that can reset diagnostics. Measure retained allocations before ending the controller.

## C string initialization

[The overload](../../Modules/CPP_class/cpp_class_string_constructors.cpp) first starts an empty string. A null input skips assignment entirely. A nonnull empty string allocates one byte through `ensure_empty_buffer`. A nonempty string allocates its backing buffer through `cma_realloc` with a null previous pointer, which enters the controller's reallocation callback and delegates from there to the ordinary allocate callback. Failure destroys the partially initialized receiver before returning. Existing tests assert successful ordinary and nonnull empty initialization, while the named failure suite exercises append, assignment, operators and substring.

| ID | Independent fixture and oracle |
|---|---|
| CSI-01 | Initialize a U receiver with a typed `const char*` null input while the controller is set to fail the first ordinary allocation. Assert success, zero callback attempts, state I, zero length and no backing allocation. The optional argument follows an allocation-free path. |
| CSI-02 | Initialize a U receiver with `""`, rejecting the one-byte ordinary allocation. Assert `FT_ERR_NO_MEMORY`, state D, cleared ownership, one allocate attempt and zero live slots. After the one-shot failure is consumed, retry and assert an initialized empty string with a terminating zero. |
| CSI-03 | Initialize a U receiver with nonempty `"abc"`, rejecting its backing allocation. Source assignment computes capacity six and requests seven bytes. Assert exact error, one null reallocation callback and one ordinary allocation attempt, D with cleared ownership, unchanged fixture input and successful retry. |
| CSI-04 | Initialize a D receiver with nonempty text after a separate successful initialize and destroy. Fail its first ordinary allocation. Assert state D with cleared ownership, the exact error, no new live slots and a successful retry. |

These four cases replace CPP-L02. The rejection cases assert lifecycle and cleanup as well as the returned error.

## Aliased input under allocation failure

[Existing assignment coverage](../../Test/Test/test_cpp_class_string_constructors_and_operators.cpp) tests successful overlapping assignment and growth, then tests failure with a separate external source. [The append suite](../../Test/Test/test_cpp_class_string_assignment.cpp) covers successful aliasing, capacity reuse, and allocation failure for the `ft_string` self-append overload. Retain the existing self-append failure result and add the three uncovered public-pointer cases below.

To force growth without forging state, adopt a small `length + 1` byte CMA buffer using `ft_string_take_owned_buffer`. This gives the string capacity equal to length. Allocate that buffer under the active controller so subsequent growth selects its **reallocate** callback. Assert the capacity and owned pointer before injection. After exactly one rejected reallocation, check `FT_ERR_NO_MEMORY`, unchanged bytes, length, capacity, terminator and storage pointer. Retry with a fresh view of the same owned buffer, and check the successful result without dereferencing any pre-growth pointer.

| ID | Independent operation and retry result |
|---|---|
| CSA-01 | Counted append from a valid interior slice. From `abcdef`, append three bytes at offset 2. Retry yields `abcdefcde`. |
| CSA-02 | Null-terminated append from a valid interior suffix. From `abcdef`, append the suffix at offset 3 via `append(const char*)`. Retry yields `abcdefdef`. |
| CSA-03 | Counted assign from its own full range. From the capacity-six `abcdef`, pass the current data and length six. Equality with capacity selects growth in this overload. Retry retains the six bytes and publishes a larger capacity. |

These cases replace CPP-O01 alongside the existing self-append assertion. Growth and overlap follow [the string methods](../../Modules/CPP_class/cpp_class_string_methods.cpp).

## Size boundary checks

`test_cpp_class_string_growth_failure_preserves_the_value` already asserts oversized append rejection and `resize_length(FT_SYSTEM_SIZE_MAX)` failure while preserving a real string. A duplicate registration for the same oversized append adds no coverage. The following two scalar-input operations reach separate guards and use a real small receiver without claiming a large raw source span.

| ID | Independent operation and oracle |
|---|---|
| CSZ-01 | Call `resize(FT_SYSTEM_SIZE_MAX)` on an initialized short string. Expect `FT_ERR_NO_MEMORY` at the terminator-capacity check, unchanged pointer, length, capacity and bytes. A small CMA cap and before/after attempt counts ensure no native allocation is needed. |
| CSZ-02 | Call `assign(FT_SYSTEM_SIZE_MAX, 'x')` on an initialized short string. Expect `FT_ERR_NO_MEMORY` at the fill-length check, zero backend allocation or reallocation attempts, unchanged storage and content. |

These cases and the existing assertions replace CPP-O02. The source publishes status through `resize` but returns status directly from `resize_length`, so propagation through `get_error()` remains a separate diagnostic contract issue. The two boundary specifications assert the direct results.

Nine individual cases replace three historical entries, for **+6 overall and +3 lifecycle**. This audit used source and test bodies. No builds or tests were run.
