# CLI regression implementation

[CLI completion draft registrations](cli_completion_drafts.md) are awaiting compilation and execution. The original audit follows.

The Windows MinGW build ran 202 CLI cases and four existing file-read cases together. All 206 passed. The original inventory is retained for comparison. The following 170 new FT_TEST bodies overlap some inventory items, so their count is not a reduction to subtract directly from the ledger.

| New file in Test/Test | Cases | Scope |
|---|---:|---|
| test_cli_getter_boundaries.cpp | 37 | CLI-N16 through N52 |
| test_cli_numeric_boundaries.cpp | 13 | Lookup and numeric conversion |
| test_cli_parse_transitions.cpp | 32 | CLI-N07, N08 and parse/default transitions |
| test_cli_config_boundaries.cpp | 26 | Config lines, nested paths and file errors |
| test_cli_result_ownership.cpp | 16 | Owned and borrowed strings, allocation failures, tree reset, larger arrays |
| test_cli_file_failures.cpp | 4 | CLI-P10, CF-24, CF-25 and error priority |
| test_cli_validation_boundaries.cpp | 14 | CLI-N09 through N11, N13 through N15 and validation follow-up |
| test_cli_help_boundaries.cpp | 13 | CLI-N01 through N03 and help follow-up |
| test_cli_completion_boundaries.cpp | 15 | CLI-N04 through N06, exact script, registration and value rules |

The parser and config merger stage changes until success. A public reset releases owned config strings across all children. File tests install thread-local callbacks during the call, restore both before assertions and verify the actual close result. No test hooks are active in release builds.

The completion tests compare the Bash script and its option rules. A separate local Git Bash check exercised CLC-14 through CLC-16 with long and short separate values, inline values, a value containing a space, a value matching the child name and a nested numeric option. All six returned the expected candidates after the fix. These shell checks are not part of the portable FT_TEST count. Only the Windows toolchain was exercised.
