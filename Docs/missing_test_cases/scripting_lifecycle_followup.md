# Scripting engine lifecycle follow-up

**All planned Scripting cases passed.** See the [Scripting results](scripting_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

Native Windows source and exact FT_TEST body inventory for public `scripting_engine` lifecycle behavior. Reviewed `Libft/AGENTS.md`, `Modules/Scripting/scripting.hpp`, its README, `missing_test_cases/scripting.md`, and all 14 bodies in `test_scripting_engine.cpp`. The referenced `scripting_runtime_followup.md` does not exist in this workspace. The shared lifecycle contract controls expected results where source differs: user-facing methods on uninitialized/destroyed receivers abort; destroy is an idempotent no-op in those states; initialized self-move is a no-op; destroyed sources propagate destroyed state. Current source returns error codes for several of those lifecycle violations, recorded as mismatches below rather than adopted as test expectations.

## Public receiver lifecycle cases

Each row is one public method and one invalid receiver state. Use valid method arguments so the receiver lifecycle contract is the behavior under test. For methods producing outputs, provide valid output storage. Existing runtime behavior/argument tests initialize the engine first and therefore do not cover these cases.

| ID | Status | Method/state | One future FT_TEST assertion |
|---|---|---|---|
| SCR-R01 | MISSING | `register_native` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R02 | MISSING | `register_native` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R03 | MISSING | `set_operation_limit` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R04 | MISSING | `set_operation_limit` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R05 | MISSING | `execute` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R06 | MISSING | `execute` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R07 | MISSING | `compile` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R08 | MISSING | `compile` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R09 | MISSING | `verify_program` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R10 | MISSING | `verify_program` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R11 | MISSING | `execute_program` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R12 | MISSING | `execute_program` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R13 | MISSING | `serialize_program` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R14 | MISSING | `serialize_program` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R15 | MISSING | `deserialize_program` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R16 | MISSING | `deserialize_program` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R17 | MISSING | `get_last_diagnostic` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R18 | MISSING | `get_last_diagnostic` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R19 | MISSING | `find_native` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R20 | MISSING | `find_native` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R21 | MISSING | `get_native_name` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R22 | MISSING | `get_native_name` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R23 | MISSING | `get_native_manifest_hash` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R24 | MISSING | `get_native_manifest_hash` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R25 | MISSING | `get_operation_limit` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R26 | MISSING | `get_operation_limit` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R27 | MISSING | `invoke_native_id` on uninitialised receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |
| SCR-R28 | MISSING | `invoke_native_id` on destroyed receiver | Supply valid ordinary arguments and assert lifecycle abort. For output-taking APIs use valid sentinel outputs; this is a receiver-state assertion, not an argument-validation case. |

## Lifecycle and source/destination transitions

| ID | Status | Independent case | Exact assertion / reconciliation |
|---|---|---|---|
| SCR-L01 | TRACKED (SCR-L01) | Move an initialized source with an owned literal result into an already initialized destination that owns a different result. | Retained by `scripting.md`; assert destination owns the former source buffer/value, source relinquishes it, and both can be safely destroyed. |
| SCR-L02 | MISSING | Initialize an already initialized engine. | Shared lifecycle contract requires abort; source currently returns `FT_ERR_INVALID_STATE`, a contract mismatch. Assert abort as required by contract. |
| SCR-L03 | TRACKED (SC-L07-U) | Destroy a fresh uninitialized engine. | Assert success and state remains uninitialized; shared lifecycle contract specifies no-op destroy. |
| SCR-L04 | TRACKED (SC-L07-D) | Destroy an engine, then destroy it again. | Assert both calls succeed and destroyed state remains stable; shared lifecycle contract specifies idempotent no-op destroy. |
| SCR-L05 | MISSING | Move an initialized source into a destroyed destination. | Assert success, destination becomes initialized and owns source state; source becomes destroyed. The existing source-result move body only uses a default destination. |
| SCR-L06 | MISSING | Move an initialized engine into itself. | Assert success and retain native registration, operation limit, and owned result. No self-move body found. |
| SCR-L07 | MISSING | Move from a distinct uninitialized source. | Shared lifecycle contract requires source-state abort. Current `move` returns `FT_ERR_INVALID_STATE`; the contract takes precedence and this row records that implementation mismatch. |
| SCR-L08 | MISSING | Move from a distinct destroyed source. | Assert successful destroyed-state propagation to destination. Shared lifecycle contract allows destroyed-source propagation; current `move` returns `FT_ERR_INVALID_STATE`, so this is a contract mismatch, not a proposed expectation of that return. |
| SCR-L09 | COVERED | Move initialized source into an uninitialized destination with an owned literal result. | `test_scripting_engine_owns_literal_results_from_immediate_execution` proves destination owns the result after move, source relinquishes its buffer and can reinitialize, and destination destruction clears the owned buffer. Do not count this baseline again. |
| SCR-L10 | COVERED | Initialize an engine from its default state and use it successfully. | The existing runtime bodies initialize fresh engines and execute/register successfully; this is behavioral initialization coverage, not a separate lifecycle gap. |
| SCR-L11 | COVERED | Destroy a live engine and reinitialize the moved-from source. | The owned-result body reinitializes the moved-from source successfully; ordinary tests destroy live engines. This does not cover repeat-destroy or initialized-destination replacement. |

## Contract mismatch and scope notes

- The 28 receiver rows intentionally assert the shared lifecycle abort contract even where current methods return `FT_ERR_NOT_INITIALISED`, `FT_ERR_INVALID_ARGUMENT`, or proceed without an active-state check. They document required defensive coverage; they do not bless current returns.
- `initialize()` on an initialized receiver is also a shared contract abort case. Current implementation returns `FT_ERR_INVALID_STATE`; SCR-L02 captures the mismatch.
- `move` validates source state before transferring. Its current `FT_ERR_INVALID_STATE` return for an uninitialized or destroyed source conflicts with the shared source-state contract; SCR-L07 and SCR-L08 specify contract-required abort/propagation expectations.
- No separate copy-initialize API exists. `scripting_engine` is non-copyable and exposes only explicit `move`.
- `execute_program` and `verify_program` require a valid verified program fixture; serialize/deserialize rows use valid program/input buffers and initialized outputs. These are lifecycle cases only; no argument checks or malformed-program behavior is counted.
- No lifecycle row is inferred from native callbacks, bytecode, or Game/Voxel bridge tests; those tests exercise different APIs.

## Counts

**Count.** 33 additional lifecycle cases and three baseline references. The baseline keeps its destroy/reinitialize case as well. Use [the native lifecycle child fixture](errno_diagnostic_cases.md) for abort checks.
