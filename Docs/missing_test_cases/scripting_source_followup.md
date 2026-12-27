# Scripting Source and Compile Follow-up

**All planned Scripting cases passed.** See the [Scripting results](scripting_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

Scope: `scripting_engine` source compilation, parsing, direct source execution, source limits, and ordinary allocation/error paths. Bytecode verification/storage/deserialization and native callback behavior are excluded. This is a source-only audit of `Libft/AGENTS.md`, `Modules/Scripting/scripting.hpp`, `README.md`, `Docs/missing_test_cases/scripting.md`, `Docs/missing_test_cases/runtime_followup.md`, and the registered Scripting engine tests. No tests, builds, source, or existing inventory were changed.

## Existing registered coverage reviewed

`mk/test/test_groups.mk` registers `test_scripting_engine.cpp` and `test_scripting_native_manifest.cpp`. Relevant source-path coverage in the engine tests includes ordinary arithmetic and declarations, syntax/unknown-name failures, overflow in addition, result preservation when compile fails, operation-limit failure during a bounded loop, literals and strings, and successful/failed direct compile behavior. The native-manifest tests concern registration/lookup/ownership and are outside this source-path inventory.

Existing-body details that matter for gap counting:

- `test_scripting_engine_reports_bounded_and_malformed_execution` checks an unknown-native diagnostic code and several parse/runtime errors. It does not check the diagnostic span after a parser error.
- `test_scripting_engine_compiles_verifies_and_executes_bytecode` confirms failed compile leaves selected program fields unchanged (instruction count and two trailing sentinels), but not all logical program fields.
- No registered engine test constructs source at the documented source, aggregate string, instruction, local, or native-argument compile bounds.
- Direct source result retention is tested on success, but not when `new (std::nothrow) char[]` fails. Global test `operator new[]` routes this request through CMA, so a size-limit fixture is available.

## Confirmed missing rows

Each row specifies exactly one future `FT_TEST` body. Limit-boundary matrices stay within finite source and fixture sizes.

| ID | Status | Exact future `FT_TEST` spec | Evidence / fixture |
|---|---|---|---|
| SCR-S01 | MISSING | Compile with a null source and a valid seeded program output. Assert invalid argument and unchanged program. | The null source check is independent of the null output check. |
| SCR-S02 | MISSING | Execute with a null source and an initialized result sentinel. Assert invalid argument and unchanged result. | No null source body exists for the public execute entry. |
| SCR-S03 | MISSING | Compile a benign source at exactly the source-byte limit. Verify the parsed expression and published program. | Fixture: whitespace plus one literal, with a terminating NUL following the exact accepted length. |
| SCR-S04 | MISSING | Compile a string literal that exactly fills the program literal area including its terminator. Assert success and exact recorded size. | The aggregate literal allocation is fixed-size storage. |
| SCR-S05 | MISSING | Compile an ordinary flat expression that emits exactly the instruction limit. Verify the full instruction count and successful program verification. | Use a finite sequence of integer terms and additions, including the final return in the instruction count. |
| SCR-S06 | MISSING | Compile a benign program that declares and uses exactly the maximum supported locals. Assert the last local remains usable. | Produce distinct local names and a final reference to the last declared local. |
| SCR-S07 | MISSING | Compile a call to a harmless test native with exactly the maximum supported argument count. Verify the result is accepted without invoking the callback during compilation. | Current tests use smaller native argument lists. |
| SCR-S08 | MISSING | Set a zero operation limit. Assert out-of-range and the previously configured limit remains unchanged. | Use a distinct nondefault limit before the rejection. |
| SCR-S09 | MISSING | Deny the first retained literal result allocation. Assert no memory, unchanged caller result and no published engine storage. Verify a successful retry. | Compile the ordinary literal small. Observe rejection of the six-byte payload-plus-terminator request after fixture setup. |
| SCR-S10 | MISSING | `FT_TEST(test_scripting_rejects_out_of_range_integer_literal)`: execute the finite literal `9223372036854775808`, assert `FT_ERR_OUT_OF_RANGE`, and assert an initialized result sentinel is unchanged. | The parser checks decimal literal accumulation against `INT64_MAX`; existing overflow coverage is for addition after successful parsing. |
| SCR-S11 | TRACKED | Divide by zero in a verified program. | SC-EX05 owns the arithmetic status and output-preservation oracle. |
| SCR-S12 | TRACKED | Reject an out-of-range signed division. | SC-EX06 owns this separate arithmetic branch. |
| SCR-S13 | TRACKED | Reject an out-of-range signed subtraction. | SC-EX10 owns the checked subtraction branch. |
| SCR-S14 | TRACKED | Reject an out-of-range signed multiplication. | SC-EX11 owns the checked multiplication branch. |
| SCR-S15 | TRACKED | Reject signed minimum negation. | SC-EX07 owns the arithmetic status and output-preservation oracle. |
| SCR-S16 | MISSING | Compile a valid source with a null program output. Assert invalid argument. | Separate public destination guard. |
| SCR-S17 | MISSING | Execute a valid source with a null result. Assert invalid argument before compilation or evaluation. | Separate public destination guard. |
| SCR-S18 | MISSING | Compile benign source one character above the source-byte limit. Assert out-of-range and full preservation of the prior program. | An ordinary whitespace-padded fixture reaches only source length validation. |
| SCR-S19 | MISSING | Compile a simple literal one byte beyond the aggregate literal-data capacity. Assert FT_ERR_FULL and preserved output. | This exercises parser storage rather than serialized envelope validation. |
| SCR-S20 | MISSING | Compile a finite expression that would emit one more instruction than permitted. Require FT_ERR_FULL and preserved output. | Add one unary operation to the exact-limit expression from SCR-S05. |
| SCR-S21 | MISSING | Compile one more distinct local declaration than permitted. Assert FT_ERR_FULL, diagnostic location at the extra declaration and unchanged output. | Finite local table capacity case. |
| SCR-S22 | MISSING | Compile a call with one more argument than permitted. Assert FT_ERR_FULL and preserved program; no callback runs. | Bounded compile-only fixture. |
| SCR-S23 | MISSING | Set an operation limit one past the maximum supported value. Assert out-of-range and preservation of the prior nondefault limit. | Higher bound is a distinct rejected input. |
| SCR-S24 | MISSING | Fail a growth allocation after a first literal result has published owned engine storage. Assert the prior storage, its bytes, capacity, and current caller output are unchanged before a successful retry. | Observe the second, larger payload-plus-terminator request at the retention site. |
| SCR-S25 | MISSING | Execute a shorter second literal within the capacity of an already retained result. Assert complete new bytes and NUL, reuse of the buffer, and no new allocation. | Successful reuse is independent of the growth allocation failure. |
| SCR-S26 | MISSING | Compile a second declaration with the same local name. Assert already-exists, exact diagnostic span for the duplicate and unchanged output. | Duplicate native names are covered separately. |
| SCR-S27 | MISSING | Compile a local declaration missing its assignment separator. Assert invalid argument and diagnostic at the expected separator. | Existing syntax errors exercise different parser sites. |
| SCR-S28 | MISSING | Compile a local declaration missing its statement separator. Assert invalid argument and diagnostic at the expected separator. | Separate grammar check after successful expression emission. |
| SCR-S29 | MISSING | Query the diagnostic with a null output on an initialized engine. Assert invalid argument. | Receiver-state cases use a valid output and are separate. |
| SCR-S30 | MISSING | Execute an ordinary expression that compiles but fails with a runtime arithmetic error. Assert the returned error and that the diagnostic reflects this failure rather than a successful compilation state. | README promises the code from failed execution; a native diagnostic should not invent a source span where runtime mapping is unavailable. |
| SCR-S31 | MISSING | Seed a prior diagnostic, then exceed the public source-length limit during compile. Assert out-of-range and the new diagnostic code. | The current preflight return can leave the prior diagnostic unchanged. |
| SCR-S32 | MISSING | Successfully compile a valid expression after an ordinary parser error and verify the diagnostic resets to success. | Checks the transition on the same engine. |

## Existing-body corrections

These strengthen already registered bodies and are not added to the missing-row subtotal.

| Existing body | Exact correction | Reason |
|---|---|---|
| `test_scripting_engine_reports_bounded_and_malformed_execution` | Immediately after `engine.execute("true &&", &result)`, call `get_last_diagnostic` and assert `error_code == FT_ERR_INVALID_ARGUMENT`, `source_offset == 7U`, and `source_length == 1U`. | The compile parser reports the missing operand at end-of-input; current test checks only the returned error and does not verify its source span. |
| `test_scripting_engine_compiles_verifies_and_executes_bytecode` | Before the intentionally failing compile, preserve/assert `format_version`, `string_data_size`, and the first instruction's opcode/operand/auxiliary in addition to the current instruction count and trailing sentinels; assert each remains unchanged afterward. | The API comment promises failed compile leaves the caller program unchanged, while current body checks only selected fields. |

## Source-limit hold and exclusions

`FT_SCRIPTING_MAX_TOKENS` is declared in the public header but is not referenced in `scripting.cpp`. The parser has source-byte, local, argument, literal-data, and instruction limits instead. Do not prescribe a token-count test for a bound that the implementation does not enforce; clarify the intended token contract separately before adding an assertion.

Parser nesting and the unused token budget require an explicit resource-limit contract. Identify a predictable defensive budget and test ordinary inputs at that limit. The current source-length and emitted-instruction caps do not independently establish a recursion budget.

No allocator failure is proposed for compile/parse because these paths use fixed parser/program storage. Literal-result retention is the one confirmed fallible allocation on the direct source-evaluation path. Native callback return/error behavior, bytecode verification and serialization limits, and lifecycle/ownership cases remain excluded as requested.

## Historical baseline aliases

This document adds atomic source-path cases without retiring the grouped MISSING parents listed in `scripting.md` and `runtime_followup.md`:

- SCR-S01/S02 track only compile/execute null-argument portions of SC-O07. Other APIs in that grouped parent remain outside this source-only scope.
- SCR-S03 tracks SC-O08's source-byte boundary.
- SCR-S04–S07 track the string, instruction, local, and compile-only argument boundaries from SC-O09. The declared but unimplemented token constant is held separately above.
- SCR-S09 tracks the literal-result allocation failure portion of SC-O10; SCR-S04 tracks its string-data boundary.
- SC-O06 native callback behavior, SC-O11 bytecode serialization/storage, SC-O12 native registry count, and SC-L06/SC-L07 lifecycle cases are outside this inventory.

These are TRACKED aliases/additions only: no exact historical parent is retired, and they must not be added as replacements in a historical rollup without completing that parent’s remaining scope.

## Count

**27 additional ordinary cases** and two existing-body corrections. Five arithmetic aliases are tracked by [the executor checklist](scripting_execution_followup.md). The token and parser-nesting budget remains a held design question.
