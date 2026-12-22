# CSV ordinary parser and writer follow-up

## Scope

Source-to-body review of `Libft/Modules/CSV/csv.cpp`, `Libft/Modules/CSV/csv.hpp`, `Libft/Test/Test/test_csv.cpp`, and `Libft/Docs/missing_test_cases/csv_document.md`. This supplements the lifecycle/guard ledger with verified ordinary behavior gaps only. Cases below use bounded literal fixtures, standard `FT_TEST` assertions, and native Windows-compatible APIs. No source changes, tests, builds, or runs were made.

## Independently runnable cases

| ID | Status | Behavior and bounded fixture | Evidence and alias review |
|---|---|---|---|
| CSVB-01 | MISSING | Parse a quoted empty field as one empty field: initialize a document from `left,\"\",right`; assert three columns and field 1 is empty. | `csv_read_field` handles immediate closing quote, then `csv_finalize_field` stores the empty string. Existing empty-field tests cover unquoted empties and trailing empties, but no body has a quoted-empty token. Distinct from CSVL transition rows. |
| CSVB-02a | MISSING | Serialize the empty field in `a,,b`. | Require exact `a,"",b`. This selects the zero-length quoting predicate. |
| CSVB-02b | MISSING | Serialize a single field containing a space only at the beginning, followed by ordinary letters. | Require surrounding quotes and original value on reparse. This selects only the leading-whitespace predicate. |
| CSVB-02c | MISSING | Serialize a single field containing a space only at the end, preceded by ordinary letters. | Require surrounding quotes and original value on reparse. This selects only the trailing-whitespace predicate. |
| CSVB-02d | MISSING | Serialize a nonempty document of simple fields into an initialized output containing `stale`. | Require exact replacement, demonstrating the clear path without relying on any quoting rule. |
| CSVB-03 | MISSING | `csv_split_line(\"\", fields)` yields zero fields and clears prior contents: prefill an initialized vector with a one-field split, call with empty input, assert size zero. | `csv_split_line` clears an initialized vector before its early return for an empty line. Document empty input is covered, but the standalone line-split API's zero-fields/clear contract is not. Independent of CSV document lifecycle cases. |
| CSVB-04 | MISSING | `write_to_file` writes a small ordinary document with the expected bytes: use a uniquely named temporary test file, write `a,b\n1,2`, read it with `file_read_all`, assert exact bytes, then delete the file. | `ft_csv_document::write_to_file` is present in the public API and delegates through string serialization and `file_write_all`; no CSV FT_TEST body calls it. Existing file coverage exercises `initialize_from_file` only. Follow the established local test-file cleanup pattern used by CSV file tests. |
| CSVB-05 | MISSING | Duplicate header lookup resolves to the first matching column: parse `key,key\nfirst,second` with header enabled; assert `get_field_by_name(1, \"key\")` returns `first`, while indexed field access still returns `second` at column 1. | `find_header_column_index` scans from column zero and returns at the first equality. Existing header coverage uses unique names and does not specify duplicate-name behavior. This is a bounded, ordinary lookup fixture; it does not add a malformed-input condition. |

## Aliases and holds

- CSVB-02a–02d split the original grouped writer candidate into three independently selectable quote predicates and the separate output overwrite behavior.
- Existing tests already cover quoted delimiters/doubled quotes, trailing and consecutive empties, LF and CRLF records, embedded line breaks, custom delimiters, tab delimiters, and malformed/unclosed quotes. No duplicate rows are proposed for those behaviors.
- Do not infer standalone `csv_escape_field` cases from document writer coverage: it is separately callable, but its tested plain and delimiter paths currently have a dedicated body. Boundary whitespace here targets the document writer and parser round trip.
- **Count.** Eight ordinary cases.
