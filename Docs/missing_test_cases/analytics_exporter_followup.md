# Analytics in-memory exporter follow-up

[All 173 cases implemented and verified on Windows](analytics_implementation_batch.md). The original review below records the planning baseline.

Evidence comes from the three [Analytics exporter implementations](../../Modules/Analytics/analytics.cpp) and existing [registered test bodies](../../Test/Test/test_analytics.cpp). The current bodies establish normal frame/trace/CSV success, full-width counters, and early unregistered-region errors in JSON. The cases below exercise valid lifecycle-class arguments. Inactive session and output argument expectations remain in the separate lifecycle inventory.

Use small initialized sessions and ordinary named regions. Track the temporary `ft_string` growth with the existing CMA failure controller. Select one reallocation by its observed stage and size. Record object ownership and compare the caller's seeded output before controller cleanup. A handled failure must preserve previous output and a clean retry must succeed.

| ID | Independent case | Exact outcome |
|---|---|---|
| AN-EX-01 | Frame JSON null output | Use a valid initialized session and empty ordinary frame. Require FT_ERR_INVALID_ARGUMENT before serialization. |
| AN-EX-02 | Frame CSV null output | Use a valid initialized session and empty ordinary frame. Require FT_ERR_INVALID_ARGUMENT before serialization. |
| AN-EX-03 | Trace JSON null output | Use a valid initialized session and one valid trace event. Require FT_ERR_INVALID_ARGUMENT before serialization. |
| AN-EX-04 | Frame JSON breakdown count over maximum | Supply a valid initialized session and a frame count one above its fixed array size. Require invalid argument before examining entries and unchanged seeded output. |
| AN-EX-05 | Frame CSV breakdown count over maximum | Use the same bounded input structure through the independent CSV entry point. Require invalid argument and unchanged output. |
| AN-EX-06 | Trace JSON null event array with positive count | Pass a valid initialized session, null event array and count one. Require invalid argument and unchanged seeded output. |
| AN-EX-07 | Trace JSON null event array with zero count | Pass a valid initialized session, null event array and zero count. Require exact replacement text [] in the initialized output. |
| AN-EX-08 | Empty frame JSON | Pass a valid session and a frame with no breakdown. Assert all expected summary fields and an empty breakdown array. |
| AN-EX-09 | Empty frame CSV | Pass a valid session and a frame with no breakdown. Assert the exact default header and no fabricated detail rows. |
| AN-EX-10 | CSV unknown region after valid breakdown entry | Use one valid entry followed by an unregistered region ID. Require FT_ERR_INVALID_ARGUMENT, seeded output retained and temporary storage released. |
| AN-EX-11 | Frame JSON unknown region after valid breakdown entry | Use the same valid-first, invalid-second arrangement through frame JSON. Require unchanged output after the later error, independent of the existing first-entry failure. |
| AN-EX-12 | Trace JSON unknown region after valid event | Use one registered trace event and then one unregistered region ID. Require invalid argument, unchanged output and no residual temporary allocation. |
| AN-EX-13 | Frame JSON initial buffer growth failure | With a valid frame and initialized output, deny the first actual temporary string growth. Verify FT_ERR_NO_MEMORY and exact failure request before checking the saved output. |
| AN-EX-14 | Frame JSON later buffer growth failure | Use several valid registered entries. Allow the initial buffer and one or more appends, then deny a later reallocation. Require no publication, continued validity of the session and immediate temporary storage release. |
| AN-EX-15 | Frame CSV initial buffer growth failure | Deny the first temporary buffer request on the header append. Verify exact error and unchanged caller text. |
| AN-EX-16 | Frame CSV later buffer growth failure | Use several valid bounded entries and deny growth after the header succeeds. Verify exact request and rollback. |
| AN-EX-17 | Trace JSON initial buffer growth failure | Deny the first growth on the opening bracket. Require no output replacement. |
| AN-EX-18 | Trace JSON later buffer growth failure | Let the opening bracket be staged, then deny later growth during a valid multi-event array. Require the exact status, unchanged output and cleanup. |

**Count.** 18 ordinary exporter cases. Native execution is pending.
