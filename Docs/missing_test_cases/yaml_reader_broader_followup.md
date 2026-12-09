# YAML reader and helper broader follow-up

Static native Windows inventory only. Compared `Libft/AGENTS.md`, the YAML reader and helper implementations, `Libft/Test/Test/test_yaml_reader.cpp`, `test_yaml.cpp`, `yaml_document.md`, and `yaml_owner_broader_followup.md`. No builds, source changes, or test changes were made. Cases below are bounded ordinary inputs and return paths; allocation failures use existing CMA controls only. This note supplements those ledgers and avoids their lifecycle, ownership, counted-slice, general malformed-input, selected allocation-failure, and file chunk cases.

## Independently runnable candidates

| ID | Status | Case | Evidence and bounded assertions |
|---|---|---|---|
| YAMLRB-01 | MISSING | Empty initialized content leaves a fresh output vector live and empty. | `yaml_split_lines` initializes the destination and skips the loop. The existing final-newline count is already covered by the slice body. |
| YAMLRB-02 | MISSING | Read unindented `key : value ` with no final newline. Require one map entry with value `value`. | The nested fixture uses CRLF all the way through its final line. Keep leading indentation at zero so root parsing reaches the intended final-span path. |
| YAMLRB-03 | MISSING | File-open failure returns null | The reader checks `su_open` failure before creating content; no YAML-specific FT_TEST names this path. Use a uniquely named absent path, assert null. Keep this separate from the opened-file failure/empty-file case below. |

## Allocation stages and holds

The parser's ordinary ownership path is: allocate/init root `yaml_value`; for a map entry initialize its `ft_string` key; advance cursor; allocate/init the scalar or nested container child (and assign scalar bytes when applicable); insert child into the map/list; release local ownership only after insertion succeeds. Each parser builder keeps its current node in `unique_ptr`, so a null return destroys that node and previously attached children. `yaml_read_from_file` has a separate initialized `ft_string` buffer and repeated append stages before parsing.

Existing injection evidence is narrower than a stage census:

- `test_yaml_reader_allocation_failure_sets_errno` uses `"root: value"` with CMA limit 16 and asserts only null. It demonstrates a reader allocation failure, but does not identify which of root, key, child, scalar assignment, or map insertion failed.
- `test_yaml_reader_scalar_set_scalar_failure` uses a long root scalar with CMA limit 32 and asserts null; it denies the root allocation first. The object contains an inline vector of strings whose storage alone exceeds the cap on Windows. The separate scalar storage test belongs after root construction.
- `test_yaml_map_add_rolls_back_order_when_map_growth_fails` exercises direct `try_add_map_item`, not parser map insertion failure. It checks rollback, retains caller ownership, and retries; it is not evidence that parser-local child ownership is cleaned up when its insertion fails.
- `yaml_document.md` YAMLO-07 already records a parser allocation sweep as a grouped missing bundle, and YAMLO-02 says allocation rollback is covered broadly. Do not count this note's stage table as a new independent full-sweep case.

| ID | Status | Case / disposition | Evidence and bounded assertions |
|---|---|---|---|
| YAMLRB-H01 | PARTIAL | Parser allocation stage-by-stage sweep | The [reader allocation follow-up](yaml_reader_atomic_failures.md) specifies independent stages. YAMLO-07 retains its unenumerated remainder. |
| YAMLRB-H02 | RESOLVED IN FOLLOW-UP | File buffer append failure after successful open | YRP-12 selects the first append after one positive read. |
| YAMLRB-H03 | RESOLVED IN FOLLOW-UP | Real negative read versus EOF | YRP-13 specifies a scoped negative-read stage. The registered empty-file body only establishes zero-byte EOF. |
| YAMLRB-H04 | HOLD | Complete-input validation and YAML grammar compatibility | The reader can return a root with unconsumed input. Define the accepted grammar and policy for remaining lines. |

## Parser aliases and overlap

- `yaml_read_from_backend` delegates to `source.read_all(content)` and then the string reader. YRP-14/15 cover the YAML wrapper's supported success and ordinary source-failure propagation separately from Parser's generic source tests.
- `yaml_read_from_file` is covered for an empty regular file (the test labels this a read error) and nonempty multi-chunk success in `test_yaml_reader.cpp`; the open-failure candidate is a separate early-return branch. The current empty-file body does not distinguish `su_read == 0` from `su_read < 0`.
- `yaml_find_char`, `yaml_substr`, `yaml_substr_from`, and embedded NUL handling are covered by `test_yaml_reader_slices_keep_embedded_nuls_and_clamp_ranges`.
- `yaml_trim` allocation-free behavior is covered by `test_yaml_reader_trims_without_allocating`.
- `yaml_split_lines`'s interior empty-line behavior is already asserted by the slice test; its final assertion also proves no additional trailing element. Empty input still needs a fixture.
- Parser malformed structure, premature list EOF, inline-map rejection, nested duplicate keys, and selected failure paths are already inventoried as YAMLO-01..04. No duplicate grammar-cut-point or exhaustive-depth case is added; `yaml_document.md` YAMLO-08 remains provisional pending supported grammar/limit contract.

**Count.** Three ordinary cases (YAMLRB-01–03). The [exact reader failure follow-up](yaml_reader_atomic_failures.md) supersedes the earlier allocation and read-failure setup holds. Complete-input grammar policy remains an open contract question. No source, test, build, or existing-ledger edits were made.
