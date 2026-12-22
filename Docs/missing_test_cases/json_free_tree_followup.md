# JSON free tree and thread safety follow-up

## Scope and evidence

Static inventory of the registered JSon test bodies and the free tree API in `json.hpp`, `json_parsing.cpp`, `json_create_item.cpp`, and `json_thread_safety.cpp`. The existing JSON reader test verifies one item cleanup on a constructor allocation failure; reader/writer bodies exercise ordinary cleanup as incidental teardown. `json_owner_broader_followup.md` covers `json_document` ownership and does not establish free tree API resource balance. Stream reader helpers and the `json_document` wrapper are outside this inventory.

`json_free_items` walks an item chain, releases key/value text and optional big-number state, disables each item mutex, and deletes each node. `json_free_groups` takes the global group-list lock and recursively frees each group's items and mutex. Group/item constructors initialize native recursive mutexes. Schema/schema-field mutex helpers use the same staged allocation pattern. The test-only seam `pt_recursive_mutex_fail_native_allocation_for_test` deterministically fails the native mutex allocation after the wrapper exists.

## Independently runnable cases

| ID | Case | Safe setup and assertion | Current disposition |
| --- | --- | --- | --- |
| JFT-01 | Free a short item chain and balance owned resources | Build two ordinary items, link them with `json_add_item_to_group` on an ordinary group, record CMA allocation/free statistics after setup, call `json_free_items(group->items)` once, null the head before freeing the group, and assert item text allocations and node/mutex resources are released. Use no retained aliases afterward. | MISSING. Existing tests clean up parsed lists but do not assert item-tree resource balance. |
| JFT-02 | Free a short multi-group tree and balance nested resources | Build two groups with one item each, append them to one list, then call `json_free_groups` once. Assert allocation/free balance for both group names, item key/value buffers, and native mutex resources. | MISSING. Ordinary JSON cleanup is incidental; no registered body checks the complete tree's balance. |
| JFT-03 | Null free helpers are harmless | Call `json_free_items(nullptr)` and `json_free_groups(nullptr)` independently; require no resource/stat change. | MISSING. No focused body registers null cleanup behavior. |
| JTS-01 | Group mutex native allocation failure is retryable | Construct a group, enable `pt_recursive_mutex_fail_native_allocation_for_test` only around `json_group_enable_thread_safety`, reset the flag before assertions, require `FT_ERR_NO_MEMORY` and `is_thread_safe == FT_FALSE`, then retry successfully and disable/free the group. | MISSING. Constructor-created groups normally already have a mutex; use a zeroed test fixture or disable first so the intended API call consumes the seam. |
| JTS-02 | Item mutex native allocation failure is retryable | Use a constructed item with its mutex disabled; inject the one-shot native failure around `json_item_enable_thread_safety`, then require no published mutex and successful retry. Clean up the item once. | MISSING. No JSON test exercises the item helper's native failure rollback. |
| JTS-03 | Schema and field mutex native failures roll back independently | In separate registrations, initialize a valid schema and a valid field with safety disabled; inject one native allocation failure for the selected enable helper. Require `FT_ERR_NO_MEMORY`, `is_thread_safe == FT_FALSE`, then successful retry and cleanup. | MISSING. No JSON schema test covers either helper's native mutex failure path. |
| JTS-04 | Global group-list mutex native failure retries | With the global list mutex disabled, inject the one-shot native allocation failure around `json_group_list_enable_thread_safety`; require no lock to be published (subsequent lock succeeds as a no-op), then retry enable/disable successfully. Restore global state even on assertion failure. | MISSING. No focused JSON body exercises the process-global list lock lifecycle. |
| JTS-05 | Per-node lock and error helpers report disabled state consistently | For independently registered group and item receivers with mutex disabled, require lock to return `FT_ERR_INVALID_STATE`; after enable, require lock/unlock success, and check error getter/setter round-trip. | MISSING. No tree test asserts the public per-node lock/error helper contract. |

## Boundaries

Keep fixtures valid, initialized, and singly owned. Do not separately free nodes after passing them to a linked tree cleanup. Reset the native failure flag immediately after the selected call, before assertions or cleanup. These cases are static inventory recommendations; no native Windows tests were run.
