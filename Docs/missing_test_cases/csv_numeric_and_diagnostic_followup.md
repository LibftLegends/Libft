# CSV numeric boundaries and diagnostics

The [CSV getters](../../Modules/CSV/csv.cpp) parse fields and return status. The signed parser currently wraps `ft_strtol`, which consumes all digits and saturates on overflow, so CSV reports success even when the value cannot fit. The Basic module has a [status-returning fixed-width parser](../../Modules/Basic/basic_parse_fixed.cpp). The double parser currently writes to the caller's output before checking complete consumption. CSVA-17/25 in the [accessor ledger](csv_accessor_followup.md) cover that separate partial-publication defect.

| ID | Independent test |
|---|---|
| CSVD-01 | Indexed signed getter rejects decimal `9223372036854775808` and preserves the output sentinel. |
| CSVD-02 | Indexed signed getter rejects decimal `-9223372036854775809` and preserves the output sentinel. |
| CSVD-03 | Named signed getter rejects the positive overflow field and preserves the sentinel. |
| CSVD-04 | Named signed getter rejects the negative overflow field and preserves the sentinel. |
| CSVD-05 | Indexed signed getter accepts exactly `9223372036854775807`. |
| CSVD-06 | Indexed signed getter accepts exactly `-9223372036854775808`. |
| CSVD-07 | Named signed getter accepts exactly `9223372036854775807`. |
| CSVD-08 | Named signed getter accepts exactly `-9223372036854775808`. |
| CSVD-09 | Indexed double getter rejects a decimal overflow such as `1e999` without publishing an infinity or altering the output sentinel. |
| CSVD-10 | Named double getter rejects the same decimal overflow and preserves the sentinel. |
| CSVD-11 | Seed a diagnostic, then call `row_count()` on an initialized document. Require the exact row count and a successful diagnostic after the query. |
| CSVD-12 | Seed a diagnostic, then call `has_header()` on an initialized document with a header. Require true and a successful diagnostic. |
| CSVD-13 | Seed a diagnostic, then call `delimiter()` on an initialized document with a non-default delimiter. Require that delimiter and a successful diagnostic. |
| CSVD-14 | Call `write_to_file(nullptr)` on an initialized document. Assert the exact returned invalid-pointer status and the same class diagnostic immediately afterward. CSVIO-05 retains the argument case, so add the diagnostic assertion there. |
| CSVD-15 | In a synchronized worker, induce a distinct diagnostic in a separate initialized CSV document. The calling thread's original document retains the diagnostic it held before the worker call. Use a synchronization boundary and check both thread-local results without subsequent successful CSV calls overwriting either. |

Use the existing unsigned rejection convention for the signed rejection status and assert the stored diagnostic as well. Decide how the double API handles decimal underflow and explicitly spelled non-finite values before claiming a contract for those inputs. The [Libft diagnostic contract](../../AGENTS.md#_last_error-contract) requires publishing the status on each public operation. Successful query coverage currently checks values, leaving the diagnostic side effect unverified. Writer failure cases should assert both the return code and CSV diagnostic before any later query resets it.

**Count.** 14 new ordinary cases. CSVD-14 is an additional assertion in planned CSVIO-05.
