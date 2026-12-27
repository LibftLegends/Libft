# Config broader source and test review

[Verified Config results and case index](config_implementation_batch.md) cover all 119 planned additions. The original review findings below describe the pre-test state.

The broader review is complete. Config has 119 independently specified missing cases, including 45 ownership/lifecycle and 74 ordinary cases. Two existing-test or linkage repairs are already tracked separately. All 119 additions passed the focused Windows run.

| Slice | Added cases | Ownership/lifecycle | Ordinary |
|---|---:|---:|---:|
| [Parser and entry ownership](config_parse_entry_followup.md) | 7 | 3 | 4 |
| [INI parse failure stages](config_parse_failure_stages.md) | 8 | 4 | 4 |
| [Merge and writer follow-up](config_merge_io_followup.md) | 9 | 2 | 7 |
| [Reload, environment and watcher](config_runtime_followup.md) | 16 | 9 | 7 |
| **Broader review additions** | **40** | **18** | **22** |

The earlier [Config inventory](config.md), [persistence review](config_persistence_boundaries.md), and [merge, environment and watcher review](config_merge_environment_watch.md) supply 79 cases. The cumulative delta is +117. The [public argument review](config_argument_lifecycle_followup.md) found Config passes plain owner records and values, with separate pointer ownership contracts. Lifecycle-class argument abort cases therefore do not apply to these interfaces.

## Source and fixture findings

- CPE-L03 reproduced the leak on a generic table-lock failure and verified the cleanup fix under exclusive ownership. [Teardown case](config_parse_entry_followup.md)
- [CFP-S01](config_persistence_boundaries.md#existing-evidence-that-needs-repair) is verified. The Config tests now link to the production save, reload and watcher functions.
- Entry mutex failures require an observer at the particular entry allocation. An early native mutex failure can be consumed by the configuration owner. For parser I/O failures use a stream-error fixture with an observable read boundary, so clean EOF cannot satisfy the error assertion. [INI parse failure stages](config_parse_failure_stages.md) and [runtime follow-up](config_runtime_followup.md)
