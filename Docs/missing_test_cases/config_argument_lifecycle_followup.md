# Config public lifecycle-class argument follow-up

Native-Windows static audit of public Config declarations, their implementation, existing Config tests, and the current Config missing-test ledgers. No source, tests, builds, or rollups were changed or run.

## Public lifecycle-class argument cases

| ID | Public operation and argument position | Independent setup and expected assertions |
|---|---|---|
| — | No verified incremental cases. | `config.hpp` exposes only free functions over `config_data`, `config_entry`, C strings, callbacks, and opaque `void *` user data. Both Config structs are plain public-field structs, not lifecycle classes. No public Config operation accepts a lifecycle-class object or reference as an argument, so the requested distinct uninitialised/destroyed argument cases with other arguments and an initialized receiver do not apply to this module. |

## Source and test reconciliation

- `config_data_create`, `config_data_prepare_thread_safety`, `config_data_teardown_thread_safety`, and `config_data_free` operate on the plain `config_data` struct. Their lifecycle ownership is pointer-based; there are no class `initialize`, `move`, or `destroy` receiver methods to test here.
- `config_entry_prepare_thread_safety`, `config_entry_teardown_thread_safety`, `config_entry_lock`, and `config_entry_unlock` likewise operate on the plain `config_entry` struct and primitive output state.
- `config_parse`, `config_load_env`, `config_load_file`, `config_reload_file`, `config_merge`, and `config_watch_file` return pointers. `config_watch_file` takes a callback and opaque user data, neither a lifecycle-class argument.
- Existing `test_config.cpp` covers the Config struct factories, synchronization, writing, parsing, merge, and watcher factory paths. It contains no Config lifecycle-class argument methods or argument-state scenarios to extend.
- The existing Config ledgers (`config.md`, `config_persistence_boundaries.md`, and `config_merge_environment_watch.md`) enumerate parser, writer, merge, environment, and watcher gaps. None describes a Config lifecycle-class argument API; this audit adds no overlapping cases.

## Special lifecycle rules and count

No Config-specific explicit copy/move helper or destroyed-source propagation rule is present because Config declares no lifecycle classes. No output-initializing lifecycle argument exception applies. **Incremental physical test rows: 0.**
