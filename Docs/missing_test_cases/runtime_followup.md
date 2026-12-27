# GPGR and Scripting runtime follow-up

Windows source and registered `FT_TEST` body review, 2026-12-07. This is a docs-only follow-up plan for named historical grouped parents. No code, tests, or builds were changed or run. All proposed cases use existing mock seams, ordinary constructed owners, or safe public calls. No native driver failure testing is proposed.

Previously accepted additive IDs are `GPG-L01` and `SCR-L01`; neither is a replacement for a historical grouped MISSING parent.

## GPGR

Historical GPGR parents remain **4 MISSING**: GP-L08, GP-L09, GP-O05, and GP-O06. GPG-L01 remains additive and does not retire any historical parent.

| Historical scope | Status / next safe test body | Evidence and boundary |
|---|---|---|
| GP-O05 missing uniform location | COVERED by existing `test_gpgr_shader_use_and_uniform_forward_to_gl` | The body explicitly calls `shader.uniform("u_missing")` and asserts `-1`. Retire the atomic proposal `test_gpgr_shader_missing_uniform_location`; this covers only that exact behavior. GP-O05 itself remains MISSING. |
| GP-O05 empty vertex/fragment source | HELD | Production `initialize` rejects null pointers but delegates every nonnull string to GL. The historical review does not establish an empty-source contract, and existing compile-failure tests already force each stage to fail with the same cleanup outcomes. Do not add a test that merely repeats those failures with empty text unless a distinct documented forwarding/result contract is identified. |
| GP-O05 log-query failure | HELD | `glGetShaderInfoLog` and `glGetProgramInfoLog` have `void` signatures, so there is no query status to fail or map into a stable API error. Existing mocks can return an empty log string, but that does not represent a failed query. Do not prescribe an artificial driver failure or claim this scope covered. |
| GP-L08 / GP-L09 | HELD | They require live native window lifecycle and initialized-destination native resource replacement. The reviewed suite has no deterministic backend seam. Do not use a real window/driver as a test requirement. |
| GP-O06 | HELD | Native window creation failure/retry has no deterministic seam in the reviewed code. No native driver test is proposed. |

## Scripting

**All planned Scripting cases passed.** See the [Scripting results](scripting_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

Historical Scripting parents remain **9 MISSING**: SC-L06, SC-L07, and SC-O06 through SC-O12. SCR-L01 remains additive and does not retire any historical parent.

| Historical scope | Status / next safe test body | Expected assertions / evidence |
|---|---|---|
| SC-L06 | MISSING; `test_scripting_engine_destroy_then_reinitialize_clears_results` | Initialize; register one native; execute a literal to create owned result storage; destroy and assert `_result_string == nullptr`, capacity zero, and native count zero; initialize again, assert the old native is not found, register it again at ID 0, execute a fresh expression successfully, then destroy. Directly checks the engine's own resource and registry state. |
| SC-L07 destroy from uninitialized state | MISSING; `test_scripting_engine_destroy_from_uninitialized_state` | On a fresh engine, assert `destroy()` returns success and leaves result storage null/capacity zero; then initialize and use it successfully. |
| SC-L07 destroy from destroyed state | MISSING; `test_scripting_engine_destroy_from_destroyed_state` | Initialize and destroy, then call destroy again; assert success and stable cleared result storage/native count. |
| SC-L07 register/compile/execute-program after destroy | HELD | Source returns `FT_ERR_NOT_INITIALISED` for these operations, but the public README does not define their state-specific return/output guarantees. Do not pin those implementation details in new tests until the public lifecycle contract specifies them. The existing destroyed-state manifest-hash test covers only that named getter. |

The two SC-L07 destroy cases follow the authoritative lifecycle rule in `Libft/AGENTS.md`: destroy from uninitialized or already-destroyed state is a successful no-op. The remaining scripting parents SC-O06–SC-O12 are not expanded here; their already listed atomic cases remain the next runtime follow-up work.

## Counts and net

- Historical grouped MISSING parents retired by this note: **0**.
- GPGR and Scripting historical parents: **13 combined before, 13 after** (GPGR 4 + Scripting 9). The preserved overall historical snapshot remains **239 MISSING / 140 lifecycle MISSING**.
- GPGR historical MISSING parents: **4 before, 4 after**. One exact atomic child proposal is already covered by an existing body; empty-source and log-query details stay held, as do native-window scopes.
- Scripting historical MISSING parents: **9 before, 9 after**. Three safe lifecycle-state FT_TEST bodies are specified for SC-L06/SC-L07; the three operation-state cases remain held pending a public contract.
- New FT_TEST bodies specified in this note: **3** (one SC-L06 reinitialize case and two SC-L07 destroy-state cases). Net historical grouped parent change: **0**. These are documented follow-up candidates, not implemented tests or accepted parent replacements.
- Atomic child triage in the referenced proposal table: **1 MISSING → COVERED** (uniform `-1` is already asserted) and **5 MISSING → PROVISIONAL** (two GP-O05 inputs plus three contract-unclear Scripting state calls); **0 new atomic MISSING rows**. This changes neither the historical grouped counts nor the two accepted additive IDs.
