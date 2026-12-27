# Config reload, environment and watcher follow-up

[Verified Config results and case index](config_implementation_batch.md) cover all 119 planned additions. The original review findings below describe the pre-test state.

The [runtime aliases](../../Modules/Config/config_runtime.cpp), [environment importer](../../Modules/Config/config_parse.cpp) and [watcher](../../Modules/File/file_watch.cpp) establish the specific boundaries below. The [existing Config tests](../../Test/Test/test_config.cpp) already have single-reload and watcher creation bodies. The [CFP-S01 verification](config_persistence_boundaries.md#existing-evidence-that-needs-repair) confirms these tests link to the production runtime.

## Reload

| ID | Independent case | Expected outcome |
|---|---|---|
| CFR-01 | Reload after replacing file contents | Load a test-owned INI file, replace the contents with a different value on the same path, then reload. Assert the two results retain independent snapshots. |
| CFR-02 | Reload after removing the file | Load a valid file, remove the fixture file and call reload. Require null and the original snapshot still readable and caller-owned. |
| CFR-03 | Reload null path | Pass null to the actual alias. Require null before opening a file. |
| CFR-04 | Reload current JSON values | Load a small JSON file, write one updated scalar to that same test-owned path, then reload. Assert the new value and the retained independent old value. |

## Environment

Use a scoped source returning only a bounded static list of synthetic entries. No host environment values are needed. Observe exact allocator ordinals and check live ownership before resetting test-controller state. The outer `pt_mutex` uses global nothrow new, and plain mutex native storage uses nothrow new for `std::mutex` plus a one-shot test flag. For the later native failure, arm the flag at the chosen successfully observed outer allocation or add a narrow entry-mutex seam. A flag armed before the call would fail the owner mutex.

| ID | Independent case | Expected outcome |
|---|---|---|
| CFER-01 | Environment source unavailable | Have the scoped fixture return a null source pointer. Require a non-null empty config with its owner mutex, distinct from a populated source such as the current host environment. |
| CFER-02 | Environment order across entries | Supply two distinct, short synthetic key/value entries in a known order. Assert exact entry count, order, independent strings and both initialized entry mutexes. |
| CFER-03 | Initial owner allocation fails | Deny the exact allocation for the result config before consulting the synthetic source. Require null, zero source calls and no live slots. |
| CFER-04 | Outer owner mutex allocation fails | Allow the result owner record and deny the following plain mutex object allocation before reading the environment. Require null and release of the record. |
| CFER-05 | Native owner mutex initialization fails | Use the native plain mutex allocation flag before import. Require flag consumption by owner creation, no environment source query, and complete rollback. |
| CFER-06 | First entry outer mutex allocation fails | Allow owner setup, the one-entry array and both first strings. Deny only the first entry's plain mutex allocation. Require null and release of both strings and the already created owner. |
| CFER-07 | Later entry outer mutex allocation fails | Use two short entries, letting the first entry complete with its mutex. Deny only the second entry's plain mutex object allocation after its key and value succeed. Require the entire staged configuration be released. |
| CFER-08 | Later entry native mutex allocation fails | Use two synthetic entries and arm the one-shot native mutex fault only after the second entry's outer mutex request succeeds. Require the second mutex setup to consume it, and verify both entries' ownership is cleaned before fixture teardown. |

## Watcher

Use only a private ordinary temporary directory and scoped test-build observers. To identify the exact stage, count native start, stop and context release for the same object. Scope CMA denial to the indicated allocation, and do not claim a generic cap reached it. Close real resources once and stop callback delivery before destroying fixture state.

| ID | Independent case | Expected outcome |
|---|---|---|
| CFWR-01 | Watcher path-copy allocation fails after initialization | Use a test-owned regular directory path. Permit dirname creation, watcher allocation and backend context initialization. Deny only the realloc for assigning the directory to the live watcher path. Require null and disposal of the backend context and directory string. |
| CFWR-02 | Native watcher start fails after valid path copy | Let dirname and watcher initialization succeed for a real temporary directory. Inject one backend start failure. Require null, one backend destroy, and no worker launch. This scopes the direct backend error apart from the missing-parent case. |
| CFWR-03 | Worker launch setup fails after watcher start | Allow backend start for a real test directory, then deny the first thread-start payload allocation using the scoped hook after backend start. Require the nonjoinable path to stop the started backend and factory cleanup to release all owned objects. |
| CFWR-04 | Watcher forwards user data from the containing directory | Use a filename in a controlled temporary directory and a callback recording only the test's own event and user-data identity. Create a test-owned sibling file, wait for the bounded notification, then stop and destroy the watcher. Verify the callback saw exactly the supplied marker for the matching event. |

The [prior environment and watcher review](config_merge_environment_watch.md) already accounts for the empty terminated environment list, copied key/value allocation faults, dirname allocation, watcher object allocation, and backend context allocation. These rows add separate behavior or fault stages. **Count.** 16 additional cases, comprising seven ordinary outcomes and nine ownership failure cases. Runtime verification is pending.
