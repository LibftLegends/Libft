# Compatibility environment shims: focused test census

See [implementation and verification results](compat_environment_batch.md) for the current status of this original plan.

Source-only inventory of the three internal Compatebility endpoints declared in `Modules/Compatebility/compatebility_internal.hpp:178–180` and implemented in `Compatebility_system.cpp:677–787`. `System_utils` wrappers and environment snapshot/sandbox semantics are cross-referenced where they exercise the same native branch; they are not counted again. This is native Windows source inspection only. No tests/builds were run.

The System_utils environment contract and existing wrapper coverage are recorded in [`system_utils_process_env.md`](system_utils_process_env.md). `Libft/AGENTS.md` requires function-family test files to follow module-prefixed names; suggested registrations below therefore belong in a focused Compatebility environment test file. These `cmp_*` declarations are in an internal header, so candidates cover their low-level contract without claiming a public API addition.

## `cmp_setenv`

| ID | Exact case and expected assertion | Existing body proof | Status |
|---|---|---|---|
| CENV-01 | `cmp_setenv(nullptr, "v", 1)` returns `FT_ERR_INVALID_ARGUMENT`; first null-name guard at `Compatebility_system.cpp:679–682`. | `test_ft_setenv_null_name_sets_errno` in `Test/Test/test_environment.cpp:70–73` asserts the `su_setenv` wrapper result; wrapper preflight returns before reaching `cmp_setenv`. Other direct calls in `test_system_utils_home.cpp` use valid names. | **MISSING**: direct low-level guard assertion. |
| CENV-02 | `cmp_setenv("K", nullptr, 1)` returns `FT_ERR_INVALID_ARGUMENT`; value guard at `:679–682`. | `test_ft_setenv_null_value_sets_errno` (`test_environment.cpp:63–67`) asserts only `su_setenv`, whose preflight likewise prevents reaching the low-level check. | **MISSING**: direct low-level guard assertion. |
| CENV-03 | `cmp_setenv("", "v", 1)` returns `FT_ERR_INVALID_OPERATION`; empty-name guard at `:684–685`. | `test_ft_setenv_empty_name_sets_errno` (`test_environment.cpp:76–79`) covers the wrapper preflight only. | **MISSING**: direct low-level guard assertion. |
| CENV-04 | `cmp_setenv("A=B", "v", 1)` returns `FT_ERR_INVALID_OPERATION`; delimiter guard at `:684–685`. | `test_ft_setenv_equals_sign_sets_errno` (`test_environment.cpp:82–86`) covers the wrapper preflight only. | **MISSING**: direct low-level guard assertion. |
| CENV-05 | Existing key with overwrite `0` keeps its previous value and returns `FT_ERR_SUCCESS`; Windows has an explicit `getenv(name)` early success at `:687–690`, POSIX delegates to `setenv`. | `test_ft_setenv_overwrite_disabled_preserves_existing` (`test_environment.cpp:105–119`) checks value and success through `su_setenv`; Windows path in `su_setenv` calls `cmp_setenv`, POSIX does too. `test_su_setenv_overwrite_disabled_preserves_value` in `test_system_utils_additional_coverage_2.cpp:79–91` similarly verifies wrapper behavior. | **COVERED** at observable wrapper level; no extra registration. Native branch reached only on Windows; POSIX native behavior is also asserted via wrapper, but no native-platform execution is claimed. |
| CENV-06 | Native `setenv` / `_putenv_s` failure maps the failure and leaves no success result; implementation at `:692–707`. | No deterministic `cmp_setenv` failure hook exists in the inspected source. Existing environment failure-hook tests target unsetenv/putenv, not setenv. | **PROVISIONAL**: native failure conditions and portable state oracle are not established from source-only evidence; do not count as ready test work. |

## `cmp_unsetenv`

| ID | Exact case and expected assertion | Existing body proof | Status |
|---|---|---|---|
| CENV-07 | `cmp_unsetenv(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`; guard at `Compatebility_system.cpp:714–717`. | `test_ft_unsetenv_null_name_sets_errno` (`test_environment.cpp:145–148`) exercises `su_unsetenv` preflight, not the low-level guard. | **MISSING**: direct low-level guard assertion. |
| CENV-08 | With a controlled existing variable, successful `cmp_unsetenv(name)` returns `FT_ERR_SUCCESS` and removes the entry; Windows `_putenv_s(name, "")` at `:735–748`, POSIX `unsetenv(name)` at `:762–774`. | `test_ft_unsetenv_success_resets_errno` (`test_environment.cpp:151–162`) observes success and subsequent missing value through System_utils; `test_system_utils_home.cpp` setup/cleanup calls assert direct `cmp_unsetenv` success at lines 68–75 but do not assert removed state. | **COVERED** at wrapper-visible observable behavior; low-level direct removal state is already implicit through same underlying route, no separate case. Platform branches are source-only. |
| CENV-09 | The test hook returns its configured synthetic raw result before the OS call at `:721–729` (Windows) / `:755–760` (POSIX). The `su_unsetenv` caller then maps the negative result and errno. | `test_ft_unsetenv_failure_propagates_errno` and `test_ft_unsetenv_failure_without_errno` (`test_environment.cpp:164–196`) assert caller mapping. Windows-only `..._uses_return_value`, `..._uses_windows_errors`, and `..._uses_wsa_error` (`:199–249`) exercise alternate caller mapping inputs. These are wrapper assertions; no native failure or platform execution is inferred. | **COVERED** for the reachable injected/caller path; direct `cmp_unsetenv` return assertion is absent but adds no distinct app-visible outcome. |

## `cmp_putenv`

| ID | Exact case and expected assertion | Existing body proof | Status |
|---|---|---|---|
| CENV-10 | `cmp_putenv(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`; guard at `Compatebility_system.cpp:762–765`. | `test_su_putenv_null_sets_ft_einval` (`test_system_utils_env.cpp:16–20`) and `test_su_putenv_null_pointer_returns_invalid_argument` (`test_system_utils_additional_coverage_2.cpp:100–103`) only assert wrapper preflight. | **MISSING**: direct low-level guard assertion. |
| CENV-11 | Controlled `KEY=VALUE` string succeeds and installs the value; `_putenv` / `putenv` branch at `:782–794`. | `test_su_putenv_success_clears_error` (`test_system_utils_env.cpp:22–29`) checks return success and error state, then removes key, but never reads back the value. The exact readback strengthening is already counted as **SU-PE-S01** in `system_utils_process_env.md`. | **ALIAS**: deduplicate with SU-PE-S01; exclude from this ledger total. |
| CENV-12 | Forced failure supplies a synthetic result and errno through the test hook at `:765–778`; the `su_putenv` wrapper maps the result. | `test_su_putenv_forced_failure_overwrites_errno` (`test_system_utils_env.cpp:31–39`) asserts `FT_ERR_INVALID_OPERATION`, but its `FT_ASSERT_EQ` occurs before `cmp_clear_force_putenv_result()`, so a failing assertion can leave global hook state enabled. | **COVERED** for the returned outcome; no native failure is involved. |

| CENV-13 | Forced `su_putenv` failure fixture always clears the global hook before asserting the captured result. | In `test_su_putenv_forced_failure_overwrites_errno` (`test_system_utils_env.cpp:31–39`), store the return from `su_putenv`, call `cmp_clear_force_putenv_result()`, then assert the stored result; current assertion ordering can leak the hook on failure. | **STRENGTHEN** existing test for deterministic teardown; no new registration. |

## Native boundary and counting notes

At the time of this audit there was no `cmp_setenv` failure hook. Do not prescribe invalid names as a portable OS-failure trigger: the implementation validates null, empty, and `=` first, and successful native environment mutation depends on process/platform limits. CENV-06 is now verified using the test-only callback. The unsetenv and putenv hooks are deterministic test-only injection points, but the registered assertions exercise them through System_utils wrappers; the returned caller outcome is covered and should not be duplicated as a direct low-level failure case. CENV-13 separately records the forced-putenv hook cleanup weakness. The six direct low-level argument guards (CENV-01..04, CENV-07, CENV-10) are distinct assertions because the wrapper guards mask the corresponding native entry checks.

**Count:** 13 IDs total: 6 MISSING, 1 STRENGTHEN, 4 COVERED, 1 PROVISIONAL, and 1 ALIAS excluded from count (12 countable rows). The six missing direct guard assertions are CENV-01..04, CENV-07, and CENV-10. No platform execution is inferred.

