# Socket adapter results

All 20 planned cases passed. Fourteen ran on both platforms. Linux also exercised a wide invalid handle and interrupted sends. Windows also exercised four Winsock descriptor set cases.

## Verification

- Windows passed 69/69 focused tests including the existing loopback test and CrossProcess coverage. Linux under WSL passed 17/17 socket tests. The named results are in build/regression_20261219/socket_windows.log and socket_linux.log. This focused batch followed the 18,466-test Windows run.
- Both platforms passed production syntax checks. Test builds use thread-local native call replacements to capture each send offset, count and flags, inject short progress or failure, and inspect both socket timeout options.
- CSK-S01 strengthens [the existing validation test](../../Test/Test/test_compatebility_socket_send.cpp) by setting a fresh nonzero count before each call. It passed on both platforms and is excluded from the new case count.

## New cases

| Plan | Regression | Passed on |
| --- | --- | --- |
| [CSK-01](compat_socket_adapters.md) | [`test_cmp_socket_wide_handle_rejected`](../../Test/Test/test_cmp_socket_adapters.cpp) | Linux |
| [CSK-02](compat_socket_adapters.md) | [`test_cmp_socket_omitted_progress_success`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-03](compat_socket_adapters.md) | [`test_cmp_socket_short_write_suffix`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-04](compat_socket_adapters.md) | [`test_cmp_socket_interrupted_suffix`](../../Test/Test/test_cmp_socket_adapters.cpp) | Linux |
| [CSK-05](compat_socket_adapters.md) | [`test_cmp_socket_initial_failure`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-06](compat_socket_adapters.md) | [`test_cmp_socket_partial_failure`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-07](compat_socket_adapters.md) | [`test_cmp_socket_failure_without_errno`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-08](compat_socket_adapters.md) | [`test_cmp_socket_initial_zero`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-09](compat_socket_adapters.md) | [`test_cmp_socket_partial_zero`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-10](compat_socket_adapters.md) | [`test_cmp_socket_native_limit`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-11](compat_socket_adapters.md) | [`test_cmp_socket_omitted_progress_failure`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-12](compat_socket_adapters.md) | [`test_cmp_socket_negative_timeout`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-13](compat_socket_adapters.md) | [`test_cmp_socket_timeout_units`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-14](compat_socket_adapters.md) | [`test_cmp_socket_zero_timeout`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-15](compat_socket_adapters.md) | [`test_cmp_socket_receive_option_failure`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-16](compat_socket_adapters.md) | [`test_cmp_socket_send_option_failure`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows, Linux |
| [CSK-17](compat_socket_adapters.md) | [`test_cmp_socket_null_descriptor_list`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows |
| [CSK-18](compat_socket_adapters.md) | [`test_cmp_socket_empty_descriptor_list`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows |
| [CSK-19](compat_socket_adapters.md) | [`test_cmp_socket_sparse_descriptor_list`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows |
| [CSK-20](compat_socket_adapters.md) | [`test_cmp_socket_descriptor_capacity`](../../Test/Test/test_cmp_socket_adapters.cpp) | Windows |
