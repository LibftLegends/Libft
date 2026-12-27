# Environment variable regression results

All six missing direct guard cases passed on Windows and Ubuntu. CENV-06 adds a seventh registration beyond the original baseline. CENV-13 strengthens an existing test and adds no registration. CENV-11 remains an alias of SU-PE-S01.

The null name, null value, empty name and delimiter cases verify that the setter rejects the request before reaching the native operation. A thread-local test callback at the [native setter call](../../Modules/Compatebility/Compatebility_system.cpp) lets CENV-06 inject a memory failure after validation, check the exact arguments and confirm the old value is still present. The test restores the callback and previous variable before asserting the captured outcome. The forced putenv test now clears its failure setting before assertions and leaves any pre-existing variable alone.

The unfiltered Windows suite passed **18,275/18,275** (build/regression_20261219/native_env_batch_all_complete.log) with 1,411 linked test objects. This verifies the seven new Windows environment registrations alongside all older tests.

## Verification

- Windows passed 34/34 focused tests and Ubuntu under WSL passed 27/27.
- Both platforms passed a named 8/8 rerun with the fixture variable already set.
- Both production syntax checks passed with the callback disabled.
- Logs under build/regression_20261219 include env_final.log, cmp_env_linux.log, env_windows_names.log and env_linux_names.log.

## Case index

| Plan | Regression |
| --- | --- |
| [CENV-01](compat_environment_shims.md) | [`test_cmp_environment_contract_null_name`](../../Test/Test/test_cmp_environment_contracts.cpp) |
| [CENV-02](compat_environment_shims.md) | [`test_cmp_environment_contract_null_value`](../../Test/Test/test_cmp_environment_contracts.cpp) |
| [CENV-03](compat_environment_shims.md) | [`test_cmp_environment_contract_empty_name`](../../Test/Test/test_cmp_environment_contracts.cpp) |
| [CENV-04](compat_environment_shims.md) | [`test_cmp_environment_contract_delimiter`](../../Test/Test/test_cmp_environment_contracts.cpp) |
| [CENV-06](compat_environment_shims.md) | [`test_cmp_environment_contract_set_failure`](../../Test/Test/test_cmp_environment_contracts.cpp) |
| [CENV-07](compat_environment_shims.md) | [`test_cmp_environment_contract_unset_null`](../../Test/Test/test_cmp_environment_contracts.cpp) |
| [CENV-10](compat_environment_shims.md) | [`test_cmp_environment_contract_put_null`](../../Test/Test/test_cmp_environment_contracts.cpp) |
| [CENV-13](compat_environment_shims.md) | [`test_su_putenv_forced_failure_overwrites_errno`](../../Test/Test/test_system_utils_env.cpp) |
