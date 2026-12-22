# Historical Grouped Protocol and Runtime Residuals

Docs-only reconciliation of the historical **239 MISSING** grouped snapshot against the accepted changes in [missing_test_atomic_census.md](../missing_test_atomic_census.md) and [missing_test_scope_matrix.md](../missing_test_scope_matrix.md). The historical baseline remains separate. This note records no additional promotions or global rollup changes; it tracks historical IDs that remain without an accepted one-to-one replacement and their next unresolved scope.

## Historical grouped MISSING IDs still unretired

| Module | Unretired historical MISSING IDs | Accepted-table reconciliation | Next unresolved scope |
|---|---|---|---|
| API | API-04 (1) | API-01a/b and API-03a/b replace API-01/03. API-02a and API-14a/15a replace their corresponding entries. | Initialized-destination in-memory ownership and lock failure cases are specified. The live transport move scope remains open. See the [TLS owner audit](api_tls_owner_failures.md). |
| Networking | `NET-01`, `NET-02`, `NET-04`, `NET-08`, `NET-10` (5) | Accepted NET-17a replaces NET-17 one-for-one. The 251-case networking slice includes 49 socket/transport, 201 HTTP/2 owner-slice cases, and NET-17a. `NET-01/02` remain excluded from the socket/transport slice. | Complete `ft_socket` initialize/destroy transitions (`NET-01/02`); event-loop null/uninitialized calls (`NET-04`); transport double-destroy/reinitialize (`NET-08`); duplicate peer close/event behavior (`NET-10`). Reconcile against [socket/transport audit](networking_socket_transport.md), [HTTP/2 audit](networking_http2.md), and [atomic protocol detail](../missing_test_atomic_census.md#networking). |
| CrossProcess | None (0) | Accepted CP-06 and CP-07 each replace their matching historical grouped parent one-for-one. CP-WIN-01 remains an additional Windows timeout case; POSIX CP-04 is covered. | Reconcile remaining public process/message APIs, failure/partial-transfer states, and declaration/body coverage. See [CrossProcess audit](cross_process.md) and [atomic runtime detail](../missing_test_atomic_census.md#crossprocess). |
| Command | None (0) | All four historical MISSING parents are explicitly replaced by accepted `CMD-01`, `CMD-03`, `CMD-04`, and `CMD-05a–f`; `CMD-05` splits into six null-query outcomes. This yields 12 accepted cases and +8 net. | Historical-baseline reconciliation is complete for these IDs. `CMD-10` remains PROVISIONAL pending the undo-with-zero-redo-capacity contract; separately inventory remaining stack methods and state/zero-capacity behavior. See [Command audit](command.md) and [atomic runtime detail](../missing_test_atomic_census.md#command). |
| GPGR | `GP-L08`, `GP-L09`, `GP-O05`, `GP-O06` (4) | Accepted `GPG-L01` is an additional shader-move case; it does not retire any of these parents. The missing-uniform child of GP-O05 is already asserted by `test_gpgr_shader_use_and_uniform_forward_to_gl`; the parent remains unresolved for empty-source/log-query scope. | Empty-source results are held because only null rejection is an API guard and existing mocked compile-failure tests already cover each stage's failure cleanup; no distinct empty-text contract was found. `glGetShaderInfoLog`/`glGetProgramInfoLog` return `void`, so query failure has no observable status. Keep native-window lifecycle/move and native create failure held without deterministic seams. See [GPGR audit](gpgr.md), [runtime follow-up](runtime_followup.md#gpgr), and [atomic runtime detail](../missing_test_atomic_census.md#gpgr). |
| DUMB | `DU-O06`, `DU-O07`, `DU-O08`, `DU-O09`, `DU-O10` (5) | Five accepted ordinary outcomes replace the narrow DU-O13 parent with its two distinct control-query cases; DUMB-OWN-01 remains additive. | Continue remaining WAV structure/format boundaries, file write errors, sound-device control, and native create/retry paths. DU-O06/07/09 each retain broader unverified scope. See [DUMB ownership audit](dumb.md), [ordinary follow-up](dumb_cardgame_followup.md), and [atomic runtime detail](../missing_test_atomic_census.md#dumb). |
| Scripting | `SC-L07`, `SC-O06`–`SC-O12` (8) | SC-L06 is replaced one-for-one; SC-L07-U/D add two distinct destroy no-op cases while the grouped SC-L07 parent remains for unresolved broader scope. SCR-L01 is additive. | Resolve remaining SC-L07 source-state/method scope; register/compile/execute-program destroyed-state outcomes only after their public return/output guarantees are established. See [Scripting audit](scripting.md), [runtime follow-up](runtime_followup.md#scripting), and [atomic runtime detail](../missing_test_atomic_census.md#scripting). |
| CardGame | `CARDGAME-L12`, `CARDGAME-L13`, `CARDGAME-L14` (3) | Accepted CARDGAME-L04a replaces historical CARDGAME-L04; L12a/L13a/L14a are additional destroy cases while each parent remains open for held method-call scope. CG-LIFE-01 is additive. | Resolve destroyed-receiver method-call contracts in L12–L14. See [DUMB/CardGame follow-up](dumb_cardgame_followup.md) and the original Game/CardGame ledger. |

**Unretired historical MISSING parent IDs: 26** across these eight modules (API 1, Networking 5, CrossProcess 0, Command 0, GPGR 4, DUMB 5, Scripting 8, CardGame 3). This is an ID reconciliation subtotal, not a new backlog count; it does not alter the 239 historical total or any accepted atomic subtotal.

## Parent replacements already accepted

| Historical parent | Accepted replacement | Effect |
|---|---|---|
| `API-14`, `API-15` | `API-14a`, `API-15a` | One-for-one replacements; no net change to the grouped parent count. |
| `API-02` | `API-02a` | One-for-one replacement; no net change to the grouped parent count. |
| `NET-17` | `NET-17a` | One-for-one replacement; no net change to the grouped parent count. |
| `CMD-01`, `CMD-03`, `CMD-04` | Same IDs as accepted atomic cases | One-for-one replacements. |
| `CMD-05` | `CMD-05a`–`CMD-05f` | One parent replaced by six independent null-query cases. |
| `CP-06`, `CP-07` | Same IDs as accepted atomic cases | Two one-for-one replacements of the partial-frame receive and invalid-descriptor send parents. |
| `SC-L06` | `SC-L06` | One-for-one replacement; SC-L07 remains open for unresolved broader scope while SC-L07-U/D are additive cases. |
| `DU-O13` | `DU-O13-IS-DOWN-COUNT`, `DU-O13-WAS-PRESSED-COUNT` | One parent replaced by two distinct method/input cases. |
| `CARDGAME-L04` | `CARDGAME-L04a` | One-for-one replacement; CARDGAME-L12/13/14 remain open for other held scope. |

`CP-WIN-01`, `DUMB-OWN-01`, `GPG-L01`, `SCR-L01`, CFG-O-01, OBS-01, and the newly accepted method/state rows are additive except for the exact parent replacements listed above. Remaining rows in this crosswalk are historical MISSING scope only; they are not added a second time to atomic totals.
