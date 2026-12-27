# GPGR shader and loader results

Eight checklist cases passed on Windows. All [39 GPGR window cases](gpgr_window_batch.md) passed in the following batch. GPS-02 aliases GPG-L01 and receives no separate credit.

## Verification

- The focused Windows run passed 54/54 after the null uniform fix. Before the fix, 53/54 passed because the shader forwarded a null name to the driver. Empty non-null names still reach the lookup. The focused run followed the 18,740-test Windows suite. Logs are in build/regression_20261219/gpgr_windows.log and gpgr_shader_before.log.
- The [shader tests](../../Test/Test/test_gpgr_shader.cpp) use fake GL calls. They check empty source bytes, exact shader and program deletions, ownership transfer, and null and empty uniform names. GPS-03 checks the exact destroyed state and the previous program ID. Three grouped abort tests now have one operation per registration. The older uniform test now expects no GL lookup for null.
- The [loader tests](../../Test/Test/test_gpgr_loader.cpp) use the existing resolver fixture. GPS-09 checks all 41 function pointers after reload. Failures at the first, middle and last symbols must clear every pointer. No live driver or macOS coverage is claimed for these fixtures.
- Production Windows compilation checks passed for the shader and loader.

## New cases

| Plan | Regression | Passed on |
| --- | --- | --- |
| [GPG-L01](gpgr.md) | [`test_gpgr_shader_move_into_destroyed`](../../Test/Test/test_gpgr_shader.cpp) | Windows |
| [GPS-04](gpgr_shader_loader_followup.md) | [`test_gpgr_shader_empty_uniform`](../../Test/Test/test_gpgr_shader.cpp) | Windows |
| [GPS-05](gpgr_shader_loader_followup.md) | [`test_gpgr_shader_empty_vertex`](../../Test/Test/test_gpgr_shader.cpp) | Windows |
| [GPS-06](gpgr_shader_loader_followup.md) | [`test_gpgr_shader_empty_fragment`](../../Test/Test/test_gpgr_shader.cpp) | Windows |
| [GPS-07](gpgr_shader_loader_followup.md) | [`test_gpgr_loader_missing_first_symbol`](../../Test/Test/test_gpgr_loader.cpp) | Windows |
| [GPS-08](gpgr_shader_loader_followup.md) | [`test_gpgr_loader_missing_middle_symbol`](../../Test/Test/test_gpgr_loader.cpp) | Windows |
| [GPS-10](gpgr_shader_loader_followup.md) | [`test_gpgr_shader_null_uniform`](../../Test/Test/test_gpgr_shader.cpp) | Windows |
| [GPS-11](gpgr_shader_loader_followup.md) | [`test_gpgr_shader_move_both_destroyed`](../../Test/Test/test_gpgr_shader.cpp) | Windows |
