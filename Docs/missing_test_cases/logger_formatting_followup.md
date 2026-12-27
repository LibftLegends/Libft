# Logger formatting, structured fields and redaction cases

[Logger formatting draft registrations](logger_format_drafts.md) are awaiting compilation and execution. The original audit follows.

These independently specified cases come from [variadic and standard formatting](../../Modules/Logger/logger_log_vwrite.cpp), [structured emission](../../Modules/Logger/logger_log_structured.cpp), [context capture](../../Modules/Logger/logger_log_context.cpp), and [redaction update](../../Modules/Logger/logger_log_redaction.cpp). The [existing formatting tests](../../Test/Test/test_logger.cpp) cover common escaping, structured filtering, long structured payloads, and one later redaction snapshot rollback. The [context tests](../../Test/Test/test_logger_context_push_field.cpp) already check array growth and rollback after an invalid field.

Use ordinary synthetic strings and isolated local sinks. Reset the Logger globals and thread-local context around each case. For file-descriptor writes use the existing System_utils test hook and match only the fixture descriptor. Use the CMA test controller to select a request and verify its origin and immediate cleanup. Seed an earlier error where asserting a reset to success. The error status is read from the initialized `ft_logger` instance for its void logging methods.

| ID | Independent case | Exact outcome |
|---|---|---|
| LOG-FMT-01 | Null format in initialized instance | Call the ordinary instance emission entry point with null format. Require FT_ERR_INVALID_ARGUMENT and no output. |
| LOG-FMT-02 | Filtered variadic message | Set the threshold above the message's valid level. Confirm success, unchanged Sink count, no callbacks and no formatting allocation. |
| LOG-FMT-03 | Variadic formatting limit exact fit | Log through a literal %s using 1023 ordinary bytes. Assert exact message bytes once, plus expected framing. |
| LOG-FMT-04 | Variadic formatting over fixed limit | Log through a literal %s using 1024 ordinary bytes. Verify the current 1023-byte bounded payload and one complete framed line. |
| LOG-FMT-05 | Denied first variadic text allocation | Prepare the instance and sinks before the fault. Deny only the first nonempty text string's backing request, prove the exact size and require FT_ERR_NO_MEMORY with no record or callback. |
| LOG-FMT-06 | Synchronous stdout fallback | Remove registered sinks, disable color and capture only descriptor 1 through the write hook. Require one ordinary framed line, the expected message value and FT_ERR_SUCCESS. |
| LOG-FMT-07 | Failed stdout fallback | Configure no sinks, disable color and inject a hard write error for descriptor 1. Require FT_ERR_IO in the instance and the already recorded Sink entry. |
| LOG-FMT-08 | Structured null message | Use an enabled level and valid fields. Require FT_ERR_INVALID_ARGUMENT before serialization and no emission. |
| LOG-FMT-09 | Structured missing fields array | Use a normal message, positive field count and a null array. Require FT_ERR_INVALID_ARGUMENT and no emission. |
| LOG-FMT-10 | Structured null key | Supply one field with a null key and valid value. Require FT_ERR_INVALID_ARGUMENT without dispatching a partial payload. |
| LOG-FMT-11 | Structured null value | Use one valid explicit key with a null value and a registered JSON writer. Require a JSON null field value. |
| LOG-FMT-12 | Structured field lock failure | Enable only the supplied field's mutex, inject the exact plain mutex error and require no record or callback. Reset before cleanup and retry with the same field. |
| LOG-FMT-13 | Structured formatting allocation failure | Deny the first payload-buffer request while logging a valid message with a live callback. Verify precise ordinal, error and zero records/callback invocations. |
| LOG-FMT-14 | Context zero-count input | Call the global context push with null fields and zero count. Require success and unchanged thread-local context. |
| LOG-FMT-15 | Context pop exceeds entries | Seed a one-entry thread-local context, pop two and require empty formatted context afterward. |
| LOG-FMT-16 | Context capture field mutex failure | Provide a two-entry batch with only the second field mutex enabled. Force that lock failure after the first capture; require rollback of the first batch entry and preservation of preexisting context. |
| LOG-FMT-17 | Context missing value serialization | Push a plain context field with a valid key and null value through the field-array API. Verify the key survives as an ordinary flag in plain output. |
| LOG-FMT-18 | Redaction null pattern | Call the redaction registration API with null pattern and an ordinary replacement. Require FT_ERR_INVALID_ARGUMENT and preservation of an earlier rule. |
| LOG-FMT-19 | Redaction empty pattern | Use an empty pattern and ordinary replacement. Require FT_ERR_INVALID_ARGUMENT and unchanged active rules. |
| LOG-FMT-20 | Default redaction replacement | Call the replacement-taking API with a valid synthetic token and null replacement. Require the documented default replacement. |
| LOG-FMT-21 | Redaction application order | Register two rules where the first rule's replacement is the second rule's input. Require the final replacement and assert each rule runs in registration order on a normal message. |
| LOG-FMT-22 | Redaction registration first pattern allocation fails | Deny the exact initial nonempty pattern-string request after preparing a prior active snapshot. Require FT_ERR_NO_MEMORY and the existing rules unchanged. |
| LOG-FMT-23 | Redaction registration replacement allocation fails | Allow the pattern buffer and deny the following replacement buffer. Require FT_ERR_NO_MEMORY, release of the temporary pattern and previous rule preservation. |
| LOG-FMT-24 | Redaction snapshot object allocation fails | Allow both staged strings, then deny only the new snapshot object request. Require FT_ERR_NO_MEMORY and release of temporary storage while the old snapshot remains usable. |

**LOG-FMT-S01.** Strengthen `test_logger_preserves_redactions_when_updating_the_snapshot_fails` with the exact allocator request identifying the previous rule's pattern copy after the replacement snapshot is created. Keep the existing old-rule-preservation assertion. The cap must allow setup and reject only the targeted earlier rule copy.

**Count.** 24 ordinary cases and one existing-body correction. Native execution is pending.
