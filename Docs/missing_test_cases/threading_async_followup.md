# Cancellation-aware asynchronous submission

[Threading asynchronous cancellation draft registrations](threading_async_cancellation_drafts.md) are awaiting compilation and execution. The original audit follows.

The [Threading overloads](../../Modules/Threading/concurrency.hpp) check cancellation before submitting and again when the native worker reaches its callable. The [underlying implementation](../../Modules/PThread/pthread.hpp) owns the submission allocation and worker start. The [two registered cancellation cases](../../Test/Test/test_pthread_async_cancellation.cpp) cover active and pre-cancelled value-returning submission. CAN-O19 covers invalid-token value submission in the existing inventory. PTH-ARG-09D covers the separate entry point without a cancellation token.

The void overload currently delegates to a worker template that passes the result of a void callable to `ft_promise<void>::set_value()`, which takes no argument. Instantiating the actual three-argument public overload is part of each void regression. Preserve the existing completion behavior: cancelling before invocation skips the callable and publishes the default value for a value promise or readiness for a void promise.

Use a bounded worker-entry gate immediately before the wrapper's cancellation check. Track the worker's final use of the submission record separately from promise readiness, and keep the promise and token source alive until that observation. For caller-side lifecycle checks, use the [native lifecycle child fixture](errno_diagnostic_cases.md) with a distinguishing worker-entry or unexpected-return indication. An abort later on the worker cannot satisfy a submission-boundary guard.

| ID | Independent case and expected result |
|---|---|
| CAN-X14 | Submit a void callable with an active token. Require success, one callback invocation and a ready void promise. |
| CAN-X15 | Submit a void callable with a pre-cancelled token. Require FT_ERR_TERMINATED, a ready void promise, no callback and no worker startup. |
| CAN-X16 | Submit a value callable with an active token, park the worker immediately before the wrapper checks cancellation, cancel, then release the worker. Require default value publication and zero callable invocations. |
| CAN-X17 | Submit a void callable with an active token, park the worker before the wrapper checks cancellation, cancel, then let it run. Require void completion and no invocation. |
| TH-AS-01 | Submit a void callable with a default invalid token. Require ordinary worker start, one callback and a ready promise. |
| TH-AS-02 | Submit a value callable with a destroyed promise and active token. Require synchronous abort before the native start or user callable. |
| TH-AS-03 | Submit a value callable with a destroyed promise and pre-cancelled token. Require the promise guard at submission before the cancellation path tries to publish a default value. |
| TH-AS-04 | Submit a void callable with a destroyed promise and active token. Require synchronous abort before the native start or user callable. |
| TH-AS-05 | Submit a void callable with a destroyed promise and pre-cancelled token. Require the promise guard at submission before the cancellation path tries to publish readiness. |
| TH-AS-06 | Deny the value worker's actual submission-record allocation with a trivial active-token callable. Require FT_ERR_NO_MEMORY, no worker, a still-pending initialized promise, and a successful retry. The current throwing allocation can escape the status-returning API. |
| TH-AS-07 | Deny the void worker's actual submission-record allocation with a trivial active-token callable. Require FT_ERR_NO_MEMORY, no worker and a still-pending initialized void promise. |
| TH-AS-08 | With the value worker record successfully allocated, fail the subsequent native creation call using a scoped submission seam. Require the exact existing create-error return, no callable, released submission storage and a pending promise. |
| TH-AS-09 | With the void worker record successfully allocated, fail the subsequent native creation call. Require released storage, no callable and pending readiness. |
| TH-AS-10 | Park a value callable after it has actually begun, then request cancellation. Let the callable finish normally and require its produced value rather than the cancellation default. |
| TH-AS-11 | Park a void callable after its first observable entry, request cancellation, and let it finish normally. Verify one completed invocation and readiness. |

CAN-X14–17 are accepted refinements of the four held rows in [the cancellation review](threading_cancellation.md) and retain those IDs. Four uninitialized-promise combinations depend on the explicit initialization migration in [value](template_promise_value.md) and [void](template_promise_void.md) promise coverage. Use real default-constructed objects once that migration makes the states reachable. Async thread-detach failure handling and the ownership model for a token surviving its source remain held.

**Strengthen TH-AS-S01.** The current active-token test polls readiness without a deadline. Use bounded completion, verify exactly one callback and keep both owners until the worker has finished its final access to the submission record.

**Count.** 15 missing cases (four lifecycle, 11 ordinary) and one existing registration to strengthen. Native execution is pending.
