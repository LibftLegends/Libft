# YAML owner and callback follow-up inventory

Static native Windows inventory only. Compared `Libft/AGENTS.md`, `Libft/full_libft_manifest.txt`, `Libft/Docs/missing_test_cases/yaml_document.md`, YAML headers and implementations, and YAML-related FT_TEST bodies in `Libft/Test/Test`. No tests, builds, or source changes were made.

This note supplements `yaml_document.md` with owner-facing behaviors not already listed there. The manifest contains the YAML lifecycle class `yaml_value`; backend source/sink lifecycle coverage belongs to the Parser module inventory and is not recounted here. Cases below use valid bounded data and ordinary error returns only.

## Independently runnable candidates

| ID | Status | Case | Evidence and bounded assertions |
|---|---|---|---|
| YAMLOWN-01 | MISSING | Successful repeated-key insertion replaces the owned child | `yaml_value::try_add_map_item` appends the repeated key to `_map_keys`, replaces the existing map value, then deletes the old child (`Modules/YAML/yaml_value.cpp:356–404`). The YAML README states that successful `try_add_map_item` takes ownership and repeated keys replace the previous value while remaining in key order. Existing parser coverage checks duplicate key order and resulting scalar content (`Test/Test/test_yaml_reader.cpp::test_yaml_reader_preserves_nested_values_and_duplicate_key_order`); the direct map-growth failure case checks failed insertion retains caller ownership for retry (`test_yaml_map_add_rolls_back_order_when_map_growth_fails`). Neither directly asserts successful child-pointer replacement through the public insertion API. Initialize two heap children, insert both under the same initialized key, assert the map contains the second pointer and `get_map_keys()` records both occurrences. Track the old child's allocation and verify release on replacement while the new child remains owned. Inspect live map entries only. |
| YAMLOWN-02 | MISSING | Serialize callback failure discards its partially built owned tree and leaves output unchanged | `yaml_serialize_to_string` initializes a stack root, invokes the callback, and returns immediately on callback error; root destruction owns and frees any children inserted by the callback (`Modules/YAML/yaml_serializer.cpp:7–23`, `yaml_value.cpp:24–28,207–230`). Current serializer tests cover successful callback round-trip and null callbacks (`Test/Test/test_yaml_serializer.cpp:106–143`), but not callback failure after ownership transfer. Start output as a sentinel string; have a callback insert one valid heap child into the root and return a chosen ordinary error. Assert the error is propagated and output remains the sentinel. Track the allocated child through the callback and verify its release before ending the CMA controller. |
| YAMLOWN-03 | MISSING | Backend serialization callback failure does not write partial output | `yaml_serialize_to_backend` likewise returns when the populate callback fails, before `yaml_write_to_backend` (`Modules/YAML/yaml_serializer.cpp:26–43`). No YAML test covers this callback failure path. Bind an initialized `ft_memory_document_sink` to sentinel storage, use a callback that transfers one valid child and returns an ordinary error, then assert the error is returned and storage is unchanged. Track the allocated child and verify its release before ending the CMA controller. |

## Ownership holds

| ID | HOLD | Boundary | Why held |
|---|---|---|---|
| YAMLOWN-H01 | HOLD | Retain a child pointer after successful duplicate-key replacement | `try_add_map_item` deletes the replaced child before returning success. A pointer captured before replacement is invalid afterward; assert only through the current map and ordered key list. |
| YAMLOWN-H02 | HOLD | Retain a parsed root passed to a deserialize callback | `yaml_deserialize_from_string` and `yaml_deserialize_from_backend` call `yaml_free(root)` immediately after the callback returns, including when it reports failure (`Modules/YAML/yaml_serializer.cpp:48–78`). The callback receives a borrowed reference for the duration of the call; do not store or inspect it afterward. |

## Existing overlap checked

- `yaml_document.md` already inventories `yaml_value` initialize/destroy/move/copy, thread-safety, and method-state-guard cases; none are repeated here.
- `test_yaml_reader_preserves_nested_values_and_duplicate_key_order` asserts repeated key order and final parsed value, but not the direct successful insertion ownership transfer represented by YAMLOWN-01.
- `test_yaml_map_add_rolls_back_order_when_map_growth_fails` explicitly retains and retries the child after failure; YAMLOWN-01 covers the complementary successful transfer.
- `test_yaml_serializer_to_string_and_from_string` covers callback success. `test_yaml_serializer_rejects_null_callbacks` covers null callback rejection. Neither covers a callback that fails after transferring a child.
- `yaml_free` is a thin `delete` wrapper; no separate null-free row is proposed because it adds no distinct ownership contract beyond C++ delete semantics.

**Count.** Three accepted independently runnable candidates and two ownership holds. No parser allocation sweep, YAML value lifecycle row, or Parser backend lifecycle row is duplicated.
