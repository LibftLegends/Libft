# Config, Observability, and Sink historical reconciliation

Windows-oriented static reconciliation of historical rows in `missing_test_case_count.md` against accepted definitions in `missing_test_atomic_census.md`, module notes, source, and registered `FT_TEST` bodies. No source/tests/builds were changed or run. Net counts are local to these modules; the shared rollup was not edited.

## Config

| Historical row | Historical status | Reconciliation |
|---|---|---|
| FS-L-17 | COVERED | `test_config_data_create_initializes_thread_safety` and `test_config_data_prepare_thread_safety_reinitializes_mutex` assert create/setup/re-setup. |
| FS-L-18 | MISSING | Replace with CFG-L-01 (first-entry value allocation failure) and CFG-L-02 (second-entry value allocation failure after a prior entry/string exists). Each uses a distinctive long value request, confirms the exact first-failure request record, resets the cap before assertions, and compares controller live slots with the pre-parse baseline before controller cleanup. |
| FS-L-19 | PROVISIONAL | Mutex allocation failure seam and exact body need review; `test_config_entry_prepare_thread_safety_initializes_mutex` covers success only. |
| FS-O-24 | COVERED | `test_config_parse_long_physical_line_is_one_entry` and `test_config_parse_line_boundaries_preserve_one_entry`. |
| FS-O-25 | COVERED | `test_config_write_ini_rejects_unrepresentable_entry` asserts rejection and old-file preservation. |
| FS-O-26 | COVERED | `test_config_merge_can_proceed_when_its_optional_index_cannot_be_allocated`. |
| FS-O-27 | Replaced | CFP-W20–23 in the [Config persistence follow-up](config_persistence_boundaries.md) specify independent write and close cases. CFG-O-01 previously handled the INI file-sync path. |
| FS-O-28 | PROVISIONAL | Partial-read failure lacks a deterministic input error seam and matching expected status. |

Accepted CFG-01 is the JSON-writer validation case: `config_write_json` rejects a null key/value before serialization. CFG-O-01 exercises a supported pre-commit durable sync/flush hook and asserts `FT_ERR_IO`, old-target preservation, and staged-temp cleanup. Config has **4 accepted MISSING cases** (CFG-01, CFG-L-01/02, CFG-O-01), in the original slice. FS-L-18 is replaced by two cases. The later persistence review adds 38 cases and replaces FS-O-27.

For CFG-L-01/02, use newline-terminated small INI lines that fit `buffer[512]` and take the direct parse path. A long ordinary value below the buffer limit has request size `N+1 > 8*sizeof(config_entry)` and larger than earlier requests; `config_entries_internal.hpp` reserves eight entries initially. Preflight the same fixture without the cap. Under the cap, assert the first failure record is exactly `{size=N+1, limit=N, error=FT_ERR_NO_MEMORY, phase="allocation limit"}`. Capture live controller slots before ending the controller, reset the cap before assertions, and require cleanup to restore the pre-parse slot count.

## Observability

| Historical row | Historical status | Reconciliation |
|---|---|---|
| OBS-L1 | COVERED | `test_observability_file_counters_and_trace_hook` resets before use and asserts file counter values. |
| OBS-L2 | COVERED | `test_observability_networking_socket_counter` asserts exact networking counts after reset. |
| OBS-L3 | COVERED | `test_observability_parser_memory_source_counter` asserts parser operation/byte counts after reset. |
| OBS-L4 | COVERED | File counter test installs, observes, and clears the hook; it does not assert post-clear non-delivery. |
| OBS-L5 | COVERED | `test_observability_error_context_set_and_clear` checks populated then cleared context values. |
| OBS-L6 | MISSING | Replace one-for-one with a reset-after-activity test: record two modules, reset one, assert all its counters are zero and the other module retains its counts. Keep both postconditions in one case for the reset operation. |
| OBS-L7 | MISSING, held | Replacement/clear during in-flight emit remains unresolved; keep the historical parent and do not accept speculative children. |
| OBS-O1 | COVERED | `test_observability_error_context_rejects_invalid_arguments` covers null context/module/operation. |
| OBS-O2 | MISSING, held | Empty/null optional borrowed-field behavior remains unresolved; keep the historical parent and do not accept speculative children. |

OBS-01 is the `observability_get_counters` null-output guard. Together with one OBS-L6 reset/isolation case there are **2 accepted MISSING cases**; OBS-L6 is one-for-one with its parent and OBS-L7/O2 remain held. Net accepted change: **+1**. Existing counter test bodies reset only before recording; metric aliases are not counted separately.

## Sink

The Sink author had finished before this section was written; [sink.md](sink.md) remains the detailed source/body ledger.

| Historical row | Historical status | Reconciliation |
|---|---|---|
| SNK-L1 | COVERED | `test_sink_clear_is_idempotent_and_reusable` checks empty/repeated clear, record-after-clear, and final empty/out-of-range behavior. |
| SNK-O1 | COVERED | `test_sink_rejects_null_message` and `test_sink_reports_invalid_arguments_and_out_of_range` assert the named invalid-input results. |
| SNK-O2 | COVERED | `test_sink_copies_counted_messages_and_keeps_existing_pointers_stable` checks counted copy, caller mutation independence, pointer stability across growth, and oversized input. |
| SNK-O3 | MISSING, held | Preserve as HELD-MISSING: embedded-NUL support is unsettled because public retrieval is a C string. |
| SNK-O4 | PROVISIONAL | Keep provisional, split in the Sink note as SNK-O4a (record count/records survive allocation failure) and SNK-O4b (message/pointer state survives failure). No safe deterministic allocation seam/rollback contract exists. |

SNK-S01 is zero-length counted-message recording/retrieval, a separate source-backed behavior; it does not replace SNK-O3. Sink adds **1 accepted MISSING** (+1 net), plus 1 held historical MISSING and 2 provisional children of SNK-O4. The empty C-string overload delegates to the same zero-length path and is not another case.

## Net summary

| Module | Historical MISSING rows | Accepted MISSING cases | Held historical rows | Net accepted change |
|---|---:|---:|---|---:|
| Config | 2 | 4 | FS-O-27 was later replaced by CFP-W20–23 | +3 |
| Observability | 3 | 2 | OBS-L7 and OBS-O2 | +1 |
| Sink | 1 | 1 | SNK-O3 | +1 |
| **Combined** | **6** | **7** | **4** | **+5** |

The combined count does not edit or replace either shared report's global total.
