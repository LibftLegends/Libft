# Advanced regression batch

[Updated Windows verification and case index](advanced_case_index.md) covers 82 Advanced and eight System_utils locale cases. The original review or batch notes follow.

85 new FT_TEST registrations. Counts include strengthened checks and aliases, so they do not represent 85 distinct missing IDs.

| File | Registrations | Inventory coverage |
|---|---:|---|
| [String boundaries](../../Test/Test/test_advanced_string_boundaries.cpp) | 23 | AN-01–04, ATF-01–08, AJR-03, ADV-AL-01/03/08, AC-01/03/05, ADV-R10–13 |
| [Allocation rollback](../../Test/Test/test_advanced_allocation_rollback.cpp) | 34 | AN-05/06, ATF-09–11, AJR-01/02, ADV-AL-02/04–07, AC-02/08–13, FND-05b, ADV-R01–03/05–09, and six strengthened failure checks for atoi, snake case, to_string, itoa, itoa_base and UTF-16 final append |
| [UTF-8 boundaries](../../Test/Test/test_advanced_utf8_boundaries.cpp) | 28 | ADV-UTF-01, 02a/b, 03a–c, 04a–e, 05, 06/06a–c, 07–09, 12, 13a/b and 14a–f |

## Corrections to the static inventories

[The CMA backend](../../Modules/CMA/cma_backend.cpp) sends a null-buffer reallocation directly to the allocation hook. The first string growth therefore counts as an allocation and bypasses the direct malloc failure marker. The separator and second element in AC-10/11 reach reallocation calls one and two. The rollback tests check live slots before the controller ends and frees outstanding allocations.

The long casefold test targets output growth. When the standard library routes its temporary through CMA, the test also checks the failed temporary request and retries at the next allocation. MinGW reached output growth on allocation two without a temporary marker. ADV-R04 remains unverified on this build.

ADV-UTF-10/11 remain open pending segmentation semantics. No output postcondition is assumed for ADV-UTF-06. AC-04/14 and ADV-AL-L01/L02 lifecycle diagnostics remain outside this batch.

## Windows verification

191/191 passed with MinGW C++17, including the 85 new registrations. The focused runner included all Advanced test files, Basic UTF-8, wide length and hash_string31 tests and the CMA failure controller. Rebuilt all Advanced sources, CMA backend, global overloads, malloc and realloc, string constructors and methods, locale, errno internals and test runner with LIBFT_TEST_BUILD and LIBFT_INTERNAL_HEADERS. Other dependencies came from Test/Full_Libft_test.a. This run excludes the rest of Libft and other platforms.
