# System_utils health registry and locale helpers

[Verified cases and platform coverage](system_utils_implementation_batch.md) are recorded separately from this original audit.

[Updated Windows verification and case index](advanced_case_index.md) covers 82 Advanced and eight System_utils locale cases. The original review or batch notes follow.

This review adds **18 MISSING cases** (three health-registry lifecycle, 15 ordinary) and **two existing-body corrections**, with no historical MISSING retirements. The [health registry](../../Modules/System_utils/System_utils_health.cpp) and [locale helpers](../../Modules/System_utils/System_utils_locale.cpp) were matched to the [health tests](../../Test/Test/test_system_utils_health.cpp), [locale tests](../../Test/Test/test_system_utils_locale.cpp), and [additional direct guards](../../Test/Test/test_system_utils_additional_coverage_2.cpp).

## Health registry

Use an isolated registry fixture or cleanup that clears its entries before any callback context expires. Observe the actual allocation or other selected failure site. For bulk tests, check the exact callback order and count. The current bodies cover basic invalid arguments, duplicate names, result capacity, successful result publication, one callback failure, result-name allocation failure, and clearing the registry while running an inline snapshot.

| ID | Test and assertion |
|---|---|
| SHL-01 | Fail the shared entry allocation before copying the registration name. Assert registration fails, that name remains absent, and a later registration succeeds. |
| SHL-02 | Allocate the shared entry and fail copying its owned name. Assert the entry is released, no registration is published, and retry succeeds. |
| SHL-03 | Let the entry and name initialize, then fail growth of the registry vector. Assert the pending entry's allocations are released and all prior registrations remain callable in order. |
| SHL-04 | Pass null to single-check execution with a live result. Assert failure without a callback or change to the result. The existing named miss uses non-null input. |
| SHL-05 | Unregister a non-null name that is absent while a different entry is present. Assert failure and successful execution of the unchanged entry. |
| SHL-06 | Run more than eight checks and verify that the heap-backed snapshot executes every callback once in registration order. |
| SHL-07 | Fail heap-backed snapshot allocation with more than eight checks registered. Assert failure before callbacks and successful retry with all registrations intact. |
| SHL-08 | Let the callback initialize its detail and the result name initialize successfully, then fail only the result detail copy. Assert failed health state, no-memory, and the callback ran once. |
| SHL-09 | Include a failing callback before a second check in a bulk run. Assert failure, verify the follow-on callback was not invoked, and verify that the published count describes the registered snapshot size. |
| SHL-10 | During bulk execution, let a callback add a new registration. Assert the current run never visits that new entry and a subsequent run sees it. Use a one-shot callback so the subsequent run performs no second registration. |

SHL-01 through SHL-03 cover lifecycle rollback. **SHL-S01** extends the existing result-name failure test to verify the result name's failed lifecycle state before fixture repair and to verify the detail state independently. The current test already proves one allocation was denied after the callback ran.

The bulk function reports the snapshot size even when it stops at the first failing callback and leaves later result slots untouched. Clarify whether the documented count should describe registrations or populated results. The snapshot retains shared entry objects, but callback context remains a borrowed pointer. Callers need an ownership contract for unregistering while a snapshot is running. Callback exceptions have no translation in the registry and remain a separate API contract question.

## Locale helpers

The current tests cover default comparison and case folding, malformed locale names, aliased output at short and long lengths, and an exact short-output reallocation failure. Run cases involving environment locale in a scoped fixture or child. Use the classic locale or a scripted locale implementation for deterministic expectations.

| ID | Test and assertion |
|---|---|
| SHL-11 | Pass a null right operand with a valid left operand and result sentinel. Assert failure and unchanged result. |
| SHL-12 | Pass an empty locale name explicitly and supply fixture-supported environment facets. Assert the environment locale is selected and comparison matches its independent collate result. |
| SHL-13 | Fail environment-locale selection with the handled runtime error. Assert comparison still succeeds using the classic locale and matches a classic-facet oracle. |
| SHL-14 | Fold text whose length is exactly the stack-buffer capacity. Assert the stack-buffer path runs and returns every lowercase byte. |
| SHL-15 | Fold text one byte above the stack-buffer capacity. Assert the temporary string path runs and returns every lowercase byte. |
| SHL-16 | Force allocation of the long temporary transformed string to fail before assignment. Assert failure and unchanged prior output. Verify the temporary allocation rather than denying final string growth. |
| SHL-17 | Successfully allocate and transform a long temporary string, then fail final output growth. Assert failure and unchanged prior output. The current exact reallocation test uses 78 bytes and therefore exercises the short path. |
| SHL-18 | Warm one named locale in a fixture thread, then use a different named locale in another thread. Assert both cached facet owners stay valid for their respective repeated compare or fold calls. |

**SHL-S02** makes the existing named-locale body report whether it exercised a supported non-classic locale. The classic C branch bypasses the named-locale cache, and the body can pass when every non-classic locale is unavailable. Use a fixture with recorded cache-construction evidence for the non-classic behavior.
