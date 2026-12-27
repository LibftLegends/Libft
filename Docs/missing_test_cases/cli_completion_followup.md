# CLI completion generation follow-up

[CLI completion draft registrations](cli_completion_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: `cli_generate_completion_script` only, with registration and actual FT_TEST body reconciliation. The test target's global source discovery includes `Test/Test/*.cpp`; `Libft/mk/test/test_groups.mk` also explicitly lists `Test/test_cli_completion.cpp`. The existing completion file contains two bodies, both registered: nested path/output fragment assertions and nested-path internal-bound behavior. Neither body asserts complete output or caller-buffer boundary/invalid-argument cases. No source, tests, builds, or rollups were changed or run.

## Cases

| ID | Status | One future test body / exact assertion | Existing body evidence |
|---|---|---|---|
| CLC-01 | COVERED | Nested command completion entries and option candidates appear in generated script. | `test_cli_generate_completion_script_includes_nested_paths` checks root, `serve`, `serve.status`, and `--no-verbose` fragments. This establishes fragments only, not the complete output bytes. |
| CLC-02 | COVERED | Internal nested command path bound rejects overlong path and accepts reduced path. | `test_cli_generate_completion_script_bounds_nested_paths` checks `FT_ERR_OUT_OF_RANGE` then success after shortening the name. This is the fixed internal path limit, not caller output size. |
| CLC-03 | MISSING | Exact full output comparison for one deterministic command fixture. | Add one fixture with stable root name, one bool option with short and long names, and one child. Assert success and byte-for-byte equality with a literal expected Bash script including final newline. This covers complete formatting and ordering beyond current substring checks. |
| CLC-04 | MISSING | Null command argument returns `FT_ERR_INVALID_POINTER`. | Call with valid program name and output buffer, null command; assert the return code. Implementation checks command before buffer initialization, so do not assert buffer contents. |
| CLC-05 | MISSING | Null output buffer returns `FT_ERR_INVALID_POINTER`. | Call with a valid command and program name, null buffer, positive size; assert the return code. |
| CLC-06 | RECONCILED | Non-null output buffer with size zero returns FT_ERR_INVALID_POINTER. | Already in CLI-N04. |
| CLC-07 | RECONCILED | One-byte output is insufficient and stays NUL terminated. | Already in CLI-N05. |
| CLC-08 | RECONCILED | Exact-fit output capacity succeeds and matches expected bytes. | Already in CLI-N06. |
| CLC-09a | MISSING | Null program name uses the fallback. | Generate a deterministic basic fixture and verify exact fallback function and registration names. |
| CLC-09b | MISSING | An empty program name uses the fallback. | Use the empty string and assert the exact fallback function and registration names. |
| CLC-10 | MISSING | Use a conventional hyphenated program name. | Verify the generated function identifier normalizes the hyphen and the registration still targets the original program name. |
| CLC-11 | MISSING | Use an ordinary program path containing a space. | Inspect generated output and require the complete path encoded as one literal registration operand. Compare text bytes in the fixture. |
| CLC-12 | MISSING | Propagate validation errors before writing output. | With an ordinary duplicate child name and seeded destination, require FT_ERR_ALREADY_EXISTS and unchanged output bytes. |
| CLC-13 | MISSING | Completion one byte below the exact required capacity. | Use the independent expected script, require FT_ERR_OUT_OF_RANGE and NUL termination, and verify a guard beyond the advertised length. |
| CLC-14 | MISSING | Choose the current child after a parent long option with a separate value. | Use ordinary local arguments including a plain value followed by a valid child. Verify its candidates are selected. Current generation treats ordinary values as command-path segments. |
| CLC-15 | MISSING | Choose the current child after a parent short option with a separate value. | Verify short-option value consumption with an ordinary local argv fixture. |
| CLC-16 | MISSING | Choose the current child after a parent inline long value. | Verify that a self-contained option and value do not consume the next child token. |

**Count.** 12 new ordinary cases. Two existing bodies remain evidence and three buffer-size cases already belong to the baseline. Verify ordinary local completion behavior without relying on fixed system shell paths. Native Windows execution is pending.
