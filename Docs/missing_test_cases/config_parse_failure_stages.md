# Config INI parse failure stages

[Verified Config results and case index](config_implementation_batch.md) cover all 119 planned additions. The original review findings below describe the pre-test state.

These cases follow the [INI parse entry point](../../Modules/Config/config_parse.cpp) and existing [Config tests](../../Test/Test/test_config.cpp). The earlier [Config inventory](config.md) covers exact first and later value allocation failures. The new cases fail different stages and preserve the parser's pointer return contract.

Use valid, private temporary fixture files. For the stream failures, stage a test-only seam that supplies both the selected read result and the observed stream error indicator. Returning null from the read seam alone would falsely emulate clean EOF. Observe the actual close exactly once and use a real incomplete buffer prefix for the pending-line case. For allocation failures, compare the exact request and live allocations before any fixture reset; use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp).

| ID | Independent case | Exact outcome |
|---|---|---|
| CPS-O01 | Valid nonempty path to a missing regular file | Require a null result before config owner allocation. Use a private absent leaf. Existing null-filename coverage stops before open. |
| CPS-O02 | Stream error before first assignment | After opening a valid fixture stream, inject first-read failure and a positive stream error indicator. Require null, one close and release of the empty allocated config. |
| CPS-O03 | Stream error after one completed assignment | Read the first complete line normally and fail the next read. Report stream error, require null, release of the previous entry and one close. |
| CPS-O04 | Stream error inside a pending physical line | Let the first chunk of a valid long assignment populate the pending line buffer, then report a stream error. Require null, no consumption of the truncated pending assignment, and release of line storage and the config. |
| CPS-L01 | Section header name allocation fails | Use a named section followed by a short valid entry. Deny only the first section-name copy using its distinctive request size. Assert null and release of the stream and owner. |
| CPS-L02 | Entry’s copied section fails after key/value setup | Read a named section successfully, then deny only its per-entry copy after both field strings have been allocated. The header and entry strings request the same length, so use allocation ordinal after a successful header rather than a size cap alone. |
| CPS-L03 | Outer mutex allocation fails on a later parsed entry | Let the owner and first short entry succeed. Deny the second entry's outer mutex request after the second key and value have been copied. Require null, partial-field cleanup and release of the previous completed entry. |
| CPS-L04 | Native mutex allocation fails on a later parsed entry | Let the owner and first entry succeed. Permit the second entry mutex object, then arm the one-shot native plain mutex failure before its initialization. Verify consumption at that entry, null result, and complete cleanup. |

These cases enumerate the public partial-read and per-entry mutex paths previously held by FS-O-28 and FS-L-19. Those baseline rows were provisional. **Count.** Eight incremental cases, including four ownership failure cases and four ordinary outcomes.
