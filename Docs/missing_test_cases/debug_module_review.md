# Debug module review

[Verified Debug results and case index](debug_implementation_batch.md) cover the 24 planned Debug cases. Labels below reflect the original review. Compatebility cases are tracked separately.

The broader review covers `debug.cpp` and `debug.hpp`, the complete [Debug build manifest](../../mk/modules/Debug.mk). Both the compiled implementation and the public declarations were matched against the relevant test bodies. Debug uses free functions and has no class lifecycle cases.

| Module behavior | Inventory and evidence |
|---|---|
| Crash-trace enable, disable and diagnostic getters | [Public API inventory](debug.md) owns DB-Q01–04 and DB-Q12–13. Each toggle case covers its own state transition. The enabled flag controls module state, with no crash handler installed by these functions. |
| Trace writes and documented compatibility no-op | [Trace follow-up](debug_trace_followup.md) has four separate stderr cases. The existing frame-order body calls `cmp_stack_trace_print`, so it remains compatibility-layer evidence. |
| Address symbolization, source-location fallback and error publication | [Symbolization follow-up](debug_symbolization_followup.md) owns seven additional cases. The direct host tests cover success and combined truncation. The Windows reuse body also checks the five-byte location-only truncation status. |
| Native stack capture and renderer | [Compatibility diagnostics](compat_diagnostics.md) owns the lower-level implementation. The trace follow-up adds seven independently specified compatibility cases and identifies four aliases to earlier CDI cases. |

Unknown-address results depend on the platform and remain unspecified. The shared ordinary globals leave concurrent wrapper calls without a documented synchronization contract. Native backend failures and address cache behavior require the compatibility-layer fixtures already documented there. Debug's fallback formatting and error publication require separate wrapper assertions.

**24 ordinary Debug cases**, including 11 added in this review. Seven additional cases belong to Compatebility. Test implementation and Windows verification remain pending.
