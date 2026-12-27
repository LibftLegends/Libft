# Analytics instrumentation macro configurations

[All 173 cases implemented and verified on Windows](analytics_implementation_batch.md). The original review below records the planning baseline.

The [public instrumentation header](../../Modules/Analytics/analytics_instrumentation.hpp) has enabled and disabled expansions. The existing [Analytics test bodies](../../Test/Test/test_analytics.cpp) invoke the underlying C++ functions directly. Use one fixture translation unit for each macro configuration with the definition set before including the header. Register each case independently. Capture the operation status and its effects before cleanup.

| ID | Independent case and expected result |
|---|---|
| AN-MA-01 | Enabled `FT_ANALYTICS_BEGIN_FRAME` forwards the session and selected frame number once. Finish with the direct API and verify the selected published ID. |
| AN-MA-02 | Enabled `FT_ANALYTICS_END_FRAME` forwards the selected session once and publishes the frame begun directly. |
| AN-MA-03 | Enabled `FT_ANALYTICS_END_THREAD_FRAME` forwards the selected session once and publishes the frame begun directly in a worker. |
| AN-MA-04 | Enabled `FT_ANALYTICS_BEGIN_SCOPE` forwards the session and selected region once. End the scope directly and verify the selected region is accounted. |
| AN-MA-05 | Enabled `FT_ANALYTICS_END_SCOPE` forwards the session once and records completion of the directly admitted scope. |
| AN-MA-06 | Disabled `FT_ANALYTICS_BEGIN_FRAME` returns FT_ERR_SUCCESS and leaves both argument probe counters at zero. |
| AN-MA-07 | Disabled `FT_ANALYTICS_END_FRAME` returns FT_ERR_SUCCESS and leaves the session argument probe counter at zero. |
| AN-MA-08 | Disabled `FT_ANALYTICS_END_THREAD_FRAME` returns FT_ERR_SUCCESS and leaves the session argument probe counter at zero. |
| AN-MA-09 | Disabled `FT_ANALYTICS_BEGIN_SCOPE` returns FT_ERR_SUCCESS and leaves both argument probe counters at zero. |
| AN-MA-10 | Disabled `FT_ANALYTICS_END_SCOPE` returns FT_ERR_SUCCESS and leaves the session argument probe counter at zero. |

**Count.** 10 ordinary cases. Native Windows compilation and execution of both translation units are pending.
