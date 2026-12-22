# Historical grouped MISSING lineage: foundations and resources

Reconciliation of exact MISSING IDs in [`missing_test_case_count.md`](../missing_test_case_count.md) against the accepted intake and atomic child table in [`missing_test_atomic_census.md`](../missing_test_atomic_census.md). This sidecar records lineage only; it changes no global count. “Retired” is used only where the accepted intake explicitly says that parent was replaced or covered. Where children exist but the accepted table does not record parent disposition, the historic MISSING ID remains unretired pending reconciliation.

## Historical MISSING IDs

| Historic ID | Module / behavior | Atomic evidence and accepted intake | Disposition |
|---|---|---|---|
| FND-01f | Basic — bounded `ft_strcat_s` destination lacking a terminator | Atomic row FND-01f.1 is COVERED by `test_basic_strcat_s_preserves_bytes_outside_declared_capacity`. Accepted intake “Basic secure string copy/append” explicitly says “FND-01f retired to COVERED.” | **Retired to COVERED, one parent.** |
| FND-02a | Basic — `ft_utf8_to_utf16` allocation failure | [Fixture review](foundation_fixture_review.md) specifies FND-02a.1. | **Historical entry replaced by individual case specs.** |
| FND-02b | Basic — `ft_utf8_to_utf32` allocation failure | [Fixture review](foundation_fixture_review.md) specifies FND-02b.1. | **Historical entry replaced by individual case specs.** |
| FND-03f | Errno — `ft_strerror(INT32_MAX)` fallback | [Fixture review](foundation_fixture_review.md) specifies FND-03f.1. | **Historical entry replaced by individual case specs.** |
| FND-03d | Errno — empty `ft_perror` prefix | [Fixture review](foundation_fixture_review.md) specifies FND-03d.1. | **Historical entry replaced by individual case specs.** |
| FND-03g | Errno — embedded-newline `ft_perror` prefix | [Fixture review](foundation_fixture_review.md) specifies FND-03g.1. | **Historical entry replaced by individual case specs.** |
| FND-04c | Advanced — `ft_utf8_next_grapheme` at-end and past-end behavior | [Fixture review](foundation_fixture_review.md) specifies FND-04c.1 and FND-04c.2. | **Historical entry replaced by individual case specs.** |
| FND-04e | Advanced — `ft_utf8_duplicate_grapheme` allocation failure | [Fixture review](foundation_fixture_review.md) specifies FND-04e.1. | **Historical entry replaced by individual case specs.** |
| FND-05c | Advanced — `adv_strjoin_multiple` allocation failure | Atomic child FND-05c.1 appears MISSING in the foundation table, but accepted “Advanced core” explicitly retires FND-05c as covered by `test_basic_strjoin_multiple.cpp`. | **Retired to COVERED.** The accepted evidence supersedes the stale child-table status. |
| FND-07b | Buffer — `reserve` growth allocation failure | Atomic child FND-07b.1; accepted “Buffer/FND atomic expansion” lists it and explicitly says the expansion replaces six grouped MISSING parents. | **Retired as grouped parent; replaced by FND-07b.1.** |
| FND-07c | Buffer — `append` growth allocation failure | Atomic child FND-07c.1; same accepted Buffer expansion explicitly replaces this grouped parent. | **Retired as grouped parent; replaced by FND-07c.1.** |
| FND-07d | Buffer — `append_buffer` growth failure | Atomic child FND-07d.1; same accepted Buffer expansion explicitly replaces this grouped parent. | **Retired as grouped parent; replaced by FND-07d.1.** |
| FND-07e | Buffer — `shrink_to_fit` allocation failure | Atomic child FND-07e.1; same accepted Buffer expansion explicitly replaces this grouped parent. | **Retired as grouped parent; replaced by FND-07e.1.** |
| FND-08a | Buffer — truncated fixed-width typed reads | Atomic children FND-08a.1–.7 split each typed read. Accepted Buffer expansion explicitly replaces the grouped parent. | **Retired as grouped parent; replaced by seven MISSING children.** |
| FND-08b | Buffer — malformed `read_varuint64` | Atomic children FND-08b.1/.2 split unterminated and overlong/overflow encodings. Accepted Buffer expansion explicitly replaces the grouped parent. | **Retired as grouped parent; replaced by two MISSING children.** |
| FND-09k | GetNextLine — initialized stream move ownership/state | Accepted GetNextLine focused slice names FND-09k1–s5 and supersedes grouped FND-09k/l; the verified child ledger supplies the individual cases. | **Retired as grouped parent; replaced by accepted children.** |
| FND-09l | GetNextLine — move from uninitialized/destroyed source and self-move | Accepted focused slice supersedes FND-09k/l. Child FND-09l1–l4 are MISSING; FND-09l5 is UNDECIDABLE and excluded. | **Retired as grouped parent; replaced by accepted children.** |
| FND-10a | GetNextLine — callback EOF result | Accepted focused slice supersedes FND-10a and lists FND-10a1 as MISSING. | **Retired as grouped parent; replaced by FND-10a1.** |
| FND-10c | GetNextLine — retry fd read after `EINTR` | Child FND-10c1 is UNDECIDABLE. [`get_next_line.md`](get_next_line.md) confirms `cmp_read` performs one native read and the reviewed contract does not promise retry. The accepted intake's arithmetic explicitly counts six historical M parents (09k/l and 10a/c/d/e) as replaced by 35 M children, but its parent list omits 10c and the child ledger correctly excludes it as undecidable. | **Remove from MISSING as unsupported/UNDECIDABLE, not as covered.** This is the sixth historical subtraction in the accepted +29 GNL arithmetic: 35 child M cases minus six old M parents. If only five parents were subtracted, the same accepted 35 would produce +30, double-counting FND-10c by one. The phrase “six parents become 35 MISSING children” is imprecise for this excluded parent; no EINTR-retry test should be added without a contract change. |
| FND-10d | GetNextLine — read error after partial line | Accepted focused slice supersedes FND-10d and lists FND-10d1 as MISSING. | **Retired as grouped parent; replaced by FND-10d1.** |
| FND-10e | GetNextLine — interleaved descriptors preserve independent leftovers | Accepted focused slice supersedes FND-10e and lists FND-10e1 as MISSING. | **Retired as grouped parent; replaced by FND-10e1.** |
| CMA-G02 | CMA — combined aligned-allocation/realloc failure and size-boundary row | [CMA backend audit](cma_backend_state_audit.md) explicitly retires G02 as a combined alias: aligned callback failure is COVERED by CMA-19; realloc null is existing evidence with payload preservation in CMA-16 STRENGTHEN EXISTING; boundary behaviors map to CMA-18a/b and CMA-20a/b. [Scope matrix](../missing_test_scope_matrix.md) records 33 accepted CMA M cases and `+32`, with G02 retired. | **Retired as one historical parent.** Global arithmetic: 33 accepted M − 1 old M = **+32**. Do not separately count stale CMA-G02a/c/d children. |
| SCMA-G02 | SCMA — initialization lock-failure rollback/retry | [Scope matrix](../missing_test_scope_matrix.md) explicitly records SCMA-G02 retired and 32 accepted M, `+31`. The accepted SCMA intake says SCMA-05 strengthens the existing `test_scma_mutex_failure.cpp:test_scma_initialize_mutex_lock_failure` and retires one historical grouped M row. The old SCMA-G02a/b atomic candidates describe cleanup/offline state and retry assertions. | **Retired into SCMA-05 strengthening.** Global arithmetic: 32 accepted M − 1 old M = **+31**; do not retain SCMA-G02a/b as additional M cases. |
| SU-G01 | System_utils — stream write/flush/close failure | [Stream/tracer audit](system_utils_stream_tracer.md) accepts SU-G01a and adds a close-state strengthening task. | **Replaced by SFS-L01** in the [descriptor stream review](system_utils_stream_boundaries.md). The flush scope is inapplicable because `su_file` is unbuffered. |
| SU-G02 | System_utils — tracer insertion failure and retry | [Stream/tracer audit](system_utils_stream_tracer.md) establishes the CMA allocation path and the absence/retry assertions for SU-TR-01. | **Replaced one-for-one by SU-TR-01.** |

## Requested modules with no historic MISSING parent

| Module | Historic evidence | Disposition |
|---|---|---|
| PThread | The original grouped module section has PT-C01–C03 COVERED and PT-G01 PROVISIONAL; no PThread `— MISSING` row. Later PS/PTM/PRW IDs are additions, not historic grouped parents. `PS-C01` coverage removes a proposed later MISSING case, not a parent in the original count ledger. | **Zero historic MISSING IDs.** |
| Compatebility | The original grouped section has COMP-C01–C03 COVERED and COMP-G01–G03 PROVISIONAL; no Compatebility `— MISSING` row. CPATH/CENV are later additions and aliases, not historic grouped MISSING parents. | **Zero historic MISSING IDs.** |

## Reconciliation totals

- Historic MISSING IDs checked: **25**.
- Retired, replaced, or excluded by accepted intake: **25**, including the seven historical Basic, Errno, and Advanced entries replaced by eight [individual cases](foundation_fixture_review.md).
- Unretired historic MISSING IDs in this sidecar: **0**.
- PThread and Compatebility contribute **zero** historic MISSING parents. This sidecar does not modify the global rollup or count any child alongside its parent.
