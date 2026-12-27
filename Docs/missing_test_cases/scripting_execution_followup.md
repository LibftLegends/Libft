# Scripting bytecode verification and execution

**All planned Scripting cases passed.** See the [Scripting results](scripting_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

Each row is one test. Use a valid engine, normal program values and bounded unit fixtures. Verifier cases stop at public validation. Execution cases use successfully verified programs, preseed the result, and check that errors cannot publish a result. The source compiler, lifecycle guards, and serialized envelope have their own checklists.

## Verification

| ID | Status | Test case |
|---|---|---|
| SC-VE01 | MISSING | Verify an in-memory program marked with an unsupported format version. Require invalid argument. |
| SC-VE02 | MISSING | Verify an in-memory program with zero instructions. Require invalid argument. |
| SC-VE03 | MISSING | Verify a program whose declared instruction count exceeds the supported count. Require invalid argument during program metadata validation. |
| SC-VE04 | MISSING | Verify a program whose declared literal storage exceeds the supported capacity. Require invalid argument during program metadata validation. |
| SC-VE05 | MISSING | Verify a boolean literal outside the two supported values. Require invalid argument. |
| SC-VE06 | MISSING | Verify a local-load instruction with an invalid local slot. Require invalid argument. |
| SC-VE07 | MISSING | Verify a local-store instruction with an invalid local slot and an available value. Require invalid argument from local-slot validation. |
| SC-VE08 | MISSING | Verify an invalid string-literal range. Require invalid argument before a program is accepted. |
| SC-VE09 | MISSING | Verify a duplicate-value operation with no available value. Require invalid argument. |
| SC-VE10 | MISSING | Verify a local-store operation with a valid local slot and no available value. Require invalid argument. |
| SC-VE11 | MISSING | Verify a unary arithmetic operation with no operand. Require invalid argument. |
| SC-VE12 | MISSING | Verify a unary logical operation with no operand. Require invalid argument. |
| SC-VE13 | MISSING | Verify a pop with no value available. Require invalid argument. |
| SC-VE14 | MISSING | Verify a binary arithmetic expression with too few operands. Require invalid argument. |
| SC-VE15 | MISSING | Verify a binary comparison with too few operands. Require invalid argument. |
| SC-VE16 | MISSING | Verify a binary logical operation with too few operands. Require invalid argument. |
| SC-VE17 | MISSING | Verify a native invocation requesting an ID absent from this engine's registry. Require invalid argument and no callback. |
| SC-VE18 | MISSING | Verify a native invocation whose argument count exceeds the supported maximum. Require invalid argument and no callback. |
| SC-VE19 | MISSING | Verify a native invocation with a supported argument count and insufficient operands. Require invalid argument and no callback. |
| SC-VE20 | MISSING | Verify a conditional branch with a valid destination and no condition value. Require invalid argument. |
| SC-VE21 | MISSING | Verify a conditional branch with a valid condition value and an invalid destination. Require invalid argument. |
| SC-VE22 | MISSING | Verify an unconditional branch with an invalid destination. Require invalid argument. |
| SC-VE23 | MISSING | Verify a return with an empty value stack. Require invalid argument. |
| SC-VE24 | MISSING | Verify a return with more than one live value. Require invalid argument. |
| SC-VE25 | MISSING | Verify a reachable instruction sequence ending without a terminal return. Require invalid argument rather than acceptance of fallthrough. |

## Execution and publication

| ID | Status | Test case |
|---|---|---|
| SC-EX01 | MISSING | Call `execute_program` with a verified benign program and a null result. Assert invalid argument and no callback. |
| SC-EX02 | MISSING | Pass an unsupported-version program to `execute_program`. Assert the verifier's error, unchanged result and no execution. |
| SC-EX03 | MISSING | Set the operation limit to exactly the length of a small verified straight-line program. Assert it completes with the expected result. |
| SC-EX04 | MISSING | Set the limit one below the required length of the same straight-line program. Assert `FT_ERR_FULL`, unchanged result, and successful retry at the exact limit. |
| SC-EX05 | MISSING | Execute a verified integer division with a zero divisor. Assert `FT_ERR_INVALID_ARGUMENT` and unchanged result. |
| SC-EX06 | MISSING | Execute a verified integer division whose signed result is out of range. Assert `FT_ERR_INVALID_ARGUMENT` and unchanged result. |
| SC-EX07 | MISSING | Execute a verified negation of the minimum signed integer and assert out-of-range with unchanged result. |
| SC-EX08 | MISSING | Execute a verified negation of a boolean value and assert the current operand error with unchanged result. |
| SC-EX09 | MISSING | Execute verified addition whose result is outside the signed range. Assert out-of-range without publishing a result. |
| SC-EX10 | MISSING | Execute verified subtraction whose result is outside the signed range. Assert out-of-range without publishing a result. |
| SC-EX11 | MISSING | Execute verified multiplication whose result is outside the signed range. Assert out-of-range without publishing a result. |
| SC-EX12 | MISSING | Execute a verified arithmetic expression with a noninteger operand. Assert invalid argument and unchanged result. |
| SC-EX13 | MISSING | Execute a verified string-literal result with the input program kept alive. Assert the result borrows exactly the program's string span and has its expected length. |
| SC-EX14 | MISSING | Execute a verified empty string-literal result. Assert the string type and zero length. Keep the program alive for the borrowed result. |
| SC-EX15 | STRENGTHEN | Split `test_scripting_engine_executes_programs_across_inline_stack_limit` into separate existing depth-32 and depth-33 success cases and the existing lower-budget failure. Seed and check the failure result so successful prior iterations cannot hide publication on error. |
| SC-EX16 | STRENGTHEN | In `test_scripting_engine_compiles_verifies_and_executes_bytecode`, separate join-depth rejection and unsupported-opcode rejection from the successful compile/execute and failed-compile preservation scenarios. Require each verifier fixture to reach its named condition. |
| SC-EX17 | MISSING | Execute a compiler-produced true conditional with a callback only in the false branch. Assert the true value and zero callback invocations. |
| SC-EX18 | MISSING | Execute a compiler-produced false conditional with a callback only in the true branch. Assert the alternate value and zero callback invocations. |
| SC-EX19 | MISSING | Execute a verified call with the maximum supported number of ordinary arguments. Use a harmless callback that records exact argument order and count and returns a fixed result. |

The existing suite covers the inline stack threshold, divergent stack-depth rejection at a branch join, an unrecognized opcode, ordinary loop execution, and the compiler-to-executor path for integer and boolean values. The maximum runtime stack and serialized limits are separate checks. [Verifier and executor](../../Modules/Scripting/scripting.cpp), [existing test bodies](../../Test/Test/test_scripting_engine.cpp)

**Count.** 42 additional ordinary cases and two existing-body corrections. Native execution is pending.
