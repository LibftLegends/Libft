# CLI validation and help output

The [validator](../../Modules/CLI/cli_validate.cpp) and [help formatter](../../Modules/CLI/cli.cpp) were matched to the [two dedicated validator bodies](../../Test/Test/test_cli_validate.cpp), [help metadata fixture](../../Test/Test/test_cli_help.cpp) and [base CLI tests](../../Test/Test/test_cli.cpp). The original [ledger](cli.md) covers the planned null-array, name and formatter capacity cases. Existing tests prove normal indexed child checks, invalid selected pointers, option lookup allocation fallback, and source error precedence. The cases below cover distinct outcomes.

| ID | Independent case | Exact expected outcome |
|---|---|---|
| CLI-VH01 | Reject absent root positional storage | Set positive positional capacity but a null array on a real root command. Require FT_ERR_INVALID_POINTER. The prior body triggers this check on a child. |
| CLI-VH02 | Validate heap-indexed subcommands | Use 40 real distinctly named children and a valid selected pointer. Require success and observe that the heap-backed name table was actually allocated. |
| CLI-VH03 | Validate with heap-index allocation failure | Use the 40-child fixture and deny only the actual heap index allocation. Observe the denial and require the direct comparison fallback succeeds. |
| CLI-VH04 | Reject duplicate child through heap index | Use 40 real children, with duplicate names at distinct indices. Require FT_ERR_ALREADY_EXISTS after observing index allocation. |
| CLI-VH05 | Reject duplicate child through direct fallback after allocation fails | Use the duplicate heap-sized fixture and deny the exact index allocation. Require the same FT_ERR_ALREADY_EXISTS through the fallback. |
| CLI-VH06 | Validate at the stack-index threshold | Use exactly 32 real distinct names and observe no heap-index allocation. Require success. |
| CLI-VH07 | Validate just above the stack-index threshold | Use exactly 33 real distinct names. Require success and verify heap-index allocation site independently of caller setup. |
| CLI-VH08 | Nested help indentation | Use a root, child and grandchild. Verify exact indentation of the child and grandchild usage lines. |
| CLI-VH09 | Skip empty optional option metadata | Give a bool option no help, environment, default or short name. Check its exact option line without empty metadata labels. |
| CLI-VH10 | Validation error preserves help output | Use an ordinary invalid command such as duplicate child names. Require the validation status and byte-for-byte unchanged seeded formatter buffer. |
| CLI-VH11 | Help usage has distinct command and program names | Supply different simple program and root names. Check their expected order, spacing and exact usage prefix. |
| CLI-VH12 | Help rejects null command | Use valid program and output storage. Require FT_ERR_INVALID_POINTER before any output write. |
| CLI-VH13 | Help rejects null output | Use a normal valid command and positive size with a null buffer. Require FT_ERR_INVALID_POINTER. |
| CLI-VH14 | Help with null program name | Use a valid root and null program name. Require exact usage with only the root name and conventional single separators. |
| CLI-VH15 | Help with an empty program name | Use a distinct valid root and the empty program string. Require exact usage with only the root name and conventional single separators. |
| CLI-VH16 | Full help output known fixture | Verify every byte of deterministic help output, including last newline, for one command with a simple flag and one child. CLI-N03 remains the separate exact-fit capacity call. |
| CLI-VH17 | Help one byte below exact fit | Compute required length from the independently specified fixture. Require FT_ERR_OUT_OF_RANGE, a terminated prefix, and the sentinel outside the advertised capacity untouched. |
| CLI-VH18 | Commit no state from structural validation | Pass a normal used tree with ordinary live positional slots and valid selected path. Revalidate it and check all published fields remain unchanged. |

Use real correctly bounded command arrays. Attribute allocation failure to the precise name index rather than assuming a global allocation limit proves which call failed. The checker recursively validates an input documented as a tree. The implementation needs an explicit definition of finite traversal for structurally invalid input, which remains a source review item. No malformed traversal fixture is counted.

**Count.** 18 ordinary cases. Native Windows execution is pending.
