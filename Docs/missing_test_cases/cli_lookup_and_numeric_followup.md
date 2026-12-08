# CLI typed lookup and numeric cases

The [getter implementation](../../Modules/CLI/cli_get_option.cpp), [parser](../../Modules/CLI/cli.cpp) and [existing fixture bodies](../../Test/Test/test_cli.cpp) define the evidence. Keep the independent public guard tests already specified in [CLI-N16–N52](cli.md). Earlier grouped proposals for the five typed getters and direct const/mutable long-name lookup duplicate those rows and add no registrations.

Use a normal caller-defined tree and the actual parse/getter entry points. The existing parser body already tests integer endpoint conversion and overflow. The three endpoint cases here use the typed getter access path to verify the exact returned value. For floating-point range, require finite representable results and preserve prior values on conversion failure. An out-of-range nonzero decimal that rounds all the way to zero is a different case from exact zero or a representable nonzero subnormal.

| ID | Independent case | Exact expected outcome |
|---|---|---|
| CLI-NUM-F01 | Signed getter returns INT64_MIN | Parse the supported endpoint through the ordinary command, then read the exact result through cli_get_int64. |
| CLI-NUM-F02 | Signed getter returns INT64_MAX | Use an independent ordinary result fixture for the positive signed endpoint. |
| CLI-NUM-F03 | Unsigned getter returns UINT64_MAX | Use the public unsigned getter on the successfully parsed endpoint and verify exact value. |
| CLI-P04 | Reject nonfinite NaN as a double option | Pass the plain NaN spelling to a valid typed option and require FT_ERR_INVALID_ARGUMENT, with the old value unchanged. |
| CLI-P05 | Reject positive infinity as a double option | Pass the plain positive infinity spelling and require FT_ERR_INVALID_ARGUMENT without changing the prior result. |
| CLI-P06 | Reject negative infinity as a double option | Pass the plain negative infinity spelling and require FT_ERR_INVALID_ARGUMENT without changing prior state. |
| CLI-P07 | Reject a decimal that underflows to zero | Use a bounded ordinary decimal representation with an exponent below the native representable range. Require FT_ERR_INVALID_ARGUMENT, as the option requests a nonzero value. |
| CLI-P08 | Reject a decimal that overflows to infinity | Use a bounded ordinary decimal representation with an excessive exponent. Require FT_ERR_INVALID_ARGUMENT and no published value. |
| CLI-NUM-F04 | Accept a finite nonzero subnormal if available | Use an independently identified smallest positive representable subnormal in a native floating-point configuration supporting subnormals. Verify finite nonzero result and exact value. |
| CLI-NUM-F05 | Reject trailing characters in a double | Pass a normal decimal prefix followed by an invalid suffix and require FT_ERR_INVALID_ARGUMENT with prior option state preserved. |
| CLI-NUM-F06 | Reject empty double option value | Use the attached equals form with an empty value. Require FT_ERR_INVALID_ARGUMENT. |
| CLI-NUM-F07 | Reject an unsigned negative value | Use a plain negative decimal where the command declares an unsigned option. Require FT_ERR_INVALID_ARGUMENT and preservation of the prior value. |
| CLI-NUM-F08 | Accept ordinary negative finite double | Pass a fixed finite negative decimal token and verify exact retrieval through cli_get_double. |

There is no selected-child recursion promise in the [long-name declarations](../../Modules/CLI/cli.hpp), whereas the short-name declaration is documented to search the selected path. Keep future long-name recursion and additional unsigned sign spellings out of the accepted count pending a grammar decision. Five earlier double conversion proposals are resolved above. Existing unsigned overflow, signed bounds and short-name assertions remain evidence only.

**Count.** 13 ordinary cases. Native Windows execution is pending.
