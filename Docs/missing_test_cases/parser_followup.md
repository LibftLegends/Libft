# Parser and Regex follow-up census

[Parser owner states draft registrations](parser_owner_drafts.md) are awaiting compilation and execution. The original audit follows.

The newer [allocation and partial I/O audit](parser_allocation_and_io_cases.md) supersedes this note's PF-88 and PF-89 fixture proposals and counting. It uses exact controller callbacks, adds missing overload and allocation stages, and records the still-open allocation and read scope. The getter and Regex findings below retain their original scope.

Source-and-test review only. No source, test, or build files were changed or executed. This note records source-supported Parser owner/state gaps, nested child scope for PAR-88..89, and the remaining Regex PAR-98 fixture limits. The broad Parser parents remain open where child coverage is incomplete. Do not reproduce vulnerabilities, path escapes, or resource exhaustion.

## Additional accepted owner/state cases

The existing parser_module.md ledger counts 36 accepted MISSING cases. This pass verified seven additional, distinct public method/state guards with no matching assertion in `test_parser_dom.cpp`. They are additive to that ledger. Use an owner constructed in the FT_TEST body and kept outside the abort callback: `test_expect_sigabrt_signal` supports this pattern; on Windows it captures SIGABRT with `siglongjmp`, so do not construct the nontrivial owner inside the callback.

| ID | Status | Historical area | Exact assertion and source evidence |
|---|---|---|---|
| PF-G01 | MISSING | PAR-75 | A live, initialized then destroyed `ft_dom_node`: `get_type()` aborts in state D. `parser_dom_node.cpp` uses the lifecycle guard; no body asserts the destroyed-state outcome. |
| PF-G02 | MISSING | PAR-76 | A default live `ft_dom_document`: `get_root()` aborts in state U. `parser_dom_document.cpp` guards both U and D; no body asserts the U outcome. |
| PF-G03 | MISSING | PAR-76 | An initialized then destroyed live `ft_dom_document`: `get_root()` aborts in state D. Keep the owner outside the abort callback and destroy it after helper return. |
| PF-G04 | MISSING | PAR-77 | A default live `ft_dom_validation_report`: `get_error()` aborts in state U. |
| PF-G05 | MISSING | PAR-77 | A default live `ft_dom_validation_report`: `get_error_str()` aborts in state U. |
| PF-G06 | MISSING | PAR-78 | A default live `ft_dom_schema`: `get_error()` aborts in state U. |
| PF-G07 | MISSING | PAR-78 | A default live `ft_dom_schema`: `get_error_str()` aborts in state U. |

`ft_dom_node::get_type()` in state U is already accepted as PR-L01; these rows add only distinct uncovered states/methods. The report/schema D-state error getters are already represented by PR-L08..11. No other guard family is accepted here; this is not a sweep of every guarded method.

## Parser PAR-88: ordinary allocation-failure scope

The six recursive-mutex owner paths for outer wrapper and inner native allocation failure are already accepted as PR-F26..37. Direct Parser allocations are separately accounted below. The following cases have exact source order, a safe deterministic CMA cap, and no existing FT_TEST body asserting the named outcome. They are MISSING leaf rows nested under PAR-88; **do not add them to the historical rollup while the grouped parent remains counted**.

| ID | Status | Source boundary | Exact safe fixture outcome and allocation order |
|---|---|---|---|
| PF-88-01 | MISSING (nested) | `ft_dom_node::get_attribute`: outer `new (std::nothrow) ft_string()` | Set a nonzero CMA size cap below `sizeof(ft_string)` only around the call; global nothrow `new` routes through `cma_malloc`, so the wrapper allocation returns null before any string initialization. Assert returned pointer is null after restoring the cap, then retry and assert the stored value. Existing bodies only assert successful lookups. |
| PF-88-02 | MISSING (nested) | `ft_dom_node::get_attribute`: returned value buffer allocation | Set cap to `sizeof(ft_string)` and prepare an attribute value longer than that size. The wrapper allocation fits; default `ft_string::initialize()` is allocation-free; the subsequent `assign` requests a doubled string buffer larger than the cap. Assert null after restoring the cap and successful retry. Existing bodies only assert successful lookups. |
| PF-88-03 | MISSING (nested) | `ft_dom_node::set_name`: `_name.assign` backing buffer | Initialize the node with an existing short name, cap CMA at 1 for a longer replacement, restore immediately, then assert `FT_ERR_NO_MEMORY` and the old name remains. Existing bodies assert successful name changes only. |
| PF-88-04 | MISSING (nested) | `ft_dom_node::set_value`: `_value.assign` backing buffer | Same exact path as PF-88-03 for an existing value. Assert `FT_ERR_NO_MEMORY` and the old value remains after restoring the cap. Existing bodies assert successful value changes only. |
| PF-88-05 | MISSING (nested) | `ft_dom_node::add_attribute`: `owned_key.initialize(key)` | With an initialized node, cap CMA at 1 around adding one nonempty key/value. The key buffer request is the first failing allocation; assert `FT_ERR_NO_MEMORY` and both attribute vectors remain unchanged. Existing body covers later value-vector growth only. |
| PF-88-06 | MISSING (nested) | `ft_dom_node::add_attribute`: `owned_value.initialize(value)` | Use one-character key and longer value; CMA cap 3 permits the key's doubled buffer request (3 bytes) then rejects the value buffer request. Assert unchanged key/value counts and successful retry. Existing body does not fail either string construction. |
| PF-88-07 | MISSING (nested) | `ft_dom_node::add_child`: `_children.push_back(child)` growth allocation | `ft_vector` has inline capacity 8 and doubles 8→16. Prepare nine initialized children before setting cap 1, append eight, then reject the ninth child's `16*sizeof(ft_dom_node*)` vector allocation. Assert the parent's size remains eight; the ninth child is still caller-owned and must be cleaned separately; reset cap, retry, then let parent own/destroy it. Existing bodies assert successful insertion only. |
| PF-88-08 | MISSING (nested) | `ft_dom_schema::add_rule`: first `rule.path.initialize(path)` copy | Prepare an initialized schema and nonempty initialized path, cap CMA below `path._capacity + 1` around the call, then restore. The first failing allocation is the rule path copy, before vector mutation; assert `FT_ERR_NO_MEMORY`, unchanged rules, and retry. Existing bodies add rules successfully. |
| PF-88-09 | MISSING (nested) | `ft_dom_schema::add_rule`: `_rules.push_back` growth | `ft_vector` inline capacity is 8; prefill eight short rules. Cap at `16*sizeof(ft_dom_schema_rule)-1`: the small path copy succeeds, then the 8→16 rule-vector allocation is rejected. Assert size/content remain unchanged and retry. Existing bodies do not reach this growth failure. |
| PF-88-10 | MISSING (nested) | `ft_dom_validation_report::add_error`: path-copy failure with prior records | Prepare a report with one diagnostic, then cap CMA at 1 around a second `add_error`. `error_entry.path.initialize(path)` is the first allocation and fails before `_errors.push_back`. Assert `FT_ERR_NO_MEMORY`, original error remains, and retry. Existing validation failure starts with an empty report. |
| PF-88-11 | MISSING (nested) | `ft_dom_validation_report::add_error`: message-copy failure with prior records | Use a short path and longer message; cap at the path's `_capacity + 1`, which permits path copy and rejects the later `error_entry.message.initialize(message)` allocation. Assert the prior error remains, capture `get_error()` before calling `errors()` (the latter clears diagnostic state), and retry after restoring the cap. No body selects this second copy depth. |
| PF-88-12 | MISSING (nested) | `ft_dom_validation_report::add_error`: `_errors.push_back` growth | Prefill eight short diagnostics. Cap below `16*sizeof(ft_dom_validation_error)` but above both field-copy requests, so path/message copies pass and the 8→16 vector allocation is the first failure. Assert prior entries remain and retry after restoring the cap. No body tests this append depth. |
| PF-88-S01 | STRENGTHEN | Existing `test_dom_schema_propagates_diagnostic_allocation_failure` | Add `FT_ASSERT_EQ(FT_ERR_SUCCESS, report.get_error())` after the failed validate call and before `report.valid()` / `report.errors()`, both of which reset report diagnostic state. `dom_record_validation_error` fails while initializing its local message and returns before `report.add_error`; `report._last_error` therefore remains success while schema reports `FT_ERR_NO_MEMORY`. Source order statically identifies this path; the existing CMA cap cannot produce a failure-record witness because `cma_realloc` rejects the request before the instrumented backend. Do not assert report `NO_MEMORY` or claim runtime proof of the exact site. |

Precise source facts: `ft_vector` uses inline capacity 8 for complete element types and doubles on the ninth push; `reserve_internal_unlocked` calls `cma_malloc(new_capacity * sizeof(ElementType))`. `ft_string::initialize()` itself is allocation-free, but nonempty string initialization calls `assign` → `assign_buffer` → `resize_buffer` → `cma_realloc(nullptr, new_capacity + 1)`. For the existing diagnostic fixture text `Required node missing` (21 bytes), that request is exactly 43 bytes; with cap 1, `cma_realloc` rejects it before its null-pointer fallback to `cma_malloc`, so `g_cma_malloc_failure_for_test` does not witness the failure. `ft_string::initialize(const char *)` destroys the partially initialized string and returns the assignment error; `dom_record_validation_error` returns immediately and schema propagates `FT_ERR_NO_MEMORY`. After cap reset, the same retry proceeds through `report.add_error` and succeeds. For PF-88-11/12, report error fields are copied in path-then-message order before vector insertion. Restore each cap once immediately after the failing call and before assertions; do not make large inputs.

The explicit Parser allocation census is six `new (std::nothrow) pt_recursive_mutex()` expressions, one `new (std::nothrow) ft_string()` expression, and two direct `cma_malloc` expressions. The direct calls are the file-source read buffer and HTTP endpoint-copy storage (not memory-sink storage). The file-source failure/retry and HTTP endpoint rollback are already covered; node attribute value-vector growth is covered; the six mutex owner paths are covered by PR-F26..37. PF-88-01..12 therefore name uncovered nested/string/vector outcomes rather than duplicating those cases.

PAR-88 still remains one grouped MISSING parent. The old report says “exhaustive failpoint sweep / each node/index/schema/report/backend allocation”; this leaf list accounts only for the safe cases above and does not enumerate every parser/backend string, vector, bridge, and subordinate allocation path. The twelve nested rows are not additive to the rollup until the original scope is fully mapped and PAR-88 is retired.

## Parser PAR-89: partial I/O support

| ID | Status | Backend boundary | Exact safe fixture outcome and automatic support |
|---|---|---|---|
| PF-89-01 | MISSING (nested) | File sink `su_write`: positive short writes | `su_set_write_syscall_hook` can return a positive prefix per call. For a three-byte write, assert the hook sequence sees remaining counts 3, 2, 1 and `write_all` returns success. The hook is test-only; no file-content claim is needed for the fake syscall. Existing System_utils short-write tests do not route through Parser `write_all`. |
| PF-89-02 | MISSING (nested) | File sink `su_write`: zero progress | A zero return is terminal `FT_ERR_IO` in `su_write_internal`; assert the sink returns `FT_ERR_IO` and the hook was called once. |
| PF-89-03 | MISSING (nested) | File sink `su_write`: positive prefix then terminal error | Hook call 1 returns a positive prefix, call 2 sets `errno=EIO` and returns `-1`; assert `FT_ERR_IO` and the exact two-call sequence. The sink opens with `O_TRUNC`, so do not assert previous file contents survive. Reset the hook immediately after the operation and before assertions. |

| Backend remainder | Automatic fixture support | Safe disposition |
|---|---|---|
| File source read loop (`su_read`) | System_utils provides a test-only write hook, not a read-syscall hook. | No deterministic short-read, zero-progress, or mid-read-error fixture is source-confirmed. Avoid concurrent truncate/grow races. Keep PAR-89 open. |
| Memory source/sink | Both delegate to one `ft_string::assign`; the public API has no chunked transfer. | No partial-I/O child is indicated. Ordinary argument/preservation assertions remain under PAR-86. |
| HTTP source/sink | Transport callbacks accept/return whole `ft_string` or body spans, not streamed chunks. `http_get_body` can fill a partial response and return an error; current source body already asserts output preservation. | Existing whole-body failure is covered; it does not establish a streamed chunk contract. Keep PAR-89 open for the read/native remainder. |

The three file-sink children are exact MISSING cases but remain nested under PAR-89. They do not retire the grouped parent because the source read and remaining native I/O scope are unresolved.

## Parser PAR-90: size, depth, and path scope

No safe, deterministic additional child was established. File-source size validation is `size >= SIZE_MAX`; endpoint length overflow uses `FT_SYSTEM_SIZE_MAX`; exercising those thresholds requires unattainably large real allocations or a new seam. No public max DOM depth/count contract is declared, and building stress trees would introduce resource-exhaustion tests. `ft_file_document_source` and sink accept paths as caller inputs; do not propose escape/path traversal fixtures. Existing DOM path tests already cover ordinary missing segments and malformed segment forms. Keep PAR-90 held without expanding it into size stress, path-escape, or exploit-style cases.

## Parser accepted ledger and historical math

The prior parser_module.md ledger has 36 accepted MISSING rows, 3 STRENGTHEN rows, and 3 held MISSING parents PAR-88..90. This follow-up adds seven additive public state-guard MISSING rows (PF-G01..07), one non-additive strengthening row (PF-88-S01), and identifies fifteen exact MISSING leaves under open groups (PF-88-01..12 and PF-89-01..03). Those fifteen leaves remain non-additive while their grouped parents are still counted.

| Ledger item | MISSING contribution | Strengthen contribution | Rollup treatment |
|---|---:|---:|---|
| Prior parser_module.md accepted rows | 36 | 3 | Counted as before |
| New owner/state guards PF-G01..07 | 7 | 0 | Additive |
| New assertion PF-88-S01 | 0 | 1 | Strengthening only |
| PAR-88 leaf rows PF-88-01..12 | 12 | 0 | Nested under the one retained PAR-88 parent; not added |
| PAR-89 file-sink leaves PF-89-01..03 | 3 | 0 | Nested under the one retained PAR-89 parent; not added |
| PAR-88/89/90 grouped parents | 3 | 0 | Retained and counted once each; PAR-90 has no safe child |
| **Current rollup ledger** | **46 total MISSING (43 accepted + 3 held)** | **4 total STRENGTHEN** | **+7 MISSING net vs the prior 39 current MISSING rows; +37 vs the original 9 historical Parser MISSING rows** |

The twelve PAR-88 and three PAR-89 leaves are explicitly MISSING scope, but counting them in addition to the still-retained parent would double count. If the full historical parent scope is later decomposed, replace that parent count with the complete accepted child set and compute the net then. No global rollup file was changed.

## Regex PAR-98: allocation/compile retry support

The implementation catches `std::bad_alloc` in `regex_compile_pattern`, match/search/count operations, replacement, and capture search. The test target links the CMA module; `CMA.mk` includes `cma_global_overloads.cpp`, whose global `operator new` routes allocations through `cma_malloc`. `cma_set_alloc_limit` is a maximum requested allocation size, so it can reject global-new requests larger than the cap. This means the existing regex census statement that the CMA cap does not control standard-library allocations is too broad for allocations routed through the replacement global `operator new` in this build.

However, the public Regex functions are `noexcept` and construct local `std::regex compiled_regex` objects before entering their catch blocks. A cap applied before the public call could therefore affect an implementation-specific default-regex construction outside the catch. The cap is size-based rather than a fail-the-Nth-allocation hook, so source inspection alone cannot select compile versus cache-insertion failure, and it cannot prove the selected allocation is inside a caught region for the active standard-library implementation. The internal cache is thread-local and has two entries; it has no public cache lifecycle or eviction contract.

Disposition: PAR-98 remains one grouped MISSING parent and contributes no new accepted child/count here. A safe future fixture needs an observed, implementation-specific allocation request known to occur inside the caught compile/cache path, a test record showing that the cap rejected that request, a normal `FT_ERR_NO_MEMORY` result (no termination), and a valid retry after one cap reset. Do not claim exact compile/cache coverage from invalid-pattern tests, because those cover `std::regex_error`, not allocation failure. No runtime test or build was run.
