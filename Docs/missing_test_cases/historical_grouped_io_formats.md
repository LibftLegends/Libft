# Historical grouped rows: codecs, file families, parsing

Windows docs-only reconciliation of the historical grouped rows in `missing_test_case_count.md` against the accepted intake, focused sidecars, and scope/reconciliation tables. “Retired” means the parent is removed from historical arithmetic because accepted atomic children replace it, or direct evidence closes it. A proposal or provisional child alone does not retire a parent. This file records disagreements rather than guessing at missing lineage. No rollup, source, test, or build file was changed.

## Codec modules

| Module / old MISSING IDs | Accepted disposition | What remains / accounting note |
|---|---|---|
| Crypto: `CRY-L06`, `CRY-L07` | `crypto_lifecycle_backend.md` reports 22 accepted MISSING against two historic MISSING (net +20); historical rows are reconciled into the focused lifecycle/backend coverage. | The sidecar does not give a one-to-one child map for L06 vs L07. Do not retain both grouped parents on top of its 22. `CRY-L05`/`CRY-O04` are provisional, not missing retirements. |
| Encryption: `ENC-L03`, `ENC-L04` | `encryption.md` accepts 41 atomic cases, net +39; L03b is covered/strengthen, and the historic L03/L04 scopes are superseded by state/move rows. | Do not retain the old rows in addition to the 41. `ENC-L05`, `ENC-O04/O05` remain provisional; native provider failure is not accepted. |
| Compression: `CMP-L03`, `CMP-O05`, `CMP-O06` | `CMP-O05/O06` are explicitly retired as covered failure-status behaviors; retry children CMP-MS01–MS13 are strengthening tasks. | `CMP-L03` is replaced by the [options lifecycle audit](compression_options_lifecycle.md). CMP-LM03 is a different native mutex-allocation gap. Sidecar reports historic aggregate 4 MISSING / 7 PROVISIONAL, while detailed old rows identify only 3 MISSING / 2 PROVISIONAL; one old MISSING identity is unresolved and must remain unassigned. Current accepted total is 78, including 15 lifecycle. Net +75 after O05/O06 retirement and L03 replacement. CMP-O07 stays provisional. |
| Encoding: `ENO-O06`, `ENO-O07` | `encoding.md` explicitly replaces both old parents with atomic EN-M rows (malformed cursor outcomes and allocation sites); 76 accepted MISSING total, net +74. | `ENO-O08` was PROVISIONAL, so it causes no subtraction. Covered parents ENO-O01–O05 are not MISSING retirements. |
| BMP: `BMP-L04`, `BMP-L05`, `BMP-O06` | `bmp.md` explicitly retires these three historical MISSING parents into state/move and reachable allocation cases; 102 accepted, net +99. | Other historic BMP parents O01/O03/O04/O05/O07/O08 were already COVERED in the old ledger and do not subtract from missing arithmetic. L06/O07/O08 historical provisional statuses are not subtraction. |
| Printf: `PRT-O07` | Exact accepted case, one-for-one with old PRT-O07. PRT-O10/O11 are two additional accepted cases. Current scope table: 3 accepted, net +2. | PRT-L03 was PROVISIONAL, not historical MISSING; source shows thread-safety toggles allocate nothing. PRT-O08/O09 remain provisional. |

## File, filesystem, ReadLine, URI, Time, and Config

| Family / old MISSING IDs | Accepted disposition | What remains / accounting note |
|---|---|---|
| File: `FS-L-02`, `FS-O-04` | `FS-L-02` is mapped to provisional `FILE-OWN-28`; `file_owner.md` explicitly removes it from confirmed-MISSING arithmetic pending a portable read-failure seam. `FS-O-04` is replaced by FCP-05–10 in the [path-level copy audit](file_copy_public_failures.md). | Do not count FS-L-02 as accepted or as a runnable missing case. FCP-05/06 specify the source-read failures and require a read seam. FCP-07–10 specify independent destination progress and failure outcomes. `FS-O-05` was PROVISIONAL historically, upgraded to FIO-05 accepted MISSING by an exact five-byte CMA allocation seam; this is not a subtraction. |
| Filesystem: `FS-L-07`, `FS-O-08` | `FS-L-07` rename behavior is covered in an existing shared branch and direct Filesystem wrapper assertions are a strengthening task (FAR-22); its write/close parts remain provisional. `FS-O-08` is replaced by accepted FPH-27 exact-allocation case. | Scope matrix says FS-L-02/FS-L-07/FS-O-08 are retired under Filesystem; `file_owner.md` instead owns FS-L-02 as File and removes it from confirmed-MISSING total. Preserve that owner-label discrepancy. FS-O-09 was PROVISIONAL; FPH-26 coverage is not a MISSING subtraction. |
| ReadLine: `FS-L-10`, `FS-O-13` | `FS-L-10` replaced one-for-one by RDL-M30. `FS-O-13` retired as covered for hard-write error and retry; old-file-preservation wording is unsupported because plain save truncates. | 41 accepted MISSING, net +39: subtract the one-to-one L10 replacement and covered O13. Other old ReadLine statuses L11/O14 were provisional and do not subtract. Malformed/read-failure follow-ups stay provisional. |
| URI: `FS-L-13`, `FS-O-17` | Replaced by `URI-L03–L09` and `URI-O10–O14`, respectively. URI has 50 accepted MISSING, net +48. | URI sidecar corrects old O17’s output expectation: non-null output size is set to zero on entry even on invalid input; do not carry the old “sentinel unchanged” contract. FS-L-12 was historically COVERED but is now mapped to URI-L01/L02 after body audit; it is not an old MISSING subtraction. FS-O-18 was provisional and resolved to URI-O05, not a subtraction. |
| Time: `FS-L-16`, `FS-O-22` | The accepted Time owner intake explicitly replaces FS-L-16. TIME-FMT-01/02 replace FS-O-22 with separate wrapper and backing-buffer failure cases. Total 69 accepted MISSING, net +67. | FS-O-23 remains provisional. See the [formatter allocation audit](time_formatter_allocation.md). |
| Config: `FS-L-18`, `FS-O-27` | `CFG-L-01/02` replace FS-L-18 with two allocation-failure cleanup cases. `CFG-O-01` checks the INI writer's pre-commit staged-file sync failure. `CFG-01` checks JSON writer rejection of a null value. | Config totals 79 accepted cases, net +77. [The persistence review](config_persistence_boundaries.md) replaces FS-O-27 with CFP-W20–23. FS-L-19 and FS-O-28 remain provisional. |

## Parsing and HTML

| Module / old MISSING IDs | Accepted disposition | What remains / accounting note |
|---|---|---|
| HTML: `HTML-02–05` | `html.md` accepts those same four diagnostic-query lifecycle cases one-for-one; no parent retirement beyond replacement. | HTML-01/06/09/10/13 remain provisional. No ordinary HTML cases are accepted in this census. |
| Regex: `PAR-98`, `PAR-100` | The focused [Regex audit](regex.md) accepts 25 independent ordinary cases, net +25. Existing tests assert exact match, search, and selected anchor behaviors. | PAR-98 remains open for a deterministic standard-library allocation failure seam. PAR-100 remains open for lookaround and broader anchor contracts. PAR-92/93/99 remain provisional. |

## Explicit non-retirements and source boundaries

- A provisional parent is not retired just because a related accepted child list exists. This applies especially to CMP-L03 and the File FS-L-02 source-read outcome.
- The Atomic census’ rows 10–16 expand ReadLine’s old parents, but current `readline.md` supersedes this: FS-L-10 is a one-for-one RDL-M30 case; FS-O-13 is covered, not two missing child failures.
- URI atomic row 19 remains provisional for later component-allocation sites; the focused URI owner sheet has seven explicit accepted sites L03–L09. Do not count the old grouped URI parent on top.
- This reconciliation does not resolve the historical aggregate’s unidentified fourth Compression MISSING row, Time’s one-case arithmetic gap, Regex’s main-census/sidecar disagreement, or the File/Filesystem ownership mismatch. These require explicit rollup-owner decisions rather than guessed IDs.
