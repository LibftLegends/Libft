# JSON document per-operation lock failures

[JSON document locks and I/O draft registrations](json_document_io_drafts.md) are awaiting compilation and execution. The original audit follows.

The [document implementation](../../Modules/JSon/json_document.cpp) takes the optional recursive lock before entering each listed operation. Review of the [registered document bodies](../../Test/Test/test_json_document.cpp) found an allocation failure test with source safety enabled and no scoped per-method lock rejection. Internal serializer and tree-helper cases are handled separately.

Use a populated initialized document with a real enabled mutex. Prepare valid bounded arguments and arm `pt_recursive_mutex_lock_override_error_code` around one exact call. Reset it before assertions that could return early. For status methods, also assert the returned code. For pointer and void methods, capture the document diagnostic immediately after reset and before any successful follow-up operation can replace it. Verify no published mutations or resource transfer and that ordinary retry reaches the intended operation. Failure here precedes body-specific argument, serialization, or I/O work.

| ID | Single call | Independent failure oracle |
|---|---|---|
| JLK-01 | `create_group with a valid name` | Null result and exact lock diagnostic. No group allocation. |
| JLK-02 | `create_item with a string value` | Null result, no item or text allocation. |
| JLK-03 | `create_item with a big-number value` | Null result, and existing number remains unchanged. |
| JLK-04 | `create_item with an integer value` | Null result and no item allocation. |
| JLK-05 | `create_item with a boolean value` | Null result and no item allocation. |
| JLK-06 | `add_item with a linked group and detached item` | No link is published. The caller still owns the detached item and can link it on retry. |
| JLK-07 | `append_group with a detached group` | Root list unchanged; the caller can append the same detached group after hook reset. |
| JLK-08 | `write_to_file to an existing temp file` | Exact returned lock error and unchanged file bytes. |
| JLK-09 | `write_to_backend with an initialized sink` | Exact returned lock error and zero sink calls. |
| JLK-10 | `write_to_string` | Null result and no output buffer allocation. |
| JLK-11 | `read_from_file with a valid file` | Exact returned lock error and old tree retained. |
| JLK-12 | `read_from_file_streaming with a valid file and positive buffer size` | Exact returned lock error and old tree retained. |
| JLK-13 | `read_from_backend with a valid memory source` | Exact returned lock error, first source callback never reached, and old tree retained. |
| JLK-14 | `read_from_string with valid JSON` | Exact returned lock error and old tree retained. |
| JLK-15 | `find_group for an existing group` | Null result; successful retry resolves the same live group. |
| JLK-16 | `find_item with a linked group and existing key` | Null result; successful retry resolves the same live item. |
| JLK-17 | `find_item_by_pointer for an existing path` | Null result; retry resolves the original node. |
| JLK-18 | `get_value_by_pointer for an existing path` | Null result; successful retry resolves the original stored value. |
| JLK-19 | `remove_group for an existing group` | Tree retains that group until the uninjected removal. |
| JLK-20 | `remove_item with a linked group and existing key` | Group retains that item until the uninjected removal. |
| JLK-21 | `update_item with ordinary replacement string` | Existing string and field identity retained. |
| JLK-22 | `update_item with initialized big-number value` | Existing field representation retained. |
| JLK-23 | `update_item with an integer value` | Existing field value retained. |
| JLK-24 | `update_item with a boolean value` | Existing field value retained. |
| JLK-25 | `clear` | Root identity and all prior field values retained. |
| JLK-26 | `get_groups` | Null result during failure and original root identity on retry. |

Explicitly test the two diagnostic error paths outside the mutation matrix.

| ID | Single call | Independent failure oracle |
|---|---|---|
| JLK-27 | `get_error()` on a live, synchronized document with a seeded diagnostic | Return the injected status, then verify the original stored diagnostic after clearing the hook. The current lock-failure path overwrites the stored diagnostic; the getter contract requires a read-only query. |
| JLK-28 | `get_error_str()` on a live, synchronized document with a seeded diagnostic | Return the injected error's text and preserve the original stored diagnostic after clearing the hook. |

The file and backend rows use ordinary valid fixtures. Use a simple counting fixture for pre-I/O proof where the call delegates virtually. The `write_to_backend` first-lock case ends before serialization; a later commit-lock error needs its own stage-specific seam. Source inspection also shows that several document paths use a thread-local mutex pointer to track ownership while calling into other APIs. Replace that implicit guard with per-call ownership when refactoring these paths so nested calls cannot overwrite ownership. This is a source review item. No concurrency failure reproduction was designed.

**Count.** 28 ordinary cases, distinct from lifecycle copy/move failures or child-process guards.
