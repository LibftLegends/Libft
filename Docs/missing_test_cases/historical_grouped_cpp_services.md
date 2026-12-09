# Historical grouped MISSING reconciliation: C++ through Services

Documentation-only crosswalk for the original snapshot in `Docs/missing_test_case_count.md` against the accepted or status-bearing focused sidecars listed below. Historical grouped IDs are not additive to atomic children. Where a sidecar does not explicitly establish a parent mapping or acceptance, this note preserves the historical status and records the gap instead of inferring retirement. No global rollup or source/test/build file was changed.

## C++ and Template

Historical MISSING rows in the snapshot:

- C++: `CPP-L02`, `CPP-L05`, `CPP-L06`, `CPP-L07`, `CPP-L09`, `CPP-L13`, `CPP-L14`, `CPP-L19`, `CPP-L24`, `CPP-L28`, `CPP-O01`, `CPP-O02`.
- Template: `TPL-L02`, `TPL-L05`, `TPL-L07`, `TPL-L09`, `TPL-L10`, `TPL-L11`, `TPL-L13`, `TPL-L14`, `TPL-L15`, `TPL-L18`, `TPL-L19`, `TPL-L20`, `TPL-L21`, `TPL-L22`, `TPL-L23`, `TPL-L27`, `TPL-L28`, `TPL-L29`, `TPL-L30`, `TPL-L32`, `TPL-L33`, `TPL-L34`, `TPL-O01`, `TPL-O03`, `TPL-O04`, `TPL-O05`, `TPL-O07`, `TPL-O08`, `TPL-O09`, `TPL-O11`, `TPL-O12`, `TPL-O15`, `TPL-O16`, `TPL-O17`, `TPL-O18`, `TPL-O19`, `TPL-O20`, `TPL-O21`, `TPL-O23`.

| Historical ID(s) | Disposition against focused intake |
|---|---|
| `CPP-L28` | Superseded as a grouped label by `cpp_big_number.md` BN rows. The sidecar explicitly says the missing self/source/destination state cases remain gaps; do not retain CPP-L28 as an additional test or claim the family covered. |
| CPP-L24 | Existing outer lock cases and five [nested failure cases](cpp_file_copy_data_buffer_followup.md) specify supported copy and move failure paths. The [DataBuffer ownership follow-up](cpp_data_buffer_ownership_recovery.md) replaces the old entry and maps the cleanup and recovery checks to individual pending IDs. |
| CPP-L13/14 | Replaced by 27 cases in the [stream lifecycle audit](cpp_stream_lifecycle_followup.md). The audit identifies cross-wrapper coverage and two existing fixture repairs. |
| CPP-L02, CPP-O01/02 | Replaced by nine cases in the [string initialization and boundary audit](cpp_string_boundary_failures.md), with existing exact self-append and boundary assertions credited. |
| CPP-L19 | Excluded. The current header declares free copy helpers and has no class lifecycle. The [file and DataBuffer failure audit](cpp_file_copy_data_buffer_followup.md) specifies seven ordinary file-copy cases. |
| `TPL-L02`, `TPL-O01` | Parent rows are retired in `template_vector.md` into the VEC ledger. The accepted intake separately accepts 34 VEC cases; its note says these do not duplicate TPL-L02's move state transitions. Treat VEC acceptance and parent retirement as the canonical mapping; do not add both parent and children. |
| `TPL-L07`, `TPL-O05` | [Map guards](template_map.md) and the [ownership follow-up](template_map_followup.md) replace both parents. This also resolves the map component of provisional TPL-O25. |
| `TPL-L09` | Replaced by the [unordered map follow-up](template_unordered_map_followup.md). UMAP-LC-019 covers initialized self-move and UMAP-LC-021 covers destroyed-source propagation. The raw-storage uninitialized self-move fixture is tracked separately. Deleted move helpers and copy/move constructors are out of scope. |
| `TPL-L32`, `TPL-O12` | Replaced by the [string view review](template_string_view.md). The source-dependent null/positive-count case is enumerated separately. |
| `TPL-L18`, `TPL-O11` | Replaced by the [unique pointer review](template_unique_ptr.md). Reset replacement is a single behavior shared by both parents. Existing partial-array constructor rollback is credited, and direct allocation failure and scalar constructor deallocation are separate cases. |
| `TPL-L10`, `TPL-O07` | Replaced by the [ordered set review](template_set.md). It distinguishes lifecycle transitions, first insertion and growth allocation failures, and the pending key-construction rollback contract. |
| `TPL-L05`, `TPL-O03` | Replaced by the [deque review](template_deque.md). It distinguishes node transfer from element moves, and first insertion from populated node-allocation failure. `TPL-L04` was provisional and is resolved without a MISSING-parent retirement. |
| `TPL-L15`, `TPL-O04` | Replaced by the [circular buffer review](template_circular_buffer.md). Registered FIFO wrap is covered. Full rejection preservation, actual backing allocation failure, and lifecycle guards still need tests. |
| `TPL-L13`, queue portion of `TPL-O08` | [Queue review](template_queue.md) replaces the move parent and resolves queue allocation and construction scope. The stack review completes TPL-O08. |
| `TPL-L14`, priority queue portion of `TPL-O08` | [Priority queue review](template_priority_queue.md) replaces the lifecycle parent and resolves priority queue allocation and construction scope. The stack review completes TPL-O08. |
| `TPL-L11`, `TPL-O08` | [Stack review](template_stack.md) replaces the lifecycle parent and completes the shared allocation and construction entry after the queue and priority queue reviews. |
| `TPL-L35` | Historical provisional row expanded into the [callable wrapper review](template_function.md). The wrapper is exempt from owner lifecycle guards and no historical MISSING retirement applies. |
| `TPL-L19`, `TPL-O17` | [Optional review](template_optional.md) replaces the grouped lifecycle and access entries. Failed allocation and contained-object construction rollback are independent sites. |
| `TPL-L20`, `TPL-O18` | [Variant review](template_variant.md) replaces the grouped lifecycle and typed-access entries. It defines empty storage, alternative dispatch, and distinct pending construction failures. |
| `TPL-L21`, `TPL-O19` | [Tuple review](template_tuple.md) replaces the grouped lifecycle and field-access entries. It documents runtime access, compile-time argument rejection and distinct pending construction failures. |
| `TPL-L29`, `TPL-O15` | [Graph review](template_graph.md) replaces the grouped lifecycle and graph-operation entries. Vertex metadata, vertex payload, adjacency, and BFS/DFS temporary allocations are scoped independently. |
| `TPL-L30`, `TPL-O16` | [Matrix review](template_matrix.md) replaces the grouped lifecycle and dimension entries. It checks guarded binary operands, access bounds, backing allocation and arithmetic result ownership. |
| `TPL-L28`, provisional `TPL-O22` | [Event emitter review](template_event_emitter.md) replaces the lifecycle parent and scopes registry allocation, callback exceptions and reentrancy. Only TPL-L28 was historically MISSING. |
| `TPL-L22`, `TPL-L23`, `TPL-O09` | [Pool review](template_pool.md) replaces the grouped owner, handle and allocation entries. Outstanding handles need an explicit lifetime guarantee and the two resize allocations are separate from acquire. |
| `TPL-L34`, `TPL-O21` | [Trie review](template_trie.md) replaces the grouped lifecycle and lookup entries and distinguishes child allocation, edge growth and terminal allocation. Removal and prefix traversal are advertised in the README and absent from the public declarations. |
| `TPL-L33`, `TPL-O20` | [Result review](template_result.md) replaces the grouped state and value cases. Owner move and exception behavior require a source contract, separately from wrapper allocation failure. |
| `TPL-L31`, `TPL-O13` | Historical provisional entries expanded by the [standalone iterator review](template_iterator.md). Container iterators have separate contracts and neither entry subtracts a historical MISSING parent. |
| `TPL-O14`, `TPL-O24` | The [utility header audit](template_utility_headers.md) records the exact algorithm and Pair coverage and lists untested boundaries and overloads separately. Both historical rows were COVERED, so the new cases do not retire a historical MISSING parent. |
| `TPL-O26` | Historical provisional entry expanded by the [container serialization review](template_container_serialization.md). It distinguishes scalar conversion, staged JSON and YAML cleanup, and pending source contracts. |
| `TPL-L27` | [Void promise review](template_promise_void.md) replaces the specialization lifecycle parent. TPL-O23 remains open for broader future and promise behavior. |
| `TPL-L26` | Historical provisional entry expanded by the [value promise review](template_promise_value.md). TPL-O23 is reconciled in the value future review. |
| `TPL-L25` | Historical provisional entry expanded by the [void future review](template_future_void.md). TPL-O23 is reconciled in the value future review. |
| `TPL-O23` | [Value future review](template_future_value.md#historical-integration-entry) completes the four promise/future crosswalks. Pending behavior is assigned to the matching promise and future specialization or to the Threading scheduler integration. |
| `TPL-L16` | Historical provisional entry expanded by the [shared pointer reconciliation](template_sharedptr_followup.md). Existing TPL-L17/O10 results and drafted TPL-O27/O28 remain credited separately. |
| Other Template IDs listed above | Residual historical MISSING. No accepted-sidecar parent crosswalk was found for these IDs in `template_map.md`, `template_unordered_map.md`, or `template_vector.md`; do not infer coverage from neighboring class tests. Specific semantics may be superseded elsewhere, but need an explicit parent mapping before retirement. |

**Discrepancy:** The original snapshot labels TPL-L02 as missing, while the vector sidecar's child ledger is broader and separately accepted. Its own explicit note says VEC rows are independent public guard cases and do not duplicate move transitions. Preserve that boundary; do not silently map all vector lifecycle coverage to the old parent.

## Math, Geometry, RNG, and CLI

| Historical ID(s) | Disposition against focused intake |
|---|---|
| `MATH-01`, `MATH-03` | Retired as COVERED by `math_owners.md`: repeated destroy is directly asserted for dual and spline. |
| `MATH-02`, `MATH-04` | `math_owners.md` confirms initialized self-move gaps; these were not MISSING rows in the original snapshot, so no old M parent retirement/count change applies. |
| `GEOM-01/02/03`, `GEOM-11/12` | Retired as COVERED by `geometry.md` direct body evidence. `GEOM-07` was already COVERED in the historical snapshot and is only corroborated by the sidecar; it is not a retired MISSING parent. |
| `GEOM-08/09` | Retire the two grouped parents and replace with `GEOM-Q01–Q06` in the focused sidecar. The six cases distinguish ray rejection outcomes; `GEOM-Q07/08` remain provisional and do not add accepted cases. |
| `RNG-01` | Replaced one-for-one by RGS-L03 in the [stream follow-up](rng_stream_lifecycle.md). The local `RNG-01` seed test in `rng.md` is unrelated. |
| CLI historical rows | The original count lists `CLI-01..08` as PROVISIONAL and `CLI-09..11` as COVERED; there are **zero historical CLI MISSING parents** to retire. `cli.md` records 51 accepted MISSING cases, but those are atomic additions, not replacements of historical MISSING rows. |

Math helper and owner sidecars include accepted/locally audited rows but do not map every old Math parent. In particular historical `MATH-05/06` were provisional in the original snapshot; the owner audit now resolves individual repeated-destroy and self-move cases, but they must not be retroactively treated as old MISSING-parent retirements. The helper slice in `math.md` says its 14 candidates are local and not yet admitted to parent count. No unsupported global net is calculated.

## Threading

- The only original Threading row with MISSING status, `TH-G02`, is replaced by **TCS-L01** in the [thread and barrier follow-up](thread_owner_barrier_cancel.md). The existing tests establish nonexecution. TCS-L01 specifies exact-once release of the queued callable's capture. The cancelled future's terminal behavior remains a separate contract hold.
- `TH-C01..C06` were already COVERED or DRAFTED in the original snapshot, not historical MISSING parents.
- Focused accepted sidecars (`thread_pool_lifecycle.md`, `blocking_queue.md`, `task_scheduler_lifecycle_guards.md`, `scheduled_task_state_handle.md`, `pthread_synchronization.md`) add many independently scoped cases. The TH-G02 replacement is limited to TCS-L01. The other accepted families retain their existing counts.

## Services

| Owner | Historical MISSING IDs | Reconciliation / residual |
|---|---|---|
| Application | `APP-L5`, `APP-L6`, `APP-L7`, `APP-L8` | `application_lifecycle.md` refines these to `APP-L5a`, `APP-L6a`, `APP-L7a`, `APP-L8a` (missing), with `APP-L7`'s old paired wording combined into one same-instance reuse case. `APP-L8b` is provisional. No accepted-parent intake row was found; retain historical M rows as residual lineage, not net additions on top of their children. Auth/storage delegated open/load failures stay with Storage. |
| Analytics | `AN-L5`, `AN-L6`, `AN-L7`, `AN-O1` | `analytics.md` expands to accepted sidecar set `AN-L5u`, `AN-L5a`, `AN-L6`, `AN-L7b`, `AN-O1a–e` (11 total sidecar MISSING rows), while repeated runtime shutdown and other policy/seam cases remain provisional. Parent snapshots do not appear in the global accepted reconciliation table; record the local replacement arithmetic as 11 children replacing four parents (+7 local), but do not mutate global totals here. |
| Logger | `LOG-L10`, `LOG-O3` | Explicitly accepted in `missing_test_case_reconciliation.md`: 16 child cases replace both historical parents (+14 overall, +14 lifecycle). `LOG-L06/L11` remain outside that accepted slice; do not treat them as additional count. |
| Observability | `OBS-L6`, `OBS-L7`, `OBS-O2` | `observability.md` accepts `OBS-01` and OBS-L6. OBS-L6 replaces its historical parent one-for-one; L7 and O2 remain held historical MISSING. Total module count is 2 accepted, net +1. |
| Sink | `SNK-O3` | Remains historical MISSING but HELD pending whether counted spans promise embedded-NUL/binary semantics. `sink.md` accepts independent SNK-S01 zero-length counted message (+1 overall, +0 lifecycle); it does not retire or cover O3. Keep O4 provisional. |
| Storage | `STO-L5`, `STO-O3`, `STO-O4`, `STO-O5` | `storage.md` maps L5 to L5a/b MISSING and L5c COVERED; O3 narrows (parse rollback covered; open/type failure provisional; initialization retry remains STO-I1/I2); O4 is COVERED; O5's single-set behavior is covered while multi-op callback failure/reentrancy stays provisional. Retire these grouped labels only at their explicit narrowed children/statuses. The 46-case Storage sidecar includes many added cases and must not be summed as a 46-case replacement for these four parents. |

## Arithmetic and uncertainty boundary

- Definite historical parent effects documented in the accepted reconciliation index: Logger +14, Observability +1. Geometry's six Q children replace two old parents (+4), but are not listed as global accepted intake in that index.
- Local sidecar arithmetic only: Analytics 11 cases replace four historical parents (+7); Sink adds one independent case and retires none; Storage's four historical parents are narrowed/split as described, but no single net is inferred across mixed covered/provisional/missing descendants.
- No accepted-sidecar proof found for full retirement of the remaining C++/Template or Application historical MISSING parents. Keep them as exact residual lineages and resolve their child maps before changing the hybrid rollup.
- Excluded HTML rows throughout. No source, tests, builds, or global rollup changes were made.
