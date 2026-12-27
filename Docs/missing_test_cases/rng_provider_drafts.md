# RNG engine and wrappers tests awaiting verification

16 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

These cases use test-only provider callbacks to select exact bytes and errors. The preseeded entropy check and the UUID output bounds check were strengthened separately. The public release build still uses its existing providers.

| Checklist | Registration |
| --- | --- |
| [RGE-01](rng_engine_entropy_followup.md) | [test_rng_engine_seed_locked](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-02](rng_engine_entropy_followup.md) | [test_rng_engine_entropy_locked](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-03](rng_engine_entropy_followup.md) | [test_rng_engine_throw_after_lock](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-04](rng_engine_entropy_followup.md) | [test_rng_engine_uint32_bytes](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-05](rng_engine_entropy_followup.md) | [test_rng_engine_uint64_bytes](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-06](rng_engine_entropy_followup.md) | [test_rng_engine_null_uint64](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-07](rng_engine_entropy_followup.md) | [test_rng_engine_byte_guards](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-08](rng_engine_entropy_followup.md) | [test_rng_engine_fallback_tail](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-09](rng_engine_entropy_followup.md) | [test_rng_engine_fail_first](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-10](rng_engine_entropy_followup.md) | [test_rng_engine_fail_second](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-11](rng_engine_entropy_followup.md) | [test_rng_engine_preserve_uint32](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-12](rng_engine_entropy_followup.md) | [test_rng_engine_preserve_uint64](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-L01](rng_engine_entropy_followup.md) | [test_rng_engine_deny_wrapper](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-L02](rng_engine_entropy_followup.md) | [test_rng_engine_deny_native](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-L03](rng_engine_entropy_followup.md) | [test_rng_engine_repeat_enable](../../Test/Test/test_rng_provider_cases.cpp) |
| [RGE-L04](rng_engine_entropy_followup.md) | [test_rng_engine_repeat_disable](../../Test/Test/test_rng_provider_cases.cpp) |
