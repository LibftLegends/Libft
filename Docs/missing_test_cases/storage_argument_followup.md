# Storage `kv_store` argument lifecycle follow-up

[Storage argument states draft registrations](storage_arguments_drafts.md) are awaiting compilation and execution. The original audit follows.

Native-Windows inventory of public `kv_store` arguments whose types have lifecycle state or transferred ownership. Reviewed `Libft/AGENTS.md`, `storage.md`, `kv_store.hpp`, public operation implementations, and actual `Test/Test/test_storage_kv_store*.cpp` bodies. Each missing row is one argument and one lifecycle state. AGENTS lifecycle misuse expectations apply to these object arguments: uninitialized/destroyed lifecycle objects require abort behavior where the API consumes or uses them. Several source paths currently return ordinary error codes instead; those rows record the required assertion and the mismatch. Caller-side store receiver state remains excluded under `storage.md`'s scope note. No source/tests/build/rollup edits and no tests run.

## New missing cases

For uninitialized embedded `ft_string` fields, create a valid record, insert it into its vector, then use actual C++ object lifetime operations (`destroy_at` followed by default `construct_at`) on the selected member. Do not write the state byte directly. Initialize-then-destroy creates destroyed state. Use a Windows child-process death fixture for abort cases when the in-process signal catcher would skip destruction of initialized locals or leave resources behind.

| ID | Status | Public argument and state | One future test and exact assertion |
|---|---|---|---|
| STO-A01 | MISSING | `kv_insert_if_absent` key: uninitialized | With a live store and initialized value, pass a fresh key. Assert lifecycle abort. Current method returns `FT_ERR_INVALID_ARGUMENT`; that is a source/contract mismatch. |
| STO-A02 | MISSING | `kv_insert_if_absent` key: destroyed | Repeat with an initialized-then-destroyed key and live value. Assert lifecycle abort; current method returns invalid argument. |
| STO-A03 | MISSING | `kv_insert_if_absent` value: uninitialized | Use a live key and fresh value. Assert lifecycle abort; current method returns invalid argument. |
| STO-A04 | MISSING | `kv_insert_if_absent` value: destroyed | Use a live key and destroyed value. Assert lifecycle abort; current method returns invalid argument. |
| STO-A05 | MISSING | `kv_apply` operations vector: uninitialized | In an isolated Windows child, call `kv_apply` on a live store with a fresh vector. Assert the vector lifecycle guard aborts before store mutation. `apply_operations` calls `size()` without validating the vector first. |
| STO-A06 | MISSING | `kv_apply` operations vector: destroyed | Same with the vector initialized then destroyed. |
| STO-A07 | MISSING | `kv_apply` SET key: uninitialized | Prepare one valid SET record in an initialized vector, reconstruct the embedded key as a fresh `ft_string`, and call `kv_apply`. Assert lifecycle abort. Current code returns `FT_ERR_INVALID_ARGUMENT`. |
| STO-A08 | MISSING | `kv_apply` SET key: destroyed | Same with the embedded key destroyed. Assert lifecycle abort; current code returns invalid argument. |
| STO-A09 | MISSING | `kv_apply` SET value: uninitialized | Prepare a valid SET record, reconstruct its embedded value as a fresh string, and call `kv_apply`. Assert lifecycle abort; current code returns invalid argument. |
| STO-A10 | MISSING | `kv_apply` SET value: destroyed | Same with the embedded value destroyed. Assert lifecycle abort; current code returns invalid argument. |
| STO-A11 | MISSING | `kv_apply` DELETE key: uninitialized | Prepare a batch of two DELETE records, reconstruct the second key as a fresh string, and call `kv_apply`. Assert lifecycle abort before the first deletion. `apply_deletions_locked` currently returns `FT_ERR_INVALID_ARGUMENT`. |
| STO-A12 | MISSING | `kv_apply` DELETE key: destroyed | Same with the embedded key destroyed. Assert lifecycle abort; current code returns invalid argument. |
| STO-A13 | MISSING | `kv_apply_incrementing` operations vector: uninitialized | In an isolated child, call with positive `counter_count`, a live store, and a fresh operations vector. Assert vector lifecycle abort before store mutation. |
| STO-A14 | MISSING | `kv_apply_incrementing` operations vector: destroyed | Same positive-counter fixture with the vector initialized then destroyed. |
| STO-A15 | MISSING | `kv_apply_incrementing` counter key: uninitialized | Prepare a valid leading SET counter in the vector, reconstruct its key as a fresh string, then call with `counter_count = 1`. Assert lifecycle abort. Current code returns invalid argument. Replaces grouped STO-T3d state coverage. |
| STO-A16 | MISSING | `kv_apply_incrementing` counter key: destroyed | Same with a destroyed key. Assert lifecycle abort. Replaces grouped STO-T3d state coverage. |
| STO-A17 | MISSING | `kv_apply_incrementing` counter value: uninitialized | Prepare a valid leading SET counter, reconstruct its value as a fresh string, then call with `counter_count = 1`. Assert lifecycle abort. Current code returns invalid argument. Replaces grouped STO-T3f state coverage. |
| STO-A18 | MISSING | `kv_apply_incrementing` counter value: destroyed | Same with destroyed value. Assert lifecycle abort. Replaces grouped STO-T3f state coverage. |
| STO-A19 | MISSING | `import_snapshot` entries vector: uninitialized | In an isolated child, call with a live store and a fresh entries vector. Assert vector lifecycle abort. `import_snapshot` reaches `entries.size()` while holding the store lock. |
| STO-A20 | MISSING | `import_snapshot` entries vector: destroyed | Same with the vector initialized then destroyed. |
| STO-A21 | MISSING | `import_snapshot` entry key: uninitialized | Build a one-entry vector from a valid entry, reconstruct its key as a fresh string, and import. Assert lifecycle abort. Current code returns `FT_ERR_INVALID_OPERATION`. |
| STO-A22 | MISSING | `import_snapshot` entry key: destroyed | Same with a destroyed key. Assert lifecycle abort; current code returns invalid operation. |
| STO-A23 | MISSING | `import_snapshot` entry value: uninitialized | Build a valid one-entry vector, reconstruct its value as a fresh string, and import. Assert lifecycle abort; current code returns invalid operation. |
| STO-A24 | MISSING | `import_snapshot` entry value: destroyed | Import with a destroyed entry value and assert lifecycle abort. Current `test_storage_kv_store_failed_snapshot_import_leaves_store_intact` instead asserts `FT_ERR_INVALID_OPERATION`; replace that assertion with the abort expectation in the existing body/child fixture. This is one missing state case, not an additional existing-body correction. |
| STO-A25 | MISSING | `export_snapshot` output vector: destroyed | Initialize then destroy the output vector, export from a live store, and assert success, initialized output state, and exact snapshot contents. `export_snapshot_locked` deliberately initializes any output vector not already in state 2; fresh-output use is already covered. |
| STO-A26 | MISSING | `export_key_suffixes` output vector: uninitialized | In a death fixture, pass a fresh output vector to a live store and assert lifecycle abort at its explicit output-state guard. |
| STO-A27 | MISSING | `export_key_suffixes` output vector: destroyed | Same with an initialized-then-destroyed output vector. |
| STO-A28 | MISSING | `write_snapshot` concrete memory sink: uninitialized | Pass a fresh `ft_memory_document_sink` to a live store and assert lifecycle abort at the sink guard. Use a Windows child fixture to isolate process termination. |
| STO-A29 | MISSING | `write_snapshot` concrete memory sink: destroyed | Initialize then destroy the concrete memory sink, call in a child, and assert abort at `write_all`. |
| STO-A30 | MISSING | `read_snapshot` concrete memory source: uninitialized | Pass a fresh `ft_memory_document_source` to a live store and assert lifecycle abort at concrete `read_all`; isolate in a child because `read_snapshot` has an initialized local string before dispatch. |
| STO-A31 | MISSING | `read_snapshot` concrete memory source: destroyed | Initialize then destroy the concrete memory source, call in a child, and assert abort at `read_all`. |
| STO-A32 | MISSING | `kv_apply` const input ownership on successful SET | Apply one valid SET and assert the const source vector and embedded key/value strings remain initialized with identical contents and buffer addresses, while the store contains copied data. Existing batch tests check the committed store, not input ownership. |
| STO-A33 | MISSING | `kv_apply_incrementing` trailing SET key: uninitialized | Use one valid leading counter followed by a SET with a fresh embedded key. Require lifecycle abort before rewriting the counter's working value. |
| STO-A34 | MISSING | `kv_apply_incrementing` trailing SET key: destroyed | Repeat with an explicitly destroyed trailing key. |
| STO-A35 | MISSING | `kv_apply_incrementing` trailing SET value: uninitialized | Use one valid leading counter followed by a SET with a live key and a fresh embedded value. Require lifecycle abort before rewriting the counter's working value. |
| STO-A36 | MISSING | `kv_apply_incrementing` trailing SET value: destroyed | Repeat with an explicitly destroyed trailing value. |
| STO-A37 | MISSING | `kv_apply_incrementing` trailing DELETE key: uninitialized | Use one valid leading counter followed by a DELETE with a fresh embedded key. Require lifecycle abort before rewriting the counter's working value. |
| STO-A38 | MISSING | `kv_apply_incrementing` trailing DELETE key: destroyed | Repeat with an explicitly destroyed trailing key. |

## Provisional ownership question

| ID | Status | Candidate | Reason held |
|---|---|---|---|
| STO-A-P1 | PROVISIONAL | `kv_insert_if_absent` with initialized rvalue strings on duplicate: assert whether the arguments remain owned or are consumed. | README guarantees ownership transfer on success but permits rvalues to be moved from on failure. Source has a precheck before moves when listeners are active, but the no-listener duplicate path reaches `insert_unique` after moving the strings. Do not prescribe blanket argument preservation or count this as missing until the failed-rvalue ownership contract is settled. |

## Existing ledger reconciliation and exceptions

- STO-L10/L11 already cover uninitialized store sources for copy/move initialize; STO-L14/L15 cover destroyed source propagation; STO-L12/L13 cover live self-calls. They are not repeated.
- STO-T3d and STO-T3f each currently combine uninitialized and destroyed counter-string state while prescribing ordinary `FT_ERR_INVALID_ARGUMENT`. Replace those two grouped rows with STO-A15–A18, which separate each state and require lifecycle abort under AGENTS. The four replacement rows replace two baseline MISSING rows: **+2 net**.
- The existing destroyed-value assertion in `test_storage_kv_store_failed_snapshot_import_leaves_store_intact` expects an ordinary error. STO-A24 supersedes that specific assertion with lifecycle-abort coverage; this is included once as a missing case and is not a second existing-body correction. The same body also has the independent allocation-failure coverage tracked as STO-S11.
- `export_snapshot` explicitly supports uninitialized output vectors by initializing them; existing bodies cover fresh output. The same code path supports destroyed output; STO-A25 is only the untested destroyed-state reuse.
- `export_key_suffixes` explicitly guards output-vector state and requires initialization. Its current test covers initialized output and staged replacement/failure preservation.
- `kv_store_operation` and `kv_store_snapshot_entry` remain value records with unresolved standalone lifecycle expectations; these rows concern their embedded strings as inputs to public `kv_store` APIs.
- DELETE operation `_value` is intentionally unused and may remain uninitialized/destroyed; do not add a lifecycle rejection case for that field. DELETE `_key` is required and has separate state cases above.
- Successful `kv_insert_if_absent` key/value buffer transfer is already covered. Failed-rvalue ownership is kept provisional as STO-A-P1.
- Document argument cases use concrete memory source/sink objects only; no lifecycle expectation is inferred for an abstract base or no-op base destroy operation.

## Counts and baseline attribution

- **38 granular MISSING rows** are listed (STO-A01–A38).
- Four rows (STO-A15–A18) replace two grouped MISSING rows (STO-T3d/f): replacement delta **+2**.
- The remaining 34 rows are additive to the original baseline. The total argument-state delta is **+36** after retiring the two grouped rows.
- **1 PROVISIONAL** ownership question (STO-A-P1), excluded from missing/net counts.
