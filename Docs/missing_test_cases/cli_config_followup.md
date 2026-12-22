# CLI config file, text and string ownership

The [configuration parser](../../Modules/CLI/cli_config.cpp) accepts caller-owned trees and owns config-derived strings. The [README](../../Modules/CLI/README.md) documents owned storage and nested paths. The two [registered config bodies](../../Test/Test/test_cli_config.cpp) verify successful file loading, exact keys, CRLF and a stored child string. They manually free internal string pointers because the public API currently has no cleanup entry point. The ownership cases require a supported tree cleanup operation with caller-owned declarations intact.

Configuration merge should publish changes only after the full text or file has been accepted. Keep the prior option tree usable on failure. Use private real files, bounded ordinary values and the [File implementation](../../Modules/File/file_read_write.cpp) for the observation points. A missing path reaches file open, not the native read case. Select the fault after real setup and inspect actual cleanup and exact request before restoring the fixture.

| ID | Independent case | Exact expected outcome |
|---|---|---|
| CLI-CF-01 | Null config command | Pass ordinary valid config text and a null command. Require FT_ERR_INVALID_POINTER. |
| CLI-CF-02 | Null config text | Pass a valid previously populated command and null text. Require FT_ERR_INVALID_POINTER and preserved state. |
| CLI-CF-03 | Empty config text | Use the empty string against a valid populated command. Require success without replacing any option storage. |
| CLI-CF-04 | Whitespace-only lines | Use leading, middle and trailing whitespace-only lines with one valid setting. Require successful merge limited to that setting. Line scanning must not consume whitespace across records. |
| CLI-CF-05 | Hash comment | Use a comment line followed by one ordinary setting. Require no action from the comment and successful next line. |
| CLI-CF-06 | Semicolon comment | Use a separate valid setting following a semicolon comment. Require the comment to be ignored and next line applied. |
| CLI-CF-07 | Empty key | Pass a configuration line with an equals sign but no key. Require FT_ERR_INVALID_ARGUMENT and no value committed. |
| CLI-CF-08 | Unknown root option | Pass a valid nonempty key absent in the root. Require FT_ERR_NOT_FOUND. Existing exact-match tests use child options. |
| CLI-CF-09 | Empty path segment | Use ordinary declared child and grandchild names, with an empty segment between them. Require FT_ERR_NOT_FOUND and neither child nor grandchild results changed. |
| CLI-CF-10 | Empty final option name | Use a valid child path followed by its option delimiter with no final name. Require FT_ERR_INVALID_ARGUMENT and unchanged child data. |
| CLI-CF-11 | Deep config path | Apply a fixed numeric option to a grandchild through its complete dotted path. Require only that target's value committed. |
| CLI-CF-12 | String option without explicit value | Pass a known string option name with no equals sign. Require FT_ERR_INVALID_ARGUMENT and preserved owned result. |
| CLI-CF-13 | Integer option without explicit value | Pass a declared non-boolean number option without an equals sign. Require FT_ERR_INVALID_ARGUMENT. |
| CLI-CF-14 | Empty string at end of config | Set a known string with an explicit equals sign and no content. Require a present empty value with valid owned storage. |
| CLI-CF-15 | Whitespace-only value before next line | Give a known string an explicitly empty value followed by line whitespace, then one independent setting. Require success with the first empty and the second applied. Leading trimming currently advances beyond the first line. |
| CLI-CF-16 | Duplicate config string key | Use two valid lines for the same key. Require the second string and observe the first owned value freed exactly once, with no dangling public alias. |
| CLI-CF-17 | Failed config double keeps prior parsed value | Seed a valid typed double result, then merge invalid ordinary numeric text. Require FT_ERR_INVALID_ARGUMENT and every field of the original committed option unchanged. |
| CLI-P03 | Late malformed config line leaves old state intact | Seed a published config tree, then pass a valid new first setting and a malformed later record. Require no published changes and release of temporary config storage. |
| CLI-CF-18 | Fail config string wrapper allocation | Use a valid replacement string input. Force the exact new ft_string allocation and require FT_ERR_NO_MEMORY with the prior storage and value unchanged. |
| CLI-CF-19 | Fail owned replacement string byte allocation | Let its ft_string wrapper allocation succeed. Fail the subsequent assign buffer allocation for an ordinary bounded value. Require FT_ERR_NO_MEMORY, release of the temporary wrapper and preserved old value. |
| CLI-CF-20 | Fail non-string temporary text allocation | Use a normal typed setting with text long enough to attempt real storage. Fail the temporary ft_string assign used for conversion. Require FT_ERR_NO_MEMORY and unchanged typed result. |
| CLI-CF-21 | File merge null command | Use a valid ordinary path and null command. Require FT_ERR_INVALID_POINTER before any file open. |
| CLI-CF-22 | File merge null path | Pass a valid command and null path. Require FT_ERR_INVALID_POINTER and no published change. |
| CLI-CF-23 | File merge open failure | Use a fixed path inside a private nonexistent directory. Require FT_ERR_FILE_OPEN_FAILED and unchanged prior command state. |
| CLI-P10 | File merge native read failure | Open a real fixture successfully and fail its selected read call after any sizing operations succeed. Require mapped FT_ERR_IO, descriptor closed once and unchanged command state. |
| CLI-CF-24 | File merge read-buffer allocation failure | Keep all unrelated setup valid and observe the denied file contents allocation for a real bounded config file. Require FT_ERR_NO_MEMORY with real cleanup and unchanged state. |
| CLI-CF-25 | File merge close failure | Read a real file completely, then have the scoped file seam report a close error after real close. Require FT_ERR_IO and no merge of the file. |
| CLI-CF-26 | File merge embedded NUL in text | Use a small file containing a valid record, an interior NUL and additional ordinary text. Require rejection of the invalid text format before committing the prefix. |
| CLI-CF-27 | File merge parse error leaves state untouched | Read a real config file with a valid first setting followed by invalid text. Require parse error, previous values retained and temporary whole-file storage released. |
| CLI-CF-28 | Explicit cleanup of root owned strings | After successful config merge, use the public cleanup path for that tree. Verify released config string allocations, cleared published fields and retained caller-owned arrays. |
| CLI-CF-29 | Explicit cleanup of child owned strings | Merge a selected and an unselected child's temporary values using paths. Clean the root and verify both sets of owned storage are released exactly once. |
| CLI-CF-30 | Repeated cleanup of an already cleared tree | Require no repeated release and allow a new successful merge into the same declared tree. |
| CLI-CF-31 | Cleanup preserves borrowed input ownership | Parse a valid normal string borrowed from caller argv and clean the result tree. Verify no attempt to release the caller's string and its bytes are unchanged. |

Keep native selectors scoped to the local fixture. A global memory ceiling is insufficient to establish which allocation failed.

**Count.** 33 added cases, including eight ownership cases (CLI-CF-16/18/19/27–31) and 25 ordinary cases. CLI-P03 and CLI-P10 resolve the earlier held cases. Native Windows execution is pending.
