# XML document/node ownership follow-up inventory

Static Windows inventory only. Compared `Libft/AGENTS.md`, `Libft/full_libft_manifest.txt`, `Libft/Docs/missing_test_cases/xml_document.md`, XML sources, and the XML FT_TEST bodies under `Libft/Test/Test`. No tests, builds, or source changes were made.

This supplements `xml_document.md`: it covers node synchronization helper idempotence and successful document tree replacement only. Existing document initialize/destroy/copy/move cases and node copy/move deletion are not repeated. The manifest includes `Modules/XML/xml_document.hpp`, `Modules/XML/xml.hpp`, and `Modules/XML/xml_dom_bridge.hpp`; XML tests are `test_xml.cpp`, `test_xml_document.cpp`, `test_xml_copy_move_deleted.cpp`, and `test_xml_serializer.cpp`.

## Independently runnable candidates

| ID | Status | Case | Evidence and bounded assertions |
|---|---|---|---|
| XMLOWN-01 | MISSING | Prepare thread safety twice on a default-constructed `xml_node` | `xml_node_prepare_thread_safety` returns success immediately when `node->mutex` is already set (`Modules/XML/xml_node_thread_safety.cpp:11–30`). Existing tests prepare a parsed root and assert its mutex exists, but do not call the helper twice (`Test/Test/test_xml_document.cpp:248–266`). Assert both calls succeed and the mutex pointer is unchanged/non-null. No node container initialization is needed for this helper. |
| XMLOWN-02 | MISSING | Teardown node synchronization twice | `xml_node_teardown_thread_safety` destroys/deletes the mutex and clears the pointer, then returns harmlessly when it is null (`Modules/XML/xml_node_thread_safety.cpp:33–43`). Existing tests do not directly exercise teardown. On a node after successful prepare, assert pointer null after first teardown and still null after second. |
| XMLOWN-03 | MISSING | Lock/unlock a node without synchronization enabled | `xml_node_lock` delegates through the null-mutex helper and sets `lock_acquired` false when no mutex exists (`Modules/XML/xml_node_thread_safety.cpp:46–68`). Existing coverage tests a mutex-enabled parsed root and rejects a null node (`Test/Test/test_xml_document.cpp:248–278`), but not a valid mutex-free node. Assert success, false acquisition, and safe `xml_node_unlock(&node, lock_acquired)`. |
| XMLOWN-04 | MISSING | Successful load replaces the document-owned root | `load_from_string` deletes and clears an existing root before parsing, then adopts the new node on success (`Modules/XML/xml_document.cpp:1072–1115`). Existing round-trip coverage loads only once (`Test/Test/test_xml_document.cpp:109–145`). Load two distinct valid roots in one initialized document; assert the second root is current and has the second payload/name. Do not dereference the saved first-root pointer after replacement because `get_root()` is borrowed and the old tree is destroyed. |

## Ownership holds

| ID | Status | Boundary | Why held |
|---|---|---|---|
| XMLOWN-H01 | HOLD | Use a `get_root()` pointer after document replacement or destruction | The README documents `get_root()` as borrowed and says to coordinate use with replacement/destruction (`Modules/XML/README.md`, `get_root()` entry). Do not assert on a stale pointer; test current ownership through the document instead. |
| XMLOWN-H02 | HOLD | Direct assignment/lifetime of a custom `xml_node::namespace_uri` | The XML README explicitly says a custom URI assigned directly to a node remains borrowed (`Modules/XML/README.md`, copy initialization entry). No safe ownership transfer or mutation API is declared in `xml_document.hpp`; avoid freeing or dereferencing after the caller-owned URI storage expires. |

## Existing overlap checked

- `test_xml_node_thread_safety_root_locking` covers a parsed node with a mutex and explicit lock/unlock; `test_xml_node_thread_safety_rejects_null_nodes` covers null rejection and null unlock.
- `test_xml_document_copy_preserves_attributes_and_namespace_ownership` already checks copied namespace/attribute data after destroying the source. It is not repeated here.
- `xml_document.md` already lists destroy state/root postconditions as lifecycle strengthening candidates. This note does not duplicate those rows.

**Count.** Four accepted cases, including two mutex lifecycle cases.
