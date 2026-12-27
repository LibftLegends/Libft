# RNG stream lifecycle tests awaiting verification

28 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

These cases complement [39 earlier stream registrations](lifecycle_implementation_batch_2000.md). The stream state accessor exists only in test builds so the cases can distinguish destroyed and uninitialized objects.

| Checklist | Registration |
| --- | --- |
| [RGS-F01](rng_stream_lifecycle.md) | [test_rng_stream_transition_small_poisson_lock_failure](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-F02](rng_stream_lifecycle.md) | [test_rng_stream_transition_gamma_lock_failure](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-F03](rng_stream_lifecycle.md) | [test_rng_stream_transition_beta_lock_failure](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-F04](rng_stream_lifecycle.md) | [test_rng_stream_transition_chi_lock_failure](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-F05](rng_stream_lifecycle.md) | [test_rng_stream_transition_large_poisson_lock_failure](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-F06](rng_stream_lifecycle.md) | [test_rng_stream_transition_native_backing_retry](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L01](rng_stream_lifecycle.md) | [test_rng_stream_transition_destroy_u](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L02](rng_stream_lifecycle.md) | [test_rng_stream_transition_destroy_i](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L03](rng_stream_lifecycle.md) | [test_rng_stream_transition_destroy_d](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L04](rng_stream_lifecycle.md) | [test_rng_stream_transition_fresh_snapshot](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L12](rng_stream_lifecycle.md) | [test_rng_stream_transition_copy_destroyed_to_u](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L13](rng_stream_lifecycle.md) | [test_rng_stream_transition_copy_destroyed_to_i](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L14](rng_stream_lifecycle.md) | [test_rng_stream_transition_copy_destroyed_to_d](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L15](rng_stream_lifecycle.md) | [test_rng_stream_transition_rvalue_destroyed_to_u](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L16](rng_stream_lifecycle.md) | [test_rng_stream_transition_rvalue_destroyed_to_i](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L17](rng_stream_lifecycle.md) | [test_rng_stream_transition_rvalue_destroyed_to_d](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L18](rng_stream_lifecycle.md) | [test_rng_stream_transition_copy_live_to_i](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L19](rng_stream_lifecycle.md) | [test_rng_stream_transition_copy_live_to_d](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L20](rng_stream_lifecycle.md) | [test_rng_stream_transition_rvalue_live_to_i](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L21](rng_stream_lifecycle.md) | [test_rng_stream_transition_rvalue_live_to_d](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L22](rng_stream_lifecycle.md) | [test_rng_stream_transition_self_copy_live](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L23](rng_stream_lifecycle.md) | [test_rng_stream_transition_self_rvalue_live](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L24](rng_stream_lifecycle.md) | [test_rng_stream_transition_self_copy_destroyed](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L25](rng_stream_lifecycle.md) | [test_rng_stream_transition_self_rvalue_destroyed](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L28](rng_stream_lifecycle.md) | [test_rng_stream_transition_copy_lock_failure](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L29](rng_stream_lifecycle.md) | [test_rng_stream_transition_rvalue_lock_failure](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L30](rng_stream_lifecycle.md) | [test_rng_stream_transition_repeat_enable](../../Test/Test/test_rng_stream_transitions.cpp) |
| [RGS-L31](rng_stream_lifecycle.md) | [test_rng_stream_transition_repeat_disable](../../Test/Test/test_rng_stream_transitions.cpp) |
