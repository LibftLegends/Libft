# Basic header support surface

**Linux verification, 2026-12-18** — BHS-01–02 (2 new tests) passed. [Run details](../review_checkpoint.md#basic-test-progress)

Native Windows static audit of Basic support headers [`class_nullptr.hpp`](../../Modules/Basic/class_nullptr.hpp), [`limits.hpp`](../../Modules/Basic/limits.hpp), and [`config.hpp`](../../Modules/Basic/config.hpp). This is documentation-only; no code, tests, or builds changed or ran. The global test graph discovers `Test/Test/*.cpp` through [`global_test_graph.mk`](../../mk/global_test_graph.mk), which confirms source inclusion, not execution.

## `ft_nullptr_t` / `ft_nullptr`

Ordinary pointer conversions are exercised throughout Basic null-argument tests, including `test_basic_strchr_nullptr`, `test_basic_memchr_*`, `test_basic_memcpy_*`, and `test_basic_strcmp_*`; each calls a typed pointer parameter with `ft_nullptr` and asserts the resulting behavior. `test_parser_dom.cpp` uses `ft_nullptr` to initialize a `yaml_value*` argument to `std::unique_ptr`; the deleter argument is a nonnull ordinary function address and does not exercise the function-pointer conversion operator.

| ID | Isolated outcome | Evidence | Status |
|---|---|---|---|
| BHS-01 | Convert `ft_nullptr` to a data-member pointer type (e.g. `int sample_type::*`) and compare to null member pointer | `class_nullptr.hpp` declares the `MemberType ClassType::*` conversion template. Targeted scan found no test body or explicit user converting `ft_nullptr` to a member pointer. | **MISSING**: add one direct typed conversion assertion. This tests the member-pointer overload. |
| BHS-02 | Convert `ft_nullptr` to a function-pointer type and compare to a null function pointer | `class_nullptr.hpp` declares `operator function_pointer_type<...>()`; no call site or test body was found where `ft_nullptr` initializes a function pointer. The unique_ptr fixture only tests conversion to its object pointer type. | **MISSING**: add one direct typed function-pointer conversion assertion. |

Ordinary pointer conversion is exercised by existing tests. The type’s constructor/copy/move/destructor and deleted assignment operators do not define additional runtime result contracts beyond standard special-member behavior; no separate missing test case is counted for them.

## Basic public type and boolean constants

`limits.hpp` defines `ft_size_t` as `uint64_t`; `basic.hpp` defines `ft_bool` as `uint8_t` and default `FT_FALSE`/`FT_TRUE` values as 0/1. Repository tests use these declarations throughout, but no direct type-identity or exact boolean-value assertion was found.

| ID | Isolated outcome | Evidence | Status |
|---|---|---|---|
| BHS-03 | Assert `ft_size_t` is `uint64_t` | The typedef is in `limits.hpp`; a repository-wide scan found no test using `std::is_same` or `static_assert` to assert this alias identity. | **MISSING**: add a compile-time type identity assertion. |
| BHS-04 | Assert `ft_bool` is `uint8_t` | The typedef is in `basic.hpp`; a repository-wide scan found no test using `std::is_same` or `static_assert` to assert this alias identity. | **MISSING**: add a compile-time type identity assertion. |
| BHS-05 | Assert default `FT_FALSE == 0` | Default macro in `basic.hpp` is used broadly; no repository-wide direct assertion of its exact value was found. | **MISSING**: add a compile-time value assertion. |
| BHS-06 | Assert default `FT_TRUE == 1` | Default macro in `basic.hpp` is used broadly; no repository-wide direct assertion of its exact value was found. | **MISSING**: add a compile-time value assertion. |

## `limits.hpp` constants and format macros

Existing bodies exercise `FT_INT32_MAX/MIN` (`test_basic_atoi.cpp`), `FT_LLONG_MAX/MIN` (`test_basic_parse_int64.cpp`, `test_basic_strtol.cpp`), `FT_ULLONG_MAX` (`test_basic_strtoul.cpp`), and `FT_SYSTEM_SIZE_MAX` (`test_basic_limits.cpp`, checked-arithmetic tests). No missing ID is added for those constants.

| ID | Isolated outcome | Evidence | Status |
|---|---|---|---|
| BHS-07 | Assert the declared `FT_CHAR_BIT` value is 8 | Header defines `static constexpr int32_t FT_CHAR_BIT = 8`; no Basic test directly mentions the constant. | **MISSING**: direct constant assertion. |
| BHS-08 | Assert decimal formatting of a signed 64-bit value using the portable signed macros | `test_printf_stress_mixed_numeric_formats` in [`test_printf_stress_allocation.cpp`](../../Test/Test/test_printf_stress_allocation.cpp) uses `FT_INT64_DECIMAL_FORMAT` but only checks a nonzero character count plus unrelated substrings; it does not assert the signed decimal field. `FT_PRId64`/`FT_INT64_FORMAT` are the underlying portable signed modifiers. | **STRENGTHEN-EXISTING**: assert exact signed output; not a new registration. |
| BHS-09 | Assert decimal formatting of an unsigned 64-bit value using the portable unsigned macros | Same body uses `FT_UINT64_DECIMAL_FORMAT`, but does not assert the unsigned decimal field. `FT_PRIu64`/`FT_UINT64_FORMAT` are underlying portable unsigned modifiers. | **STRENGTHEN-EXISTING**: assert exact unsigned output; not a new registration. |

These formatting rows do not introduce separate missing registrations: both macro families are already invoked in the existing FT_TEST body, and strengthening its expected output is the atomic correction.

## `config.hpp`

[`test_libft_config_defaults.cpp`](../../Test/Test/test_libft_config_defaults.cpp) directly asserts all default `LIBFT_HAS_*` values both statically and in test bodies. [`test_libft_config_disabled.cpp`](../../Test/Test/test_libft_config_disabled.cpp) defines each supported `LIBFT_ENABLE_*` override as zero before inclusion, then asserts each resulting feature macro is zero; environment helpers remain enabled as specified. No isolated configuration behavior remains untested in this header’s declared surface.

## Errno table corrections

Corrected stale errno wording in [`basic_errno.md`](basic_errno.md): `ft_bzero` delegates to `ft_memset`, neither of which reads or writes library errno; tests named `*_errno*` for `ft_bzero`, `ft_strchr`, `ft_memchr`, `ft_memcpy`, and `ft_memmove` do not inspect errno. `ft_memcmp` also returns zero for null operands and does not access errno. These API declarations carry no documented errno contract, so no missing errno cases are counted from those names.

## Delta

This sweep adds **7 net-new missing registrations**: BHS-01 through BHS-07. BHS-08/09 are two assertion IDs for one existing-test-strengthening task in `test_printf_stress_mixed_numeric_formats`. It also removes unsupported errno coverage claims from the Basic ledger; this is a status/evidence correction, not a new test registration.



