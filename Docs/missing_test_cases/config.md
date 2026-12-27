# Config test census (Windows)

[Verified Config results and case index](config_implementation_batch.md) cover all 119 planned additions. The original review findings below describe the pre-test state.

Static reconciliation of the historical Config rows and accepted atomic cases against source and current `FT_TEST` bodies. No source, tests, or builds were changed or run.

## Accepted cases

| ID | Independent test setup | Evidence and expected assertions |
|---|---|---|
| CFG-01 | One-entry JSON config with a key and null value passed to `config_write_file`. | `config_write_json` explicitly returns `FT_ERR_INVALID_ARGUMENT` before serialization or replacement. `test_config_write_json_round_trip` uses complete entries; `test_config_write_ini_rejects_unrepresentable_entry` covers the INI branch only. Assert rejection and destination preservation. |
| CFG-L-01 | A small valid INI file with one entry whose value allocation request is distinctive; cap that exact request. | Immediately before the capped parse, clear `g_cma_malloc_failure_for_test`; immediately after it returns, copy the record before any further CMA operation. Assert the record is `{size=N+1, allocation_limit=N, error=FT_ERR_NO_MEMORY, phase="allocation limit"}`. Reset the cap before assertions. The one-line direct parse fails while forming the first entry; cleanup returns controller live slots to baseline. Then retry with no cap, assert the entry/value, free it, and only then end the controller. |
| CFG-L-02 | A small valid INI file with a short first entry and a second entry whose value allocation request is distinctive; cap that exact request. | Both newline-terminated lines fit `buffer[512]` and take the direct parse path. Immediately before the capped parse, clear `g_cma_malloc_failure_for_test`; immediately after return, copy the record before any further CMA operation. Assert it identifies the second value's `N+1` request and cap `N`, with allocation-limit/no-memory. Reset the cap before assertions. The error stops the parse loop and top-level cleanup frees the already-owned first entry; compare controller live slots to baseline before controller cleanup. Then retry without the cap, assert both expected entries/values, free the config, and only then end the controller. |
| CFG-O-01 | Prepare an existing `.ini` destination and a valid config, inject `cmp_file_sync` failure, then call `config_write_file`. | INI writing calls `file_replace_safe`; the sync hook fails the staged-file sync before commit. Assert `FT_ERR_IO`, old destination bytes remain, and the staged sibling is removed. This is the deterministic pre-commit flush path; it does not simulate native `FlushFileBuffers` failure. |

For CFG-L-01/02, choose a long ordinary value below the 512-byte line buffer with request size `N+1 > 8*sizeof(config_entry)` and larger than every earlier CMA request. `config_entries_internal.hpp` initially reserves `8*sizeof(config_entry)`. The INI parser breaks its read loop when `config_parse_line` returns an error, then calls `config_data_free` before returning null. The CMA failure record in `cma_internal.hpp` is a thread-local **last-failure record**, not a first-failure counter: clear it immediately before the capped parse and copy it immediately after that call, before any other CMA action can overwrite it. Reset the allocation cap before assertions, compare `controller.allocation_slots` against its captured pre-parse baseline before `test_cma_failure_controller_end`, then perform one no-cap retry, verify values, free the returned config, and end the controller. `test_template_bitset.cpp::test_ft_bitset_maximum_size_reports_allocation_failure` demonstrates failure-record clearing/capture, cap reset, and retry ordering.

## Historical grouped MISSING rows

| ID | Reconciliation |
|---|---|
| FS-L-18 | Replace with CFG-L-01 and CFG-L-02. They test distinct cleanup states: failure before the first entry exists, and failure after a prior entry has been fully owned. No previous Config FT_TEST body asserted either injected parse failure. |
| FS-O-27 | Replaced by CFP-W20–23 in the [persistence follow-up](config_persistence_boundaries.md). CFG-O-01 independently covers staged-file sync. The write and close cases specify the missing fixtures. |

FS-L-19 (entry mutex allocation failure) and FS-O-28 (partial read failure) remain PROVISIONAL.

## Covered rows and related scope

- FS-L-17: `test_config_data_create_initializes_thread_safety` and `test_config_data_prepare_thread_safety_reinitializes_mutex` cover create/setup/re-setup.
- FS-O-24: `test_config_parse_long_physical_line_is_one_entry` and `test_config_parse_line_boundaries_preserve_one_entry` cover line bounds.
- FS-O-25: `test_config_write_ini_rejects_unrepresentable_entry` checks rejection and preservation of old contents.
- FS-O-26: `test_config_merge_can_proceed_when_its_optional_index_cannot_be_allocated` covers the optional index fallback.
- `test_config_watch_file_creates_watcher_for_file_directory` proves the success factory path and teardown only. File Watch lifecycle/API cases remain in that module's ledger; no watcher alias is added here.

This slice contributes four accepted cases, including the two successors to FS-L-18. The [persistence follow-up](config_persistence_boundaries.md) added 38 cases and replaces FS-O-27. The [merge, environment and watcher review](config_merge_environment_watch.md) adds 37 for a module total of 79.
