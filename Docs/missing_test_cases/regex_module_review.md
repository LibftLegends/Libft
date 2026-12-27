# Regex broader review

[Verified cases and current lifecycle contract](regex_implementation_batch.md) supersede the original coverage estimates below.

The broader source and registered-test review is complete for all seven public functions in the [Regex manifest](../../mk/modules/Regex.mk). The [public API baseline](regex.md) and [ownership follow-up](regex_owner_broader_followup.md) account for 30 cases (26 API cases and four ownership cases).

| Follow-up | Accepted additions |
|---|---:|
| [Matching, captures, replacement, and cache behavior](regex_behavior_broader_followup.md) | 26 |
| [Compile, cache, and runtime failure boundaries](regex_fault_boundary_followup.md) | 16 |

This pass adds **42 ordinary cases** and one existing-body correction. The two grouped parents, PAR-98 and PAR-100, are replaced by individual cases. The plan has **72 independent cases**, a net increase of **70** from its historical representation.

The registered tests select specific failure stages. The isolated Windows checks verify native allocator denial and custom locale behavior. The caller initializes the replacement output and the string assignment enforces its lifecycle. The cache stages the compiled value before publishing a replacement.
