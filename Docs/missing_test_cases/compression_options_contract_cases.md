# Compression options lifecycle and compatibility regressions

[Windows verification and case index](compression_implementation_batch.md) covers all 124 accepted cases and 17 existing tests strengthened. The original review follows.

The [Libft lifecycle rules](../../AGENTS.md) settle the first three expectations below. The class currently returns invalid-state errors in those branches. Record the intended outcomes as failing regression specifications, with the original IDs retained. Use a child process with captured stderr for the abort. For both destroy cases, inspect the fixture's state without using an accessor that requires initialization.

| ID | Independent test |
|---|---|
| CMP-LM01 | After a successful initialize, invoke initialize again in the child. Require the shared lifecycle diagnostic for this method and abort rather than normal exit. |
| CMP-LM02a | Destroy a real default-constructed object. Require `FT_ERR_SUCCESS`, unchanged U state and no optional mutex. |
| CMP-LM02b | Destroy an initialized object successfully, then destroy it again. Require `FT_ERR_SUCCESS`, unchanged D state and no optional mutex. |
| CSK-01 | Apply the speed preset to a default-constructed object. Require an initialized object with speed settings. Existing preset tests start with initialized receivers. |
| CSK-02 | Apply the speed preset to an explicitly destroyed object. Require reinitialization and speed settings. |
| CSK-03 | Apply the ratio preset to a default-constructed object. Require an initialized object with ratio settings. |
| CSK-04 | Apply the ratio preset to an explicitly destroyed object. Require reinitialization and ratio settings. |
| CSK-05 | With an initialized object and deliberate nondefault values, take one successful snapshot. Assert every field including both callbacks and shared context. Reuse the canonical snapshot representation for CSO-O20 and this test. |

Both presets currently call `initialize()` on every nonnull receiver and proceed on its existing invalid-state result. Preserve their existing ability to update initialized options when correcting duplicate public initialization, using a state check through the class. The existing preset-value tests already exercise that initialized compatibility path. The source also requires changing mutex cleanup routing without reentering the same transition mutex or introducing an unlocked publish/destroy interval. CMP-LM04 remains a source requirement.

The 40 CSO-X accessor candidates remain visible as an explicit behavior-inventory hold. Their methods currently have no guard, and the general lifecycle guide describes the shared helper for methods requiring initialized state. Settle the policy for these particular accessors, including `snapshot(nullptr)` validation ordering, before selecting per-method expected diagnostics. Retained field values after a bare destroy/reinitialize remain a separate unresolved contract.

**Count.** Seven lifecycle cases and one ordinary case. CMP-LM01/02a/02b were excluded from previously accepted counts. No historical accepted row was removed.
