# YAML regression implementation

[Reconciled 110 earlier checklist registrations](yaml_reconciliation.md). The 31 earlier lifecycle cases remain separate.

Added 148 registered tests. The original 31 lifecycle guards and other existing tests remain separate. The combined Windows MinGW selection for YAML, XML, CSV, CLI, the failure controller and file reads passed 773/773.

| New file in Test/Test | Cases | Scope |
|---|---:|---|
| test_yaml_writer_boundaries.cpp | 17 | Exact indentation, null roots, file and memory output, scalar round trips |
| test_yaml_serializer_boundaries.cpp | 13 | Callback status, backend initialization and allocation failures |
| test_yaml_value_lock_transitions.cpp | 25 | Targeted mutex errors and move/copy ownership |
| test_yaml_value_owner_transitions.cpp | 23 | Member cleanup, destructor, reinitialization and synchronization |
| test_yaml_reader_allocation_failures.cpp | 17 | Parser, substring, split-line and container allocations |
| test_yaml_value_allocation_failures.cpp | 15 | Copy, insertion, scalar spans and retry |
| test_yaml_tree_ownership.cpp | 7 | Replacement, two callback rollback paths, four allocation sweeps |
| test_yaml_dom_boundaries.cpp | 9 | DOM conversion and rollback |
| test_yaml_file_failures.cpp | 5 | Read, buffer, short write and close failures |
| test_yaml_collection_boundaries.cpp | 17 | Inline capacity, growth, chunk boundaries and inline map rejection |

The test controller records the selected allocation size at the point of denial. The nested, duplicate-key, list-growth and map-growth sweeps replay every allocation in a measured valid parse and retry after each fault. The older copy test now reaches the 384-byte child text, while two older reader tests were renamed to describe their actual earlier failure stages.

The backend reader now initializes its destination. The list marker requires whitespace or end of line. Embedded colons without separating whitespace are accepted in list scalars, and the writer uses two single quotes for an empty scalar. The descriptor-based file writer checks both write and close outcomes without retaining a stream wrapper after a close error.

The parser is a limited YAML subset. Full quoting, depth limits and complete-input grammar remain outside these tests. The size cases exercise concrete growth and chunk boundaries. No project-defined maximum scalar or collection size was found, so YAMLO-09's absolute limit remains open. The inventory includes overlaps and historical rows. These totals should not be subtracted from it automatically.
