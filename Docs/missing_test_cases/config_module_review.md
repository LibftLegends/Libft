# Config broader source and test review

The broader review is complete. Config has 119 independently specified missing cases, including 45 ownership/lifecycle and 74 ordinary cases. Two existing-test or linkage repairs are already tracked separately. Implementation and native Windows verification are pending.

| Slice | Added cases | Ownership/lifecycle | Ordinary |
|---|---:|---:|---:|
| [Parser and entry ownership](config_parse_entry_followup.md) | 7 | 3 | 4 |
| [INI parse failure stages](config_parse_failure_stages.md) | 8 | 4 | 4 |
| [Merge and writer follow-up](config_merge_io_followup.md) | 9 | 2 | 7 |
| [Reload, environment and watcher](config_runtime_followup.md) | 16 | 9 | 7 |
| **Broader review additions** | **40** | **18** | **22** |

The earlier [Config inventory](config.md), [persistence review](config_persistence_boundaries.md), and [merge, environment and watcher review](config_merge_environment_watch.md) supply 79 cases. The cumulative delta is +117. The [public argument review](config_argument_lifecycle_followup.md) found Config passes plain owner records and values, with separate pointer ownership contracts. Lifecycle-class argument abort cases therefore do not apply to these interfaces.

## Source and fixture findings

- In the generic table-lock failure branch, `config_data_free` releases the outer record and returns before freeing owned entries. Verify complete cleanup with an exclusive, single-threaded fixture and scoped lock error. [Teardown case](config_parse_entry_followup.md)
- The existing test shim defines the same save, reload and watcher symbols as the production Config runtime. Verify the actual link target and repair the linkage before using those test bodies as runtime evidence. [CFP-S01](config_persistence_boundaries.md#existing-evidence-that-needs-repair)
- Entry mutex failures require an observer at the particular entry allocation. An early native mutex failure can be consumed by the configuration owner. For parser I/O failures use a stream-error fixture with an observable read boundary, so clean EOF cannot satisfy the error assertion. [INI parse failure stages](config_parse_failure_stages.md) and [runtime follow-up](config_runtime_followup.md)
