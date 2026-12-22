# CLI parsing, defaults and published state

The [parser implementation](../../Modules/CLI/cli.cpp) was compared with the registered [base parser bodies](../../Test/Test/test_cli.cpp), [tree bodies](../../Test/Test/test_cli_tree.cpp) and [typed accessors](../../Modules/CLI/cli.hpp). Existing exact long-option length, attached equals, typed integer boundaries, basic help and option absence tests remain covered. Use ordinary argv entries and a zero-initialized public command and option tree prepared with the intended schema.

For the rollback cases, require failures to preserve the last successful parse. Currently the parser clears the live tree before verifying the new argument sequence. Stage the operation so no caller-visible option, pointer, count, or owned config string is retired on failure. In CLI-N08, seed a previously valid positional result before the overflow call and verify the prior count and entries remain intact.

| ID | Independent case | Exact expected outcome |
|---|---|---|
| CLI-PA-01 | Null command | Pass a normal argv array and null command and require FT_ERR_INVALID_POINTER. |
| CLI-PA-02 | Null argv with positive count | Pass a valid previously used command. Require FT_ERR_INVALID_POINTER and previously committed state unchanged. |
| CLI-PA-03 | Empty argv | Use count zero and null argv with a valid command and one ordinary declared default. Require successful default application. |
| CLI-PA-04 | Null token inside argv | Use a normal command with writable positional storage and place a null token after argv[0]. Require a pointer error before publishing any results. |
| CLI-PA-05 | Null token as long-option value | Declare a string option and pass its separated value as null inside the counted array. Require invalid argument and unchanged result. |
| CLI-PA-06 | Null token as short-option value | Use the separate short-option entry and otherwise valid arguments. Require invalid argument and unchanged result. |
| CLI-PA-07 | Short-option missing value at end | Pass a valid non-boolean short option as the last token. Require FT_ERR_INVALID_ARGUMENT and no fitted value. |
| CLI-PA-08 | Unknown single short option | Pass an unused one-character short option. Require FT_ERR_NOT_FOUND and no positional capture. |
| CLI-PA-09 | Bare single dash | Require FT_ERR_INVALID_ARGUMENT for this otherwise unsupported short-option spelling. Current grammar has no documented single-dash sentinel. |
| CLI-PA-11 | Boolean explicit inline false | Pass a valid boolean option with explicit false text and require a present false result. |
| CLI-PA-12 | Explicit invalid boolean | Pass a declared boolean with ordinary unsupported text. Require FT_ERR_INVALID_ARGUMENT and no change to the prior parsed value. |
| CLI-PA-13 | Negation of an unknown option | Pass a negated name with no matching base option. Require FT_ERR_NOT_FOUND. |
| CLI-PA-14 | Negation of a non-boolean option | Pass negation for a valid numeric option. Require FT_ERR_NOT_FOUND and unchanged value. |
| CLI-PA-15 | Explicit empty inline string | Pass a declared string option with an equals sign and empty value. Require success with a present empty string. |
| CLI-PA-16 | Repeated long option | Use two valid occurrences of one string option with distinct inputs. Require the second value and presence after successful parsing. |
| CLI-P12 | Repeated short option with separate value | Use two valid separated values for the same non-boolean short option. Require the final value, mirroring the existing first-to-last application order. |
| CLI-P11 | Unsupported short option cluster | Use a normal multi-letter short spelling when the individual letters are declared. Require FT_ERR_INVALID_ARGUMENT; cluster support is not part of the current single-letter grammar. |
| CLI-PA-17 | Short help spelling | Use -h with a valid command and no required options. Require the help flag set and no other results published. |
| CLI-PA-18 | Help on a selected child | Select a child and request help. Require the selected child flagged, with the parent flag unchanged. |
| CLI-PA-19 | Missing required option on selected child | Select a child with the missing required option and leave a sibling valid. Require FT_ERR_INVALID_ARGUMENT from selected-child default validation. |
| CLI-PA-20 | Unselected sibling required options | Select a valid child beside a sibling with a missing required option. Require success and no default or required check applied to the unselected sibling. |
| CLI-PA-21 | Selected grandchild default | Select a child and then grandchild. Verify the selected grandchild default is present and correct with no explicit option. |
| CLI-PA-22 | Invalid selected-child default | Select a child whose otherwise unprovided typed default is invalid. Require exact FT_ERR_INVALID_ARGUMENT and unchanged previously committed tree state. |
| CLI-P13 | Environment takes precedence over default | In a scoped fixture set a unique environment variable to a distinct valid value and provide an explicit default on the same option. Verify the parsed value is the environment value, then restore the environment. |
| CLI-PA-23 | Explicit input takes precedence over environment | Give the same option a scoped environment value and another explicit value. Require the explicit value and restore the environment. |
| CLI-PA-24 | Missing environment falls back to default | Clear a unique fixture environment variable for the call. Verify the specified default and restore the original process state. |
| CLI-PA-25 | Repeated successful parse clears old selection | Parse one child with a help flag and positional result. Then select a distinct sibling successfully. Verify the former selection, counts and option presence are cleared without releasing caller-owned arrays. |
| CLI-P01 | Late invalid option leaves previous parse intact | Seed the command through a valid first parse. In a separate parse recognize one different option, then reject an unknown option. Require the old successful options, selection, flags and positions retained. |
| CLI-P02 | Late missing value leaves previous parse intact | Start with an earlier valid result, then supply one valid new option followed by a recognized option that lacks its value. Require FT_ERR_INVALID_ARGUMENT and preservation of the old published parse. |
| CLI-PA-27 | Failed selected-child parse keeps caller result intact | Start with a successfully selected child, then select another child and give it an invalid typed argument. Require previous selected path and all public outputs preserved. |
| CLI-PA-28 | Successful parse releases overwritten config storage | Create a module-owned config string, then successfully parse an explicit argv replacement. Verify the old allocation is released exactly once and the new string is borrowed from the caller. |
| CLI-PA-29 | Failed parse retains existing config storage | Create a module-owned config string and trigger ordinary late rejection in a separate parse. Verify existing string contents, ownership identity and usable public retrieval are unchanged. |

Use scoped environment restoration and distinct fixed values to establish precedence. Keep ordinary borrowed argv strings alive for the lifetime of the successful result. CLI-P09 (bare double-dash termination) remains a grammar decision. The tested rejection of a multi-letter short spelling preserves the currently supported single-letter form.

The existing typed parse and boolean getter bodies already exercise the successful long boolean form without a value.

**Count.** 32 added cases (two ownership cases, CLI-PA-28/29, and 30 ordinary cases). Five rows promote earlier provisional IDs. Native Windows execution is pending.
