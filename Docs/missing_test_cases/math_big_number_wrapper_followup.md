# Math Big Number GCD and LCM wrapper tests

[Math big number wrappers draft registrations](math_big_wrappers_drafts.md) are awaiting compilation and execution. The original audit follows.

The [source](../../Modules/Math/math_big_number.cpp) exposes two overloads each for GCD and LCM. [Existing tests](../../Test/Test/test_math_big_number.cpp) directly cover result-object and second-operand digit allocation failure for both overloads with `error_out`. The no-output overloads occur only in successful calls or retries. The earlier [helper inventory](math_integer_classification_followup.md) owns the both-zero GCD case.

## Operand guards

Each row uses the stated overload and one inactive argument. Construct the guard target normally. For D, initialize then destroy it. Keep the untested operand live and nonzero and both owners outside the callback. Each call must abort before allocating the result. U means default-constructed, D means destroyed.

| ID | Public overload | Inactive operand |
|---|---|---|
| MBN-G01 | `math_big_gcd(first, second, error_out)` | First U |
| MBN-G02 | `math_big_gcd(first, second, error_out)` | First D |
| MBN-G03 | `math_big_gcd(first, second, error_out)` | Second U |
| MBN-G04 | `math_big_gcd(first, second, error_out)` | Second D |
| MBN-G05 | `math_big_gcd(first, second)` | First U |
| MBN-G06 | `math_big_gcd(first, second)` | First D |
| MBN-G07 | `math_big_gcd(first, second)` | Second U |
| MBN-G08 | `math_big_gcd(first, second)` | Second D |
| MBN-G09 | `math_big_lcm(first, second, error_out)` | First U |
| MBN-G10 | `math_big_lcm(first, second, error_out)` | First D |
| MBN-G11 | `math_big_lcm(first, second, error_out)` | Second U |
| MBN-G12 | `math_big_lcm(first, second, error_out)` | Second D |
| MBN-G13 | `math_big_lcm(first, second)` | First U |
| MBN-G14 | `math_big_lcm(first, second)` | First D |
| MBN-G15 | `math_big_lcm(first, second)` | Second U |
| MBN-G16 | `math_big_lcm(first, second)` | Second D |

## Failure publication and unwind

Use inputs `6` and `100000000000000002`, allocated before injection. Since the digit buffers require 16 and 19 bytes respectively, verify the request at each failed allocation callback. Expect null on owner-object failure and an owning initialized zero after any later failure. Read the class error before checking the numeric result. Where the overload has `error_out`, seed it with a different value and assert both diagnostics. Delete the returned owner and inspect tracked live storage before controller teardown. After restoring allocation or removing the lock fault, retry the same overload and require unchanged operands and exact output. GCD is 6 and LCM is 100000000000000002 for this fixture.

| ID | Public overload | Failure checkpoint |
|---|---|---|
| MBN-F01 | GCD with `error_out` | Allow owner-object allocation, fail first operand digit copy at allocation 2. |
| MBN-F02 | LCM with `error_out` | Allow owner-object allocation, fail first operand digit copy at allocation 2. |
| MBN-F03 | GCD without `error_out` | Fail owner-object allocation 1 and read class error from the live first operand. |
| MBN-F04 | LCM without `error_out` | Fail owner-object allocation 1 and read class error from the live first operand. |
| MBN-F05 | GCD without `error_out` | Fail first operand digit copy at allocation 2. |
| MBN-F06 | LCM without `error_out` | Fail first operand digit copy at allocation 2. |
| MBN-F07 | GCD without `error_out` | Allow the first operand copy and fail the second operand digit copy at allocation 3. |
| MBN-F08 | LCM without `error_out` | Allow the first operand copy and fail the second operand digit copy at allocation 3. |
| MBN-F09 | GCD with `error_out` | Enable synchronization only on operand one and inject its copy lock failure. No operand digit copy succeeds. |
| MBN-F10 | GCD with `error_out` | Enable synchronization only on operand two and inject its copy lock failure. First copy succeeds and then releases. |
| MBN-F11 | LCM with `error_out` | Enable synchronization only on operand one and inject its copy lock failure. No operand digit copy succeeds. |
| MBN-F12 | LCM with `error_out` | Enable synchronization only on operand two and inject its copy lock failure. First copy succeeds and then releases. |
| MBN-F13 | GCD without `error_out` | Enable synchronization only on operand one and inject its copy lock failure. Class error records lock status. |
| MBN-F14 | GCD without `error_out` | Enable synchronization only on operand two and inject its copy lock failure. Class error records lock status after first copy releases. |
| MBN-F15 | LCM without `error_out` | Enable synchronization only on operand one and inject its copy lock failure. Class error records lock status. |
| MBN-F16 | LCM without `error_out` | Enable synchronization only on operand two and inject its copy lock failure. Class error records lock status after first copy releases. |

Use `FT_ERR_NO_MEMORY` for the allocation denial and an exact distinguishable recursive mutex lock error for the copy-lock cases. The latter can use the existing global test override because exactly one input mutex is enabled during each operation.

Count **32 individual missing registrations**, 16 lifecycle and 16 ordinary. A selected failure within the Euclidean or LCM arithmetic stages is separate pending source-to-allocation tracing.
