# GetNextLine cache results

13 further planned cases passed, bringing GetNextLine to 71/96. Two additional test-support cases cover suite cleanup. The stronger existing string join test checks the identity of the released and retained inputs. These three checks do not reduce the production estimate.

## Verification

The cache and line filter passed 26/26 and the join filter passed 4/4 on both Windows and WSL. See build/regression_20261219/gncache_windows.log, gncache_linux.log, gnjoin_windows.log and gnjoin_linux.log.

Cold and warm cases observe both map initializations separately. Allocation failures verify the first storage request for each map and the initialization order after retry. Descriptor tests check native offsets before seeking and reading again. The interleaved streams supply different leftover text.

The first Linux run passed 25/26. Suite teardown left two live allocations when both a stream and leftover were cached. It now releases cached payloads before destroying the maps and skips uninitialized maps. The teardown tests check live slots before the controller sweep and verify that cold cleanup allocates nothing.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [FND-10e1](get_next_line.md) | [`test_get_next_line_interleaved_leftovers`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-CLR-M03](get_next_line_c_api.md) | [`test_get_next_line_clear_cached_and_reacquire`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-CLR-P01](get_next_line_cache_followup.md) | [`test_get_next_line_clear_init_failure_leftovers`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-CLR-P02](get_next_line_cache_followup.md) | [`test_get_next_line_clear_init_failure_streams`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-CLR-P07](get_next_line_cache_followup.md) | [`test_get_next_line_clear_absent_cold`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-CLR-P08](get_next_line_cache_followup.md) | [`test_get_next_line_clear_absent_warm`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-GNL-M01](get_next_line_c_api.md) | [`test_get_next_line_negative_descriptor`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-GNL-M02](get_next_line_c_api.md) | [`test_get_next_line_maximum_buffer`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-GNL-M03](get_next_line_c_api.md) | [`test_get_next_line_repeated_eof`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-RST-M03](get_next_line_c_api.md) | [`test_get_next_line_reset_two_descriptors`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-RST-P01](get_next_line_cache_followup.md) | [`test_get_next_line_reset_cold`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-RST-P02](get_next_line_cache_followup.md) | [`test_get_next_line_reset_warm`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-CA-STR-P01](get_next_line_cache_followup.md) | [`test_get_next_line_join_failure_retains_inputs`](../../Test/Test/test_get_next_line_strjoin.cpp) | Windows, Linux |
| [GNL-SUP-01](get_next_line_cache_followup.md) | [`test_get_next_line_cleanup_populated`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
| [GNL-SUP-02](get_next_line_cache_followup.md) | [`test_get_next_line_cleanup_cold`](../../Test/Test/test_get_next_line_cache.cpp) | Windows, Linux |
