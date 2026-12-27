# Compatebility stack traces and syslog

See the [stack trace and syslog results](compat_diagnostics_batch.md) for current Compatebility test coverage.

This review adds **33 ordinary MISSING cases** and **three existing-body corrections**. The case counts exclude the already tracked Debug wrapper and Logger sink cases. No historical MISSING rows are retired.

The [stack-trace backend](../../Modules/Compatebility/Compatebility_stack_trace.cpp) and [syslog backend](../../Modules/Compatebility/Compatebility_syslog.cpp) were matched to the [symbolization tests](../../Test/Test/test_debug_symbolization.cpp), [Logger syslog tests](../../Test/Test/test_logger_syslog.cpp), and the [Logger syslog adapter](../../Modules/Logger/logger_syslog.cpp). Use scripted native calls or fixture-owned file streams for failure tests. POSIX cases have source and test-body evidence only under the current Windows-only execution requirement.

## Stack capture and printing

Capture tests should seed the destination and check which entries were written. Stubbed frame values are opaque, and the tests never dereference them.

| ID | Test and assertion |
|---|---|
| CDI-01 | Pass null storage with nonzero capacity. Assert zero frames and no native capture. |
| CDI-02 | Pass live storage with zero capacity. Assert zero frames, unchanged storage, and no native capture. |
| CDI-03 | Pass a POSIX skip count at the internal capture limit. Assert zero frames and no native capture. |
| CDI-04 | Ask for more POSIX frames than the internal capture limit allows after a nonzero skip. Assert the native request is capped and copying starts after the skipped prefix. |
| CDI-05 | Return a POSIX capture result equal to the skip count. Assert zero copied frames and unchanged storage. |
| CDI-06 | Return zero from native POSIX capture after valid preflight. Assert zero copied frames and unchanged storage. |
| CDI-07 | Give the Windows capture shim capacity above the native result-width limit. Assert it receives the capped count. The shim records the count without writing to the placeholder buffer. |
| CDI-08 | Give the Windows capture shim a skip count above the native input-width limit. Assert it receives the capped skip count. |
| CDI-09 | Print with a valid stream but zero frame count. Assert an empty stream and no symbolizer call. |
| CDI-10 | On macOS, return null from `backtrace_symbols`. Assert each caller-owned frame has an indexed raw-address line in output. |
| CDI-11 | On macOS, return an allocated native symbol list. Assert the ordered symbol lines and one release of the returned list. |

The existing Linux printing body verifies ordering across a batch boundary. **CDI-S01** adds an assertion that the intentionally unresolved frame is printed as a raw address. The existing assertion counts the indexes regardless of whether symbolization or pointer fallback was used.

The [Debug trace follow-up](debug_trace_followup.md#compatibility-ownership) adds seven compatibility capture/renderer cases and aliases four apparent gaps back to CDI-01/02/03/09.

## Symbolizer failures and cleanup

Use synthetic helper output, a spawn result stub, or DbgHelp stubs. Keep the tests independent of installed symbol files and the environment. Set native-call fixtures before a child first uses cached executable metadata or DbgHelp initialization.

| ID | Test and assertion |
|---|---|
| CDI-12 | Make Linux `dladdr` fail. Assert not found, empty terminated output strings, and no helper launch. |
| CDI-13 | Fail Linux pipe creation before acquiring descriptors. Assert system error and no descriptor close or spawn attempt. |
| CDI-14 | Fail Linux `fdopen` after pipe creation. Assert system error, both descriptors closed exactly once, and no spawn attempt. |
| CDI-15 | Fail initialization of Linux spawn actions. Assert system error, close of both pipe resources, and no destroy call for an uninitialized action object. |
| CDI-16 | Fail adding the Linux stdout duplication action after actions initialize. Assert the specific call was reached, the action object was destroyed, both pipe resources were closed, and no child launched. |
| CDI-17 | Return `ENOENT` from Linux spawn after pipe and actions succeeded. Assert not found and cleanup without calling wait. |
| CDI-18 | Feed a Linux helper stream that has a symbol line and immediate EOF where the location line belongs. Assert not found with empty caller buffers, stream close, and child wait. |
| CDI-19 | Feed a Linux helper line longer than the internal buffer and follow it with a complete second frame. Assert the long line is drained and the following frame still receives its matching symbol and location. |
| CDI-20 | Make Linux child wait return `EINTR` after the helper output is consumed, then succeed. Assert the same child is waited on again. |
| CDI-21 | Fail Windows `SymInitialize` after selecting the DbgHelp path. Assert not found, empty buffers, and no symbol or line lookup. |
| CDI-22 | Fail Windows `SymFromAddr` after successful initialization, with no source line available. Assert a terminated raw-address symbol and empty location. |
| CDI-23 | Force the Windows helper to return an incomplete result for a fixture-owned executable frame. Assert its pipe closes and the symbol is then resolved through DbgHelp. |
| CDI-24 | Return a macOS symbol name with one leading underscore through the native lookup shim. Assert it is removed, with an empty source location. |

The Debug wrapper directly delegates argument validation, so its five guard cases cover the same boundary. Small-buffer Debug cases remain assigned to Debug. The existing Windows concurrent test verifies consistent text across calls. **CDI-S02** makes it prove which executable lookups were served by the cache and which lookups reached the DLL fallback using isolated fixtures and call counters.

The Windows path dispatches the symbolizer through a shell and resolves its name through the process environment. Review direct launch with a trusted binary and explicit arguments. Linux invokes the helper with argument vectors but still resolves it through the process environment. Both paths consume helper output without validating a successful child exit. Confirm how the diagnostic should report failed or incomplete helper execution before adding child-exit regression assertions. These are source findings. No subprocess behavior was reproduced in this pass.

## Syslog ownership and native calls

Use a child or stack-scoped native sink shim to capture calls without writing to system logs. Intercept the specific nothrow array allocation for allocation tests. The identifier buffer uses C++ allocation, so a CMA limit cannot drive that branch.

| ID | Test and assertion |
|---|---|
| CDI-25 | Open a nonempty identifier with the Windows backend. Assert its unsupported-type status. The Logger integration checks only the adapter's generic failure. |
| CDI-26 | Fail identifier allocation in the initial POSIX open. Assert no-memory and no native open call. |
| CDI-27 | Fail identifier allocation during a POSIX replacement. Assert no-memory, no native reconfiguration calls, and intact previous identifier. |
| CDI-28 | Start POSIX syslog with a null identifier on a fresh instance. Assert native open receives null and no close is issued first. |
| CDI-29 | Open the default POSIX identifier a second time without closing. Assert there is no second native open or close. |
| CDI-30 | Reopen POSIX syslog with an equal non-null identifier from distinct caller storage. Assert there is no second identifier allocation or native open. |
| CDI-31 | Replace a non-null POSIX identifier with the default. Assert the native close happens before reopening with a null identifier. |
| CDI-32 | Close a configured POSIX instance and reopen with the same identifier. Assert the second open calls the native backend and owns a new allocation. |
| CDI-33 | Forward a message containing literal percent characters. Assert the shim receives a fixed format and the original message as data. |

**CDI-S03** strengthens the existing Logger ownership body by recording the identifier at the simulated native logging call after caller storage is mutated. The existing sink status is always success for a non-null message and cannot show which identifier the backend used. The existing replacement and removal test covers sink registry identity and counts. Keep teardown-at-process-exit behavior on the fixture backlog until static destruction order is deterministic for the native shim.
