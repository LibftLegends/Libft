# Native entropy adapter results

All 18 checklist cases passed. CER-01 covers the RNG-32 alias on both platforms and counts once. Nine Windows cases exercise the provider selection and cleanup paths. Eight Linux cases exercise device access and cleanup.

## Verification

- Windows passed 16/16 focused tests. Each scripted DLL discovery runs in a fresh process to isolate the cached resolver. The fixture checks the call sequence, native arguments, output boundaries and error propagation. CER-03 records the full unsigned count without accessing the placeholder.
- Linux under WSL initially passed 15/16. CER-18 observed zero for the close-on-exec bit. The adapter now sets O_CLOEXEC at open time when supported. All 16/16 passed after the change, including the older secure byte tests.
- Both platforms passed production compilation checks without test hooks. Named logs are in build/regression_20261219/entropy_windows.log and entropy_linux.log.
- These tests check operating system call handling using scripted results. They make no claims about randomness quality.

## New cases

| Plan | Regression | Passed on |
| --- | --- | --- |
| [CER-01](compat_entropy.md) | [`test_cmp_entropy_null_zero`](../../Test/Test/test_cmp_entropy.cpp) | Windows, Linux |
| [CER-02](compat_entropy.md) | [`test_cmp_entropy_modern_success`](../../Test/Test/test_cmp_entropy.cpp) | Windows |
| [CER-03](compat_entropy.md) | [`test_cmp_entropy_modern_maximum_count`](../../Test/Test/test_cmp_entropy.cpp) | Windows |
| [CER-04](compat_entropy.md) | [`test_cmp_entropy_missing_dll`](../../Test/Test/test_cmp_entropy.cpp) | Windows |
| [CER-05](compat_entropy.md) | [`test_cmp_entropy_missing_symbol`](../../Test/Test/test_cmp_entropy.cpp) | Windows |
| [CER-06](compat_entropy.md) | [`test_cmp_entropy_modern_failure`](../../Test/Test/test_cmp_entropy.cpp) | Windows |
| [CER-07](compat_entropy.md) | [`test_cmp_entropy_acquire_failure`](../../Test/Test/test_cmp_entropy.cpp) | Windows |
| [CER-08](compat_entropy.md) | [`test_cmp_entropy_acquire_no_error`](../../Test/Test/test_cmp_entropy.cpp) | Windows |
| [CER-09](compat_entropy.md) | [`test_cmp_entropy_generation_error_survives_release`](../../Test/Test/test_cmp_entropy.cpp) | Windows |
| [CER-10](compat_entropy.md) | [`test_cmp_entropy_release_failure`](../../Test/Test/test_cmp_entropy.cpp) | Windows |
| [CER-11](compat_entropy.md) | [`test_cmp_entropy_open_error`](../../Test/Test/test_cmp_entropy.cpp) | Linux |
| [CER-12](compat_entropy.md) | [`test_cmp_entropy_short_native_read`](../../Test/Test/test_cmp_entropy.cpp) | Linux |
| [CER-13](compat_entropy.md) | [`test_cmp_entropy_retry_interrupted_suffix`](../../Test/Test/test_cmp_entropy.cpp) | Linux |
| [CER-14](compat_entropy.md) | [`test_cmp_entropy_preserve_read_error`](../../Test/Test/test_cmp_entropy.cpp) | Linux |
| [CER-15](compat_entropy.md) | [`test_cmp_entropy_early_eof`](../../Test/Test/test_cmp_entropy.cpp) | Linux |
| [CER-16](compat_entropy.md) | [`test_cmp_entropy_close_after_eof`](../../Test/Test/test_cmp_entropy.cpp) | Linux |
| [CER-17](compat_entropy.md) | [`test_cmp_entropy_close_after_fill`](../../Test/Test/test_cmp_entropy.cpp) | Linux |
| [CER-18](compat_entropy.md) | [`test_cmp_entropy_close_on_exec`](../../Test/Test/test_cmp_entropy.cpp) | Linux |
