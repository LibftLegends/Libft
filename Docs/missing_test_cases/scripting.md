# Scripting missing-test census

**All planned Scripting cases passed.** See the [Scripting results](scripting_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

Windows source and registered `FT_TEST` body review, 2026-12-07. One independently runnable lifecycle/ownership gap is retained. No test, code, or build was changed or run. Review covered `scripting_engine` ownership and existing engine tests; no raw object fixtures are proposed.

## Confirmed missing case

| ID | Status | Independent setup | Expected assertions / evidence |
|---|---|---|---|
| SCR-L01 | MISSING | Initialize two engines and give each an owned literal result via `execute`; save each engine's `_result_string`, then move the source into the already initialized destination. | Assert success, destination `_result_string` is the source's saved storage and contains the source literal, source `_result_string` is null, and destination destruction clears its result storage. This uses the same direct ownership observables already used by the registered test. `scripting_engine::move` first destroys destination state (deleting its result buffer), copies source ownership, clears source ownership, then destroys the source. `test_scripting_engine_owns_literal_results_from_immediate_execution` exercises moving an owned source result into a default destination, so it does not cover replacement of initialized destination-owned storage. |

## Historical grouped baseline and retirements

The full historical module entries are in [`missing_test_case_count.md`](../missing_test_case_count.md#scripting). Its Scripting MISSING rows are SC-L06, SC-L07, and SC-O06 through SC-O12. SC-L05 is marked COVERED by `test_scripting_engine_owns_literal_results_from_immediate_execution` and `test_scripting_engine_keeps_native_owned_string_results_borrowed`; those assert source result lifetime/move semantics with a default destination, not cleanup of a pre-existing initialized destination result buffer.

- Retired exact historical MISSING parents: **none**. SCR-L01 adds the initialized-destination ownership pairing; it does not retire SC-L06, SC-L07, or SC-O06–SC-O12.
