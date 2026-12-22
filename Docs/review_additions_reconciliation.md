# Review additions and historical-group reconciliation

The [review checkpoint](review_checkpoint.md) supersedes this intermediate count snapshot. The final rollup classifies the HTTP/2 U/D operation guards as lifecycle cases, keeps the published pool lifecycle subtotals, and includes the reconstructed 217-case CPP_class baseline. This note preserves the older grouped-lineage investigation.

Read-only reconciliation of `missing_test_scope_matrix.md`, `missing_test_atomic_census.md`, the accepted case index, and the five historical grouped crosswalks. No source, test, or global count tracker was changed. No tests were run.

## Accepted independent additions

The atomic census reports **15,246 accepted MISSING registrations**, plus **8 COVERED references** and **481 strengthen-existing tasks**. The registration denominator is new independently runnable MISSING cases; covered references and corrections are separate work items. This 15,246 figure is supported by the census snapshot, not by summing a fresh module ledger in this note.

The scope matrix explicitly publishes lifecycle/ownership and ordinary splits for 19 modules. The 19 entries that state both buckets subtotal **4,907** (2,693 lifecycle/ownership; 2,214 ordinary). Two additional one-sided statements classify CLI as 10 ownership + 149 ordinary and Sink as 13 ordinary. Further ledger review supplies complete splits for Template, Networking and Threading, and a partial split for CPP_class. The census's **8,666 lifecycle MISSING** is the hybrid backlog lifecycle count, not the lifecycle subset of the 15,246 accepted additions; subtracting it or treating it as the additions split would mix denominators.

| Module | Accepted MISSING | Lifecycle/ownership | Ordinary | Evidence status |
|---|---:|---:|---:|---|
| Analytics | 173 | 85 | 88 | Explicit matrix split |
| API | 404 | 285 | 119 | Explicit matrix split |
| Application | 269 | 192 | 77 | Explicit matrix split |
| BMP | 190 | 86 | 104 | Explicit matrix split |
| CardGame | 990 | 707 | 283 | Explicit matrix split |
| CLI | 159 | 10 | 149 | Explicit matrix split (ownership) |
| Command | 28 | — (17 setup/query) | 11 | Matrix split is setup/query vs ordinary; lifecycle/ownership classification not stated |
| Compression | 124 | 22 | 102 | Explicit matrix split |
| Config | 119 | 45 | 74 | Explicit matrix split |
| CrossProcess | 23 | 18 | 5 | Explicit matrix split |
| Crypto | 153 | 68 | 85 | Explicit matrix split |
| Encryption | 250 | 118 | 132 | Explicit matrix split |
| Game | 1,425 | 1,381 | 44 | Explicit matrix split |
| GPGR | 47 | 41 | 6 | Explicit matrix split |
| HTML | 217 | 86 | 131 | Explicit matrix split |
| Logger | 319 | 187 | 132 | Explicit matrix split |
| Observability | 87 | 31 | 56 | Explicit matrix split |
| Parser | 414 | 291 | 123 | Explicit matrix split |
| RNG | 397 | 213 | 184 | Explicit matrix split |
| Scripting | 151 | 37 | 114 | Explicit matrix split |
| Sink | 13 | 0 | 13 | Explicit matrix ordinary-only statement |
| Time | 228 | 46 | 182 | Explicit matrix split |
| URI | 93 | 18 | 75 | Explicit matrix split |

The subtotal and partial classifications above are not additional registrations beyond 15,246. Matrix totals for modules without a complete split are retained as published; they are not enough to assign lifecycle vs ordinary. In particular, module rows saying “including N lifecycle cases” describe only that subset or that pass, not necessarily the total-module split.

## Additional module splits from reviewed ledgers

| Module | Accepted MISSING | Lifecycle/ownership | Ordinary | Basis and confidence |
|---|---:|---:|---:|---|
| Template | 1,889 | 1,155 | 734 | High: sums the 29 accepted component inventories in the census, using their published per-component splits. The component totals reconcile exactly to 1,889. |
| Networking | 987 | 782 | 205 | High: baseline 251 decomposes to 49 socket/transport lifecycle, 103 HTTP/2 lifecycle, 98 HTTP/2 operational, and one NET-17a lifecycle. Broader review adds 629 lifecycle/ownership and 107 ordinary. |
| Threading | 758 | 586 | 172 | Medium-high: previous 421 plus 337 net additions. The 337 additions split 291/46. The 421 prior split is reconstructed from eight scoped ledgers plus the pool ledger; see classification note below. |
| CPP_class | 714 | 265 known | 232 known | Medium: the five documented review passes sum to 497 (265/232). The accepted total is 714, so **217 earlier accepted cases remain unclassified** by the available module summary/ledger arithmetic. Do not present 265/232 as the full module split. |

**Template reconstruction.** The 1,889 total is the sum of: utility headers 0/33; vector 59/21; map 79/26; unordered_map 105/54; string view 57/27; unique pointer 52/32; set 43/25; deque 52/36; circular buffer 46/24; queue 30/30; priority queue 56/33; stack 44/24; callable wrapper 0/25; optional 49/21; variant 42/24; tuple 39/20; graph 44/32; matrix 56/38; event emitter 44/24; pool 39/17; trie 28/18; result 16/12; iterator 33/16; serialization 0/44; void promise 15/11; value promise 17/15; void future 30/14; value future 28/14; shared pointer 52/24. Each pair is lifecycle/ownership then ordinary. The vector total includes its 8-case VC reconciliation; unordered_map includes its 33 UMAP owner cases. These are disjoint, per the reconciliation sheet.

**Threading reconstruction.** The earlier 421 decomposes into 380 cases with published splits (state/handle 13/12; thread/barrier/cancellation 36/6; earlier thread slice 15/19; blocking queue 16/10; scheduler 58/3; once/latch/queue 49/29; cancellation 49/19; lock guards 26/20) plus the 41 MISSING thread-pool rows. Source/method classification assigns TP-G01–06, TP-G07a, TP-G08/09, TP-G12a/b, TP-G14b/c/d, TP-G15, TP-G17a/b, TP-G18a/b, TP-G20a/b, TP-G21a/b, TP-G22a/b, TP-G23a/b, TP-G24a/b, TP-G30/31 to lifecycle/ownership (33); TP-G07b, TP-G10/11, TP-G13a/b, TP-G14a, TP-G25a/b to ordinary operations (8). This is medium confidence because the pool ledger itself gives a 41 MISSING total without a bucket split. Then prior = 295/126; plus 291/46 net additions gives 586/172.

**CPP_class reconstruction.** Documented passes: 148 cases (93/55), file/stream 127 (64/63), DataBuffer/Big Number 22 (12/10), arithmetic/guards 137 (93/44), final 63 (3/60). Together these are 497 cases (265/232), comprising the final pass plus 434 of the 651 previously accepted cases. The remaining 217 earlier accepted rows have no complete, nonoverlapping lifecycle/ordinary breakdown in the current aggregate ledgers. Their labels and method families must be classified before claiming a complete module split.

Across all module classifications previously verified from the matrix plus these new splits, **9,210 / 15,246** cases now have a complete lifecycle/ownership vs ordinary classification: **5,491 lifecycle/ownership and 3,719 ordinary**. The remaining **6,036** comprise the 217 unclassified CPP_class cases plus 5,819 in other modules whose authoritative aggregate ledgers still lack a full split. This sum is exact at the stated confidence boundary; it is not the hybrid 8,666 lifecycle backlog.

## Protocol/runtime historical carryover crosswalk

The protocol/runtime sidecar lists 26 IDs as unretired, but later accepted ledgers retire three of those. This table supersedes that sidecar's residual subtotal for these IDs:

| Old ID(s) | Current disposition | Canonical case / residual confidence |
|---|---|---|
| `API-04` | Still active residual, narrowed to live-transport move scope. `API-04a` is a scoped candidate only; `API-04b` rollback is unaccepted. | Retain one historical parent; no accepted replacement. High confidence. |
| `NET-01`, `NET-02`, `NET-04` | Still active. NET-01/02 are explicitly excluded from the new socket subtotal as durable protocol rows; later event-loop/DNS cases cover null wrapper APIs and idempotent destroy, not `event_loop_run` null/uninitialized behavior. | Retain three historical rows. High confidence. |
| `NET-08` | Retire the grouped parent: the existing suite covers transport reinitialize after destroy; accepted `NET-LX02` specifies repeated destroy of the same transport. Together they cover its distinct assertions. | Canonical: `NET-LX02` plus existing reinitialize body. High confidence. |
| `NET-10` | Still active: duplicate close of a peer and exactly-one terminal event is not asserted by the later transport lifecycle, event-loop or WebSocket rows. | Retain one historical row. High confidence. |
| `GP-L08`, `GP-L09` | Retired one-for-one by accepted `GPW-15` and `GPW-20` in the GPGR window review. | Two canonical successors. High confidence; the older runtime/crosswalk prose saying they remain held is stale. |
| `GP-O05` | Historical parent remains as a held residual per the GPGR broader review. Missing uniform is covered; empty-source behavior lacks a contract and GL log-query APIs have no failure status. | Keep one held lineage row for accounting, but do not create an ungrounded runnable test. Medium-high confidence. |
| `GP-O06` | Historical parent remains as residual scope; GPW-24–32 refine native creation fault sites, but the broader review explicitly retains residual scope. | Keep one narrowed parent pending complete scope mapping. Medium confidence. |
| `DU-O06`–`DU-O10` | All five remain active but narrowed. Accepted children cover only RIFF-short, zero-channel, and invalid-spec outcomes; other WAV, file I/O, device and render outcomes remain. | Keep five residual parent lineages alongside only disjoint accepted children. High confidence. |
| `SC-L07`, `SC-O06`–`SC-O12` | Still active. SC-L07-U/D and source-boundary children are tracked as partial descendants; broader state/output/serialization/native behavior remains held or unexpanded. | Keep eight narrowed residual parents. High confidence that scope remains; exact child-to-parent completion is partial. |
| `CARDGAME-L12`–`CARDGAME-L14` | Still active residuals. Their destroy children are accepted, but post-destroy `push/pop`, replay access/append, and collection access remain held pending lifecycle contract. | Keep three narrowed parent lineages. High confidence. |
| **Revised protocol/runtime subtotal** | **23 active historical residual IDs; 3 retired** | `NET-08`, `GP-L08`, and `GP-L09` are no longer carryovers. |

The protocol/runtime crosswalk's active residual list is **23 IDs**, down from its superseded 26-ID list. Do not subtract these three from the global 39 carryover arithmetic yet: GP-L08/09 already appear as one-for-one retirements in the accepted GPGR module arithmetic, and the census does not provide a current ID manifest showing whether NET-08 is already netted. The earlier “13 other IDs” derivation in this note was unsupported because it treated the stale 26 as an exhaustive subset of the 39; it is withdrawn. The global 39 remains an arithmetic difference, not a reconciled list.

## Reconciliation decision

The verified results are 15,246 accepted independent MISSING additions; 8 covered references; 481 existing-body correction tasks; and **9,210** additions with complete lifecycle/ownership vs ordinary classification: **5,491 lifecycle/ownership and 3,719 ordinary**. The remaining **6,036** additions still need split provenance (including the 217 unclassified CPP_class cases) before a complete all-module split can be reported.

For the historic carryover, the protocol/runtime crosswalk now has 23 active residual IDs, but the **39-group global arithmetic has no complete ID manifest**. Several crosswalks contain stale counts, partial replacements, or unresolved identities. No exact count of the remaining IDs follows from the stale 26-ID subtotal. Resolve each historical crosswalk and confirm its retired parents are already reflected in accepted module net counts before changing the global census.

### Stale or conflicting lineage statements requiring correction

| Existing claim | Higher-authority/current evidence | Disposition |
|---|---|---|
| `historical_grouped_io_formats.md` says `PAR-98` and `PAR-100` remain open after the original 25 Regex cases. | `regex.md` says the broader review replaces both, and the scope matrix lists 71 Regex cases with PAR-98/PAR-100 replaced. | Treat the historical crosswalk sentence as stale; do not retain those two as carryovers. |
| `historical_grouped_game_voxel.md` reports the earlier 17-case VX registry/placement expansion. | The scoped follow-up audit now decomposes 50 independent API/handle/placement cases, but no global tracker import is authorized by that audit. | Keep historical arithmetic based on the census's accepted snapshot until a separately reviewed intake updates it; do not infer 33 extra accepted registrations from the sidecar alone. |
| `historical_grouped_cpp_services.md` labels all remaining Template IDs as “residual” without enumerating which parents still lack accepted mappings. | It lists the historical baseline IDs and many replacement sheets, but no exact residual set. | This prose is not a canonical residual manifest. Generate an ID-by-ID crosswalk before retiring or adding parent lineages. |
| `historical_grouped_io_formats.md` has inconsistent File/Filesystem ownership for `FS-L-02` and says Filesystem retires `FS-L-07` while describing only rename coverage and leaving write/close provisional. | `file_owner.md` assigns `FS-L-02` to File as provisional and removes it from confirmed missing arithmetic; scope-matrix and atomic-census descriptions differ on exact owner/status. | Preserve as an unresolved lineage discrepancy; do not count as a new accepted case or claim complete retirement. |
| `historical_grouped_io_formats.md` gives Compression 4 historical MISSING in the aggregate, but the detailed snapshot yields only three named identities. | No canonical fourth identity is cited by the accepted case index. | The fourth slot is an arithmetic anomaly, not a row to invent. |

