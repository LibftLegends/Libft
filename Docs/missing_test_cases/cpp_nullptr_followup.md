# C++ `ft_nullptr` conversion follow-up

Focused inventory of [`ft_nullptr_t`](../../Modules/Basic/class_nullptr.hpp) and its out-of-line translation unit [`cpp_class_nullptr.cpp`](../../Modules/CPP_class/cpp_class_nullptr.cpp), compared with current `FT_TEST` bodies. The `.cpp` only includes the header; the conversion operators are inline templates in the header. This is a static review: no source/tests/builds were changed or run.

## Existing coverage and distinct gaps

Ordinary object-pointer conversion is exercised by existing assertions, including `FT_ASSERT_EQ(ft_nullptr, ft_memcpy(ft_nullptr, ft_nullptr, 0))` in `test_basic_memcpy.cpp`, `FT_ASSERT_EQ(ft_nullptr, ft_memchr(ft_nullptr, 'a', 0))` in `test_basic_memchr.cpp`, and `FT_ASSERT_EQ(-1, ft_strcmp(ft_nullptr, "abc"))` in `test_basic_strcmp.cpp`. These instantiate/use an ordinary object-pointer target; none cover the other two conversion templates.

| ID | Distinct uncovered operation | Exact one-operation fixture and assertion | FT_TEST evidence / disposition |
|---|---|---|---|
| BHS-01 | Convert `ft_nullptr` to a data-member pointer | Declare `struct sample_type { uint8_t field; };`, then `uint8_t sample_type::*member_pointer = ft_nullptr;` and assert `member_pointer == nullptr`. One conversion and one null-result assertion. | The header has `operator MemberType ClassType::*()`. Targeted repository scan found no `FT_TEST` body converting `ft_nullptr` to a member pointer. Existing ordinary pointer assertions do not instantiate this overload. **MISSING; one runnable case.** |
| BHS-02 | Convert `ft_nullptr` to a function pointer | Declare `typedef void (*sample_function_pointer)(void);`, then `sample_function_pointer function_pointer = ft_nullptr;` and assert `function_pointer == nullptr`. One conversion and one null-result assertion. | The header has `operator function_pointer_type<ReturnType, ArgumentTypes...>()`. `test_parser_dom.cpp` initializes `std::unique_ptr<yaml_value, void (*)(yaml_value *)>` with `ft_nullptr`, but its deleter argument is the nonnull `&yaml_value_deleter`; this tests ordinary object-pointer conversion only. No `FT_TEST` assertion checks a null function-pointer result. **MISSING; one runnable case.** |

The suggested spellings use standard C++ member-pointer and function-pointer types and compare against the language null pointer constant. They do not rely on implementation-specific pointer widths or representation. The `ft_nullptr` expression remains the project conversion under test.

## Compile-only exclusions and unresolved items

- BHS-03 through BHS-07 in [`basic_header_support.md`](basic_header_support.md) concern type identity/value constants (`ft_size_t`, `ft_bool`, `FT_FALSE`, `FT_TRUE`, `FT_CHAR_BIT`). These are compile-time-only assertions, not runnable `FT_TEST` cases, and are outside the two conversion gaps above.
- `ft_nullptr_t` construction, copy/move construction, destruction, and deleted assignments have no distinct API result contract identified by this review; no cases are counted for them.
- No further unresolved behavior was established for `cpp_class_nullptr.cpp`: it contains no implementation body beyond the include. Runtime verification and build portability were not attempted by instruction.

## Count

This focused file cross-references **two missing runnable cases already counted in Basic** (BHS-01 and BHS-02). It introduces no new registration beyond the existing canonical aliases in `basic_header_support.md`; compile-time-only BHS-03..07 add **0 runnable registrations**.
