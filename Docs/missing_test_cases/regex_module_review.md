# Regex broader review

The broader source and registered-test review is complete for all seven public functions in the [Regex manifest](../../mk/modules/Regex.mk). The [public API baseline](regex.md) and [ownership follow-up](regex_owner_broader_followup.md) account for 29 previous cases.

| Follow-up | Accepted additions |
|---|---:|
| [Matching, captures, replacement, and cache behavior](regex_behavior_broader_followup.md) | 26 |
| [Compile, cache, and runtime failure boundaries](regex_fault_boundary_followup.md) | 16 |

This pass adds **42 ordinary cases** and one existing-body correction. The two grouped parents, PAR-98 and PAR-100, are replaced by individual cases. Regex now has **71 independently specified missing cases**, a net increase of **69** from its historical representation.

Create deterministic per-stage failure fixtures and verify actual native allocation denial where the test build routes the selected call through Libft's allocator. Confirm cache slot consistency if assignment throws after starting, and verify the locale case in an isolated Windows process. The module has no public lifecycle owner. Its initialized and destroyed string-output cases exercise the wrapper's state checks. No code or tests were changed in this pass.
