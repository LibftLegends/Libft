# CLI missing-test ledger

The [broader CLI review](cli_module_review.md) gives the current module total and tracks the individually resolved parser, ownership, numeric and completion cases. The tables here preserve the first-intake IDs and decisions.

## Scope and counting rules

This ledger compares the public API in `Libft/Modules/CLI/cli.hpp`, the implementation under `Libft/Modules/CLI/`, and actual test assertions in `Libft/Test/Test`. The scan found 32 CLI-focused `FT_TEST` bodies across 12 files; searching all test sources for CLI API calls found no additional cross-prefix test file. Test names alone do not count as evidence.

One row is one independently assertable method/state/input/failure scenario. The stable first-intake set below counts only MISSING cases whose expected outcome is established by implementation/API behavior. PROVISIONAL rows are recorded separately and excluded from the stable MISSING subtotal. DRAFTED is zero: this audit did not add FT_TEST bodies. Historical grouped IDs are lineage only and are never added to atomic child-row counts.

`Libft/AGENTS.md` has no CLI-specific contract. Its lifecycle instructions address classes, while `cli_command` and `cli_option` are plain structs. `cli_option::value_string_storage` is created during config parsing and cleaned by parse reset; config tests manually destroy/free it. No public cleanup function exists. Treat ownership/lifetime expectations as unresolved API scope, not as confirmed missing lifecycle assertions.

## Stable first-intake totals

| Category | MISSING | PROVISIONAL | COVERED reference rows | DRAFTED | Counted rows |
|---|---:|---:|---:|---:|---:|
| Lifecycle | 0 | 0 | 0 | 0 | 0 |
| Other behavior | 51 | 13 | 6 | 0 | 70 |
| **Total** | **51** | **13** | **6** | **0** | **70** |

Covered reference rows are included to make the status ledger disjoint and auditable; they are not new gaps. The stable MISSING first-intake ID list is exactly:

`CLI-N01`–`CLI-N11`, `CLI-N13`–`CLI-N52`.

## MISSING: stable first-intake rows

| ID | Independent case and expected assertion | Existing body evidence | Implementation/API evidence |
|---|---|---|---|
| CLI-N01 | `cli_format_help` with non-null output and `buffer_size == 0` returns `FT_ERR_INVALID_POINTER`. | `test_cli.cpp:test_cli_format_help_reports_small_buffer` tests only a small nonzero size. | `cli.cpp:883` explicit zero-size guard. |
| CLI-N02 | `cli_format_help` with size 1 returns `FT_ERR_OUT_OF_RANGE` and leaves a terminated empty buffer. | Same body tests a larger insufficient buffer only. | Help appender reserves a NUL byte; no character fits at size 1. |
| CLI-N03 | `cli_format_help` with exact output capacity (`strlen(expected)+1`) succeeds and equals the expected complete output. | Help tests check content and a small-buffer failure, not exact-fit success. | `cli.cpp` help appender accepts each character only while preserving room for NUL. |
| CLI-N04 | `cli_generate_completion_script` with non-null output and size 0 returns `FT_ERR_INVALID_POINTER`. | Completion bodies use a large output buffer. | `cli_completion.cpp` explicit zero-size guard. |
| CLI-N05 | Completion generation with size 1 returns `FT_ERR_OUT_OF_RANGE` and leaves a terminated empty buffer. | No caller output-size-one assertion. The existing nested-path bounds body concerns internal path storage instead. | Completion appender reserves NUL space and returns out-of-range when full. |
| CLI-N06 | Completion generation with exact output capacity (`strlen(expected)+1`) succeeds and equals the expected complete script. | Nested output is checked with a large buffer; exact fit absent. | Same appender capacity rule. |
| CLI-N07 | A parse fixture with positional capacity `k` accepts exactly `k` positional tokens and reports count `k`. | `test_cli_parse_subcommand_and_positionals` stores one positional; no exact capacity fixture. | `cli.cpp:442` (`cli_store_positional`) stores while count is below capacity. |
| CLI-N08 | The same fixture with `k+1` positionals returns `FT_ERR_OUT_OF_RANGE`; count/storage remain bounded at `k`. | `test_cli_parse_rejects_positional_overflow` has no positional destination/capacity, so it does not prove exact-capacity success then one-over. | `cli.cpp:442` returns out-of-range once count reaches capacity. |
| CLI-N09 | `cli_validate(nullptr)` returns `FT_ERR_INVALID_POINTER`. | No reviewed body calls `cli_validate` with null. | Explicit null-root guard in `cli_validate.cpp`. |
| CLI-N10 | Nonzero `option_count` with `options == nullptr` returns `FT_ERR_INVALID_POINTER`. | No reviewed body covers malformed option-array pointer. | Explicit structural pointer guard in `cli_validate.cpp`. |
| CLI-N11 | Nonzero `subcommand_count` with `subcommands == nullptr` returns `FT_ERR_INVALID_POINTER`. | No reviewed body covers malformed child-array pointer. | Explicit structural pointer guard in `cli_validate.cpp`. |
| CLI-N13 | Empty root command name returns `FT_ERR_INVALID_ARGUMENT`. | No body tests empty root name. | `cli_is_empty_string` root-name guard. |
| CLI-N14 | Empty option long name returns `FT_ERR_INVALID_ARGUMENT`. | Large-list validation tests invalid type and duplicate ordering but not empty names. | Explicit option-list empty-name guard. |
| CLI-N15 | Empty subcommand name returns `FT_ERR_INVALID_ARGUMENT`. | Duplicate-subcommand test covers duplicates, not empty names. | Explicit child-name guard. |
| CLI-N16 | `cli_find_option_const` finds an exact declared option and returns its address. | No direct call/assertion found. Typed getters are not direct finder API assertions. | `cli.cpp:276`; direct options-only exact lookup. |
| CLI-N17 | `cli_find_option_const` returns null for an absent exact name. | No direct miss assertion found for the const finder. | `cli.cpp:276`; lookup returns null after scanning direct options. |
| CLI-N18 | `cli_get_bool` with null output pointer returns `FT_ERR_INVALID_POINTER` before lookup. | `test_cli_get_bool.cpp` covers successful parsed retrieval only. | Explicit wrapper null-output guard. |
| CLI-N19 | `cli_get_string` with null output pointer returns `FT_ERR_INVALID_POINTER` before lookup. | `test_cli_get_string.cpp` covers success only. | Explicit wrapper null-output guard. |
| CLI-N20 | `cli_get_int64` with null output pointer returns `FT_ERR_INVALID_POINTER` before lookup. | `test_cli_get_int64.cpp` covers success only. | Explicit wrapper null-output guard. |
| CLI-N21 | `cli_get_uint64` with null output pointer returns `FT_ERR_INVALID_POINTER` before lookup. | `test_cli_get_uint64.cpp` covers success only. | Explicit wrapper null-output guard. |
| CLI-N22 | `cli_get_double` with null output pointer returns `FT_ERR_INVALID_POINTER` before lookup. | `test_cli_get_double.cpp` covers success only. | Explicit wrapper null-output guard. |
| CLI-N23 | `cli_get_bool` with valid command/name but no matching option returns `FT_ERR_NOT_FOUND`; sentinel output remains unchanged. | No getter failure body found. | `cli_get_option.cpp:17`; `cli_find_option_const` returns null. |
| CLI-N24 | `cli_get_string` with valid command/name but no matching option returns `FT_ERR_NOT_FOUND`; sentinel output remains unchanged. | No getter failure body found. | Same common helper branch, wrapper in `cli_get_string.cpp`. |
| CLI-N25 | `cli_get_int64` with valid command/name but no matching option returns `FT_ERR_NOT_FOUND`; sentinel output remains unchanged. | No getter failure body found. | Same common helper branch, wrapper in `cli_get_int64.cpp`. |
| CLI-N26 | `cli_get_uint64` with valid command/name but no matching option returns `FT_ERR_NOT_FOUND`; sentinel output remains unchanged. | No getter failure body found. | Same common helper branch, wrapper in `cli_get_uint64.cpp`. |
| CLI-N27 | `cli_get_double` with valid command/name but no matching option returns `FT_ERR_NOT_FOUND`; sentinel output remains unchanged. | No getter failure body found. | Same common helper branch, wrapper in `cli_get_double.cpp`. |
| CLI-N28 | `cli_get_bool` on a present option of a different type returns `FT_ERR_UNSUPPORTED_TYPE`; sentinel output remains unchanged. | No getter type-mismatch body found. | Shared getter helper's type guard. |
| CLI-N29 | `cli_get_string` on a present option of a different type returns `FT_ERR_UNSUPPORTED_TYPE`; sentinel output remains unchanged. | No getter type-mismatch body found. | Shared getter helper's type guard. |
| CLI-N30 | `cli_get_int64` on a present option of a different type returns `FT_ERR_UNSUPPORTED_TYPE`; sentinel output remains unchanged. | No getter type-mismatch body found. | Shared getter helper's type guard. |
| CLI-N31 | `cli_get_uint64` on a present option of a different type returns `FT_ERR_UNSUPPORTED_TYPE`; sentinel output remains unchanged. | No getter type-mismatch body found. | Shared getter helper's type guard. |
| CLI-N32 | `cli_get_double` on a present option of a different type returns `FT_ERR_UNSUPPORTED_TYPE`; sentinel output remains unchanged. | No getter type-mismatch body found. | Shared getter helper's type guard. |
| CLI-N33 | `cli_find_option_const(nullptr, "x")` returns null. | No direct const-finder guard assertion found. | `cli.cpp:276` null-command guard. |
| CLI-N34 | `cli_find_option_const(valid_command, nullptr)` returns null. | No direct const-finder guard assertion found. | `cli.cpp:276` null-name guard. |
| CLI-N35 | `cli_find_option(valid_command, absent_name)` returns null. | Existing direct mutable call checks only a hit. | `cli.cpp:271` delegates to const finder. |
| CLI-N36 | `cli_find_option(nullptr, "x")` returns null. | No direct mutable-finder guard assertion found. | Mutable finder delegates to const-finder null-command guard. |
| CLI-N37 | `cli_find_option(valid_command, nullptr)` returns null. | No direct mutable-finder guard assertion found. | Mutable finder delegates to const-finder null-name guard. |
| CLI-N38 | `cli_get_bool` on a declared bool option with `present == FT_FALSE` returns `FT_ERR_NOT_FOUND`; sentinel output remains unchanged. | No getter failure body found. | `cli_get_option.cpp:18` not-present branch. |
| CLI-N39 | `cli_get_string` on a declared string option with `present == FT_FALSE` returns `FT_ERR_NOT_FOUND`; sentinel output remains unchanged. | No getter failure body found. | Same helper branch; separate public wrapper. |
| CLI-N40 | `cli_get_int64` on a declared int64 option with `present == FT_FALSE` returns `FT_ERR_NOT_FOUND`; sentinel output remains unchanged. | No getter failure body found. | Same helper branch; separate public wrapper. |
| CLI-N41 | `cli_get_uint64` on a declared uint64 option with `present == FT_FALSE` returns `FT_ERR_NOT_FOUND`; sentinel output remains unchanged. | No getter failure body found. | Same helper branch; separate public wrapper. |
| CLI-N42 | `cli_get_double` on a declared double option with `present == FT_FALSE` returns `FT_ERR_NOT_FOUND`; sentinel output remains unchanged. | No getter failure body found. | Same helper branch; separate public wrapper. |
| CLI-N43 | `cli_get_bool(nullptr, "verbose", &out)` returns `FT_ERR_INVALID_POINTER`; sentinel output remains unchanged. | No getter failure body found. | `cli_get_option.cpp:11` common null-command guard. |
| CLI-N44 | `cli_get_string(nullptr, "name", &out)` returns `FT_ERR_INVALID_POINTER`; sentinel output remains unchanged. | No getter failure body found. | Same helper guard; separate public wrapper. |
| CLI-N45 | `cli_get_int64(nullptr, "count", &out)` returns `FT_ERR_INVALID_POINTER`; sentinel output remains unchanged. | No getter failure body found. | Same helper guard; separate public wrapper. |
| CLI-N46 | `cli_get_uint64(nullptr, "count", &out)` returns `FT_ERR_INVALID_POINTER`; sentinel output remains unchanged. | No getter failure body found. | Same helper guard; separate public wrapper. |
| CLI-N47 | `cli_get_double(nullptr, "ratio", &out)` returns `FT_ERR_INVALID_POINTER`; sentinel output remains unchanged. | No getter failure body found. | Same helper guard; separate public wrapper. |
| CLI-N48 | `cli_get_bool(valid_command, nullptr, &out)` returns `FT_ERR_INVALID_POINTER`; sentinel output remains unchanged. | No getter failure body found. | `cli_get_option.cpp:11` common null-name guard. |
| CLI-N49 | `cli_get_string(valid_command, nullptr, &out)` returns `FT_ERR_INVALID_POINTER`; sentinel output remains unchanged. | No getter failure body found. | Same helper guard; separate public wrapper. |
| CLI-N50 | `cli_get_int64(valid_command, nullptr, &out)` returns `FT_ERR_INVALID_POINTER`; sentinel output remains unchanged. | No getter failure body found. | Same helper guard; separate public wrapper. |
| CLI-N51 | `cli_get_uint64(valid_command, nullptr, &out)` returns `FT_ERR_INVALID_POINTER`; sentinel output remains unchanged. | No getter failure body found. | Same helper guard; separate public wrapper. |
| CLI-N52 | `cli_get_double(valid_command, nullptr, &out)` returns `FT_ERR_INVALID_POINTER`; sentinel output remains unchanged. | No getter failure body found. | Same helper guard; separate public wrapper. |

## PROVISIONAL: excluded from stable missing subtotal

| ID | Candidate | Why not a stable expected assertion yet | Existing body/source evidence |
|---|---|---|---|
| CLI-P01 | Valid parsed option followed by invalid token: assert prior option and command state. | Neither rollback nor partial-commit semantics is documented. | `cli.cpp` applies values as it walks and returns on error; existing tests assert errors but not the complete prior state. |
| CLI-P02 | Valid option followed by missing value: assert option/positionals after failure. | Same unstated partial-parse policy. | Missing-value error is covered; after-error state is not. |
| CLI-P03 | Valid config line followed by malformed config line: assert command state. | Transaction/partial-merge policy is undocumented. | Config merge walks lines in order; bodies cover valid merge only. |
| CLI-P04 | `cli_get_double` handling of `nan`. | Finite-only acceptance policy is unspecified. | `test_cli_get_double.cpp` checks ordinary finite input; implementation uses `strtod` and does not check `ERANGE`. |
| CLI-P05 | `cli_get_double` handling of `inf`. | Same unresolved numeric policy. | Same evidence. |
| CLI-P06 | `cli_get_double` handling of `-inf`. | Same unresolved numeric policy. | Same evidence. |
| CLI-P07 | `cli_get_double` underflow result. | Underflow acceptance/range policy unspecified. | Same evidence. |
| CLI-P08 | `cli_get_double` overflow result. | Overflow acceptance/range policy unspecified. | Same evidence. |
| CLI-P09 | Bare `--` terminates option parsing and captures subsequent option-looking token as positional. | Conventional behavior is not established by README/API contract; source currently routes `--` through long-option lookup and returns not-found. | No terminator body. Do not treat conventional CLI behavior as a guaranteed contract. |
| CLI-P10 | `cli_merge_config_file` read failure returns native error and preserves command state. | Need stable file error fixture and state/ownership contract. | Existing config-file body covers successful read/merge only; implementation propagates file read error. |
| CLI-P11 | Multi-character short option such as `-abc` is rejected (or parsed as a cluster). | Intended cluster support/rejection is not documented. | Parser currently rejects tokens longer than `-x`; no body tests cluster behavior. |
| CLI-P12 | Short-option repeated/value grammar characterization. | No API contract establishes cluster semantics beyond the current parser implementation. | Current typed parse body covers one-letter short option with separate value. |
| CLI-P13 | Environment variable overrides default when both are present. | Expected precedence is not clearly specified by public docs. | `test_cli_parse_env_and_default_values` asserts defaults and env-backed presence/value but does not assert precedence when both sources are configured. |

## COVERED reference rows

| ID | Covered behavior (limited claim) | Actual body evidence |
|---|---|---|
| CLI-C01 | Signed/unsigned integer bounds and invalid overflow/whitespace text. | `test_cli.cpp:test_cli_parse_integer_boundaries_rejects_overflow`. |
| CLI-C02 | Exact inline long-option key; additional `=` retained in value; abbreviation rejected. | `test_cli.cpp:test_cli_parse_inline_long_option_requires_exact_match`. |
| CLI-C03 | Nested completion paths generated and internal nested-path limit enforced. This is not caller output-buffer boundary coverage. | Both bodies in `test_cli_completion.cpp`. |
| CLI-C04 | Duplicate short option names return `FT_ERR_ALREADY_EXISTS`. | `test_cli_validate.cpp:test_cli_validate_large_option_list_preserves_error_order_and_allocation_fallback` explicitly asserts this before later error-order cases. |
| CLI-C05 | A child command with nonzero positional capacity and null positional storage returns `FT_ERR_INVALID_POINTER` during recursive validation. | `test_cli_validate.cpp:test_cli_validate_indexed_subcommands_preserve_tree_validation` sets `subcommands[3].positional_capacity = 1`, leaves storage null, and asserts `FT_ERR_INVALID_POINTER` before the duplicate-name assertion; the same public guard is reached recursively. |
| CLI-C06 | Mutable `cli_find_option` returns the declared mutable option pointer for an exact name. | `test_cli.cpp:test_cli_format_help_lists_commands_and_options` directly asserts `cli_find_option(&command, "verbose") == options + 0`. |

## Buffer-boundary fixture recipe

The exact output-capacity cases need one deterministic fixture per formatter, with stable names/descriptions/options and no environment-dependent values. First call the API with a comfortably large buffer and preserve the complete expected byte sequence. Let `n = strlen(expected)` excluding the terminating NUL. Then use an independently initialized fixture and test:

1. A non-null buffer with size `0`: expected `FT_ERR_INVALID_POINTER` from the implementation's explicit size guard.
2. A one-byte buffer: expected `FT_ERR_OUT_OF_RANGE` and `buffer[0] == '\0'`; both formatters initialize output before appending and the appenders terminate at the current offset on capacity failure.
3. Size `n + 1`: exact fit, expected success and byte-for-byte equality with expected output.

This recipe applies separately to `cli_format_help` and `cli_generate_completion_script`; output size zero is not interchangeable with size one. `test_cli_generate_completion_script_bounds_nested_paths` currently tests the internal `child_path[256]` bound, so it cannot substitute for these caller-buffer cases. For positional capacity, use `positionals[k]` with `positional_capacity = k`, parse exactly `k` tokens, then a separate reset fixture with `k+1`; assert the boundary result and count/storage do not exceed `k`.

The public signatures return status only and do not promise a required-size report. The size-0, size-1, and exact-fit results are explicit current implementation semantics. If project policy requires a separate prose contract before a MISSING row is accepted, keep CLI-N01–CLI-N06 provisional until that policy is settled.

## Windows compile/source discovery

No `.sln` or `.vcxproj` was found in the repository inventory. The Windows build path is the GNU Make graph's `Windows_NT` branch:

- Module source inclusion is manifest-driven: `Libft/mk/modules/CLI.mk` declares `CLI_SOURCES`; `Libft/mk/global_graph.mk` loads the manifest names and prefixes each source with `Modules/CLI/`. `Libft/mk/build_config.mk` includes `Modules/CLI` in the module directory set.
- Global test source discovery is wildcard-based in `Libft/mk/global_test_graph.mk:5-6`: `Test/main.cpp`, every `Test/Test/*.cpp`, and every `Test/API/*.cpp`. The same graph chooses `Test/libft_tests.exe` under `OS=Windows_NT` at line 19. Thus `test_cli_validate.cpp` and `test_cli_find_option_short.cpp` are part of the compiled global test source set even though the hand-maintained `CLI_TEST_FILES` group in `Libft/mk/test/test_groups.mk:137-147` omits them.
- Consequently those two cross-prefix bodies count as actual test assertions for this source audit; the group list omission is a focused-group selection discrepancy, not evidence that their bodies are absent or uncompiled by the global test target.

## Historical lineage and deduplication

Earlier grouped rows appear in `Libft/Docs/missing_test_case_count.md` as CLI-01..CLI-11 and were expanded in `tmp/libft_perf_review/missing-tests-atomic-math-services.md`. Their relationship to this ledger is:

| Historical row | Current atomic rows / disposition |
|---|---|
| CLI-01 and CLI-01a | CLI-P01 only; one partial-parse state question. |
| CLI-02 and CLI-02a | CLI-P02 only. |
| CLI-03 and CLI-03a | CLI-P03 only. |
| CLI-04; CLI-04a/b/c | CLI-N01–N03 only. |
| CLI-05; CLI-05a/b/c | CLI-N04–N06 only. |
| CLI-06; CLI-06a–e | CLI-P04–P08 only; prior QA downgraded unsupported numeric expectations to PROVISIONAL. |
| CLI-07; CLI-07a | CLI-P09 only; bare terminator remains uncontracted. |
| CLI-08; CLI-08a/b | CLI-N07–N08 only. |
| CLI-09 | CLI-C01; covered, not a gap. |
| CLI-10 | CLI-C02; covered, not a gap. |
| CLI-11 | CLI-C03; covered only for nested output/path bounds, not caller buffer sizes. |

The earlier broad CLI lifecycle census listed `cli_command` and `cli_option` as candidates because there were no class-name tests. The `AGENTS.md` lifecycle rules apply to classes, while these are POD-style structs; that census is not imported as a lifecycle MISSING row. No historical “app/arg” candidate was found in the prior CLI ledger files, so no additional app/argument row is added.

## Remaining evidence limits

- The output-buffer cases assert explicit implementation behavior, though no separate prose API contract exists for those exact capacities.
- CLI-P01–P03 require a chosen transaction policy; do not assert guessed rollback behavior.
- CLI-P04–P09 and CLI-P11–P13 remain unresolved by current prose contract.
- Config string storage ownership has no public cleanup API; no lifecycle test expectation is asserted until ownership is documented.
- This ledger is documentation only; it does not authorize or claim test implementation.
