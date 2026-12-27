# Logger formatting and dispatch lifecycle-class arguments

[Logger arguments draft registrations](logger_argument_drafts.md) are awaiting compilation and execution. The original audit follows.

These call paths take typed `ft_string` or `ft_vector` arguments even though the public variadic and structured logging entry points take C strings and field records. Review the [internal declaration surface](../../Modules/Logger/logger_internal.hpp) against the shared [lifecycle contract](lifecycle_contract_cross_reference.md). A helper that explicitly initializes its output or scratch storage keeps that factory behavior.

Use a native [lifecycle child fixture](errno_diagnostic_cases.md) with one real invalid argument, either default U or explicitly destroyed D. Prepare all companion objects and neutral fixtures before the call. A delegated method can enforce the guard if it always reaches it before side effects. Keep logging to isolated sinks or test-owned output. For async submission cases record worker/callback entry separately so termination in a worker cannot satisfy a before-submission expectation.

| ID | Entry point | Invalid argument | Independent assertion |
|---|---|---|---|
| LOG-ARG-01U | `logger_append_quoted_value` | `buffer` in U | Pass a normal non-null value. The delegated append already checks this output argument. |
| LOG-ARG-01D | `logger_append_quoted_value` | `buffer` in D | Pass a normal non-null value. The delegated append already checks this output argument. |
| LOG-ARG-02U | `logger_build_standard_message` | `message_text` in U | Use valid context and output strings. Require abort before building a prefix in the caller's output. |
| LOG-ARG-02D | `logger_build_standard_message` | `message_text` in D | Use valid context and output strings. Require abort before building a prefix in the caller's output. |
| LOG-ARG-03U | `logger_build_standard_message` | `context_fragment` in U | Use a valid message and output string. Require abort before appending any formatted bytes. |
| LOG-ARG-03D | `logger_build_standard_message` | `context_fragment` in D | Use a valid message and output string. Require abort before appending any formatted bytes. |
| LOG-ARG-04U | `logger_build_standard_message` | `formatted_message` in U | Use valid input strings. The delegated append must reject an inactive output. |
| LOG-ARG-04D | `logger_build_standard_message` | `formatted_message` in D | Use valid input strings. The delegated append must reject an inactive output. |
| LOG-ARG-05U | `logger_append_json_field` | `output` in U | Use a valid key and value and initialize the first-field flag. Require the guard before changing the flag or output. |
| LOG-ARG-05D | `logger_append_json_field` | `output` in D | Use a valid key and value and initialize the first-field flag. Require the guard before changing the flag or output. |
| LOG-ARG-06U | `logger_context_format_flat` | `output` in U | Use empty thread-local context. The delegated clear must reject an inactive output. |
| LOG-ARG-06D | `logger_context_format_flat` | `output` in D | Use empty thread-local context. The delegated clear must reject an inactive output. |
| LOG-ARG-07U | `logger_context_append_json` | `output` in U | Use empty thread-local context. Require abort even though there are no entries to append. |
| LOG-ARG-07D | `logger_context_append_json` | `output` in D | Use empty thread-local context. Require abort even though there are no entries to append. |
| LOG-ARG-08U | `logger_prepare_redacted_context` | `text` in U | Use an output intended for initialization by this helper. The current text check returns FT_ERR_NOT_INITIALISED where the contract requires abort. |
| LOG-ARG-08D | `logger_prepare_redacted_context` | `text` in D | Use an output intended for initialization by this helper. The current text check returns FT_ERR_NOT_INITIALISED where the contract requires abort. |
| LOG-ARG-09U | `logger_apply_redactions` | `text` in U | Use initialized empty rules. Require abort even if the rules loop has no iterations. |
| LOG-ARG-09D | `logger_apply_redactions` | `text` in D | Use initialized empty rules. Require abort even if the rules loop has no iterations. |
| LOG-ARG-10U | `logger_apply_redactions` | `rules` in U | Use an initialized short text. The current rules check returns FT_ERR_NOT_INITIALISED and must be reconciled with lifecycle enforcement. |
| LOG-ARG-10D | `logger_apply_redactions` | `rules` in D | Use an initialized short text. The current rules check returns FT_ERR_NOT_INITIALISED and must be reconciled with lifecycle enforcement. |
| LOG-ARG-11U | `logger_prepare_message` | `text` in U | Use an output intended for initialization by this helper. Require the source guard before it initializes that output. |
| LOG-ARG-11D | `logger_prepare_message` | `text` in D | Use an output intended for initialization by this helper. Require the source guard before it initializes that output. |
| LOG-ARG-12U | `logger_write_text` | `text` in U | Use the synchronous ordinary logging entry point. Require abort before redaction, record creation, or sink callbacks. |
| LOG-ARG-12D | `logger_write_text` | `text` in D | Use the synchronous ordinary logging entry point. Require abort before redaction, record creation, or sink callbacks. |
| LOG-ARG-13U | `logger_write_prepared` | `final_message` in U | Use a non-structured prepared message call with known sink registry contents. Require abort before creating a Sink record. |
| LOG-ARG-13D | `logger_write_prepared` | `final_message` in D | Use a non-structured prepared message call with known sink registry contents. Require abort before creating a Sink record. |
| LOG-ARG-14U | `logger_deliver_sync` | `final_message` in U | Use no configured sinks. Require abort before fallback output or delivery setup. |
| LOG-ARG-14D | `logger_deliver_sync` | `final_message` in D | Use no configured sinks. Require abort before fallback output or delivery setup. |
| LOG-ARG-15U | `logger_deliver_to_sinks` | `message` in U | Use a valid initialized registry and ordinary counting callbacks. Require abort before retaining/calling any sink. |
| LOG-ARG-15D | `logger_deliver_to_sinks` | `message` in D | Use a valid initialized registry and ordinary counting callbacks. Require abort before retaining/calling any sink. |
| LOG-ARG-16U | `ft_log_process_message` | `message` in U | Use the direct processed-message entry point with no sinks. Require the guard before any fallback write. |
| LOG-ARG-16D | `ft_log_process_message` | `message` in D | Use the direct processed-message entry point with no sinks. Require the guard before any fallback write. |
| LOG-ARG-17U | `logger_enqueue_text` | `text` in U | Use the initialized async runtime or its synchronous fallback through this entry point. Require abort before preparation or any worker submission. |
| LOG-ARG-17D | `logger_enqueue_text` | `text` in D | Use the initialized async runtime or its synchronous fallback through this entry point. Require abort before preparation or any worker submission. |
| LOG-ARG-18U | `logger_enqueue_prepared` | `final_message` in U | Use a permitted runtime state and a no-op test callback. Require abort before the session captures or publishes the message. |
| LOG-ARG-18D | `logger_enqueue_prepared` | `final_message` in D | Use a permitted runtime state and a no-op test callback. Require abort before the session captures or publishes the message. |

**Count.** 36 lifecycle cases for formatting, context, redaction and dispatch helper arguments. Public object ownership and receiver methods are tracked separately.
