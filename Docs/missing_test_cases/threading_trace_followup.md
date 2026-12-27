# Threading scheduler trace registry and span cases

[Threading trace registry draft registrations](threading_trace_registry_drafts.md) are awaiting compilation and execution. The original audit follows.

The [trace registry](../../Modules/Threading/threading_task_scheduler_tracing.cpp) keeps a sink array and dispatches a snapshot outside its registry mutex. [Registered tracing tests](../../Test/Test/test_pthread_task_scheduler_tracing.cpp) verify the submission and timer event sequences and successful dispatch above the eight-entry inline threshold. [Bridge tests](../../Test/Test/test_observability_task_scheduler_bridge.cpp) assert the Observability consumer's behavior. The entries below cover the registry and span APIs directly. Each ID denotes one test.

Use plain static callbacks and a scoped reset for each case. Record callback counts, status and allocator records before cleanup. For allocation failures, arm the scoped controller after constructing all unrelated fixtures and inspect evidence of the selected allocator request. Use bounded synchronization for any thread handoff.

| ID | Independent case and expected result |
|---|---|
| TH-TR-01 | Register a null sink. Require return -1, FT_ERR_INVALID_ARGUMENT and no sinks present. |
| TH-TR-02 | Unregister a null sink while a valid sink is registered. Require return -1 and FT_ERR_INVALID_ARGUMENT, then verify the valid sink still receives one event. |
| TH-TR-03 | Register the same callback twice. Require return -1 and FT_ERR_ALREADY_EXISTS on the second call, then verify exactly one delivery. |
| TH-TR-04 | Unregister a valid callback from an empty registry. Require return -1 and FT_ERR_NOT_FOUND. |
| TH-TR-05 | Unregister a valid callback absent from a nonempty registry. Require return -1 and FT_ERR_NOT_FOUND without dropping the actual registered callbacks. |
| TH-TR-06 | Unregister the last registered callback. Require a zero success status, false presence query and no delivery when a new event is emitted. |
| TH-TR-07 | Unregister the middle of three distinct registered callbacks. Require the remaining two callbacks to be delivered once each in registry order. |
| TH-TR-08 | With the test registry destroyed, arm the CMA fault controller for the first registration. Require success and zero allocation requests because vector initialization and its first slot are inline. |
| TH-TR-09 | Fill the eight inline vector slots in a freshly initialized registry, then fail the backing-vector growth on the ninth registration. Verify all eight existing callbacks still dispatch exactly once and allow the ninth on retry. This targets registration, independently of TH-TR-11's later dispatch snapshot. |
| TH-TR-10 | Register eight callbacks, then arm a CMA allocation failure only during dispatch. Verify all eight callbacks run and no CMA request is attempted by the inline snapshot. |
| TH-TR-11 | Register nine callbacks, then fail the heap snapshot allocation during dispatch. Verify FT_ERR_NO_MEMORY, zero callbacks for that event, and all nine deliveries on retry. |
| TH-TR-12 | Have one callback unregister itself during dispatch. The other existing callback must still see that event, and only the other callback may see the next event. Use a bounded fixture so a future lock-order change cannot stall the suite. |
| TH-TR-13 | Have one callback register a new callback during dispatch. The new callback first receives the next event. Use the same bounded fixture discipline as TH-TR-12. |
| TH-TR-14 | Set a known last error, then emit with no registered callbacks. Verify success is recorded without allocating a dispatch snapshot. |
| TH-TR-15 | Set the last error by failing an absent-sink removal and require the public error string to match `ft_strerror(FT_ERR_NOT_FOUND)` without clearing the stored code. |
| TH-TR-16 | Force an error on one thread and synchronize with a second thread that records a different error. Require each thread to retain its own code. |
| TH-TR-17 | Push a span and then a nested span on one thread. Use the returned previous values with the public pop API and verify the outer span and then the original zero span are restored. |
| TH-TR-18 | Push a known current span on one thread and inspect the span on a fresh second thread. Require a zero initial span there, with the original thread's span unchanged. |
| TH-TR-19 | Generate span IDs from two coordinated threads and verify all IDs in the observed small set are unique and nonzero. No process-global counter reset is needed. |
| TH-TR-20 | Use the test reset helper with current-thread span and a callback present. Verify that both are cleared and normal registration works immediately afterward. |
| TH-TR-21 | Destroy the test registry after populating it and setting a current span. Verify it clears the registration probe and span and can be reinitialized by the next registration without leaking the old array. |

**Count.** 19 ordinary production-path cases and two test-fixture helper cases (TH-TR-20/21) tracked outside the production rollup. Native Windows execution is pending. Registry mutation inside a callback follows the current snapshot implementation. Cross-thread callback quiescence after unregister and counter rollover remain separate contract or seam questions.
