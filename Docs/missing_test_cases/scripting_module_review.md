# Scripting broader review

**All planned Scripting cases passed.** See the [Scripting results](scripting_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

The public engine lifecycle, source compiler, verifier, bytecode I/O, native registry, and callback results were compared with the registered test bodies. Each missing case is an independent registration.

| Checklist | Additional missing cases | Existing registrations to correct |
|---|---:|---:|
| [Engine lifecycle](scripting_lifecycle_followup.md) | 33 | 0 |
| [Source and compilation](scripting_source_followup.md) | 27 | 2 |
| [Native callbacks and values](scripting_native_followup.md) | 33 | 2 |
| [Verifier and executor](scripting_execution_followup.md) | 42 | 2 |
| [Bytecode serialization](scripting_bytecode_envelope_followup.md) | 12 | 1 |
| **Broader review additions** | **147** | **6 distinct registrations** |

The original [engine ledger](scripting.md) and [runtime follow-up](runtime_followup.md#scripting) contribute four earlier lifecycle cases. The final module total is **151 missing cases**, including **37 lifecycle cases**. The failed compile and verifier fixtures share one existing registration and count as one correction. The two native lookup assertions likewise strengthen one existing registration.

## Fixes and test evidence

- Replace status returns or unchecked access on invalid ordinary receiver states with the required lifecycle abort. Preserve no-op destroy and destroyed-source propagation. The manifest test currently expects old inactive-receiver return codes and needs migration to the native abort fixture. [Engine lifecycle](scripting_lifecycle_followup.md)
- Report the latest source or runtime failure in diagnostics. Compilation records several parser errors, but some early returns leave stale diagnostics, and runtime failure can leave a successful compilation diagnostic. [Source and compilation](scripting_source_followup.md)
- Preserve caller results when direct native invocation reports an error. The callback currently receives the caller result pointer directly, while the top-level source wrapper stages its result. [Native callbacks and values](scripting_native_followup.md)
- Observe the literal-retention allocation after compilation and execution succeed. Distinguish initial allocation failure from growth failure with a live prior result. For serialized loads and rejected writes, check the full destination immediately after each failure. [Source and compilation](scripting_source_followup.md), [bytecode serialization](scripting_bytecode_envelope_followup.md)

The parser nesting budget and the unused token-limit constant need a single resource-limit policy. Callback success without a written result and logical short-circuit semantics also need contract decisions. These questions are held outside the missing-case total. Test implementation and native Windows verification remain pending.
