# Big Number arithmetic and allocation checkpoints

[CPP_class number arithmetic draft registrations](cpp_class_number_arithmetic_drafts.md) are awaiting compilation and execution. The original audit follows.

Evidence comes from the [implementation](../../Modules/CPP_class/cpp_class_big_number.cpp), [arithmetic tests](../../Test/Test/test_big_number_arithmetic.cpp), [proxy tests](../../Test/Test/test_cpp_class_big_number_operation_errors.cpp), and [mutex tests](../../Test/Test/test_big_number_mutex.cpp). Each missing ID is one registration.

Construct operands before activating the [CMA failure controller](../../Test/Test/test_cma_failure_injection.cpp). Capture ordinary allocation attempts and sizes at callback entry, including failed requests. Assert proxy and class error before another operation changes class TLS. Check canonical zero and resource ownership after failure. After the failed proxy leaves scope, check its tracked slots are gone before ending the controller. Restore allocation and retry the same entry point with unchanged operands.

| ID | Public operation and checkpoint | Expected result and evidence |
|---|---|---|
| BNAR-01 | `0 + 12345678901234567890`, fail allocation 1 (21 bytes). | `FT_ERR_NO_MEMORY` from copying the right magnitude, then exact positive result on retry. The signed-sum failure test uses two nonzero operands. |
| BNAR-02 | `12345678901234567890 + 0`, fail allocation 1 (21 bytes). | Failure from copying the left magnitude and exact positive retry. |
| BNAR-03 | `-12345678901234567890 - 0`, fail allocation 1 (21 bytes). | Failure from subtraction's zero-subtrahend branch. Retry returns the unchanged negative operand. Existing signed subtraction failure uses two nonzero operands. |
| BNAR-04 | `12345678901234567890 * 2`, fail allocation 1 (22 bytes). | Failure at digit-product result reservation, followed by exact retry `24691357802469135780`. |
| BNAR-05 | `1 * -12345678901234567890`, fail allocation 1 (21 bytes). | Failure at unit-multiplier magnitude copy, followed by exact negative retry. Existing digit-one success uses this shortcut without injection. |
| BNAR-06 | Multiply two 320-digit values of the form `10^319 + 1`. Allow the 641-byte output reservation and fail the 576-byte grouped workspace. | Public proxy reports `FT_ERR_NO_MEMORY`, contains canonical zero, and releases the successful reservation at disposal. Retry equals `10^638 + 2 * 10^319 + 1`. The current public failure hits result reservation first. Its direct helper test reaches workspace failure without checking wrapper cleanup. |
| BNAR-07 | `12345678901234567890 / 12`. Allow the 21-byte quotient reservation and fail the 16-byte remainder reservation. | `FT_ERR_NO_MEMORY` from the second allocation, no partial quotient survives, disposal returns to baseline, and retry gives `1028806575102880657`. The existing wide-operands test rejects the first reservation. |
| BNAR-08 | `-12345678901234567890 % 12345678901234567891`, fail allocation 1 (21 bytes). | Failure from copying the smaller dividend. Retry retains its sign and magnitude. The existing smaller-dividend case covers success. |
| BNAR-09 | `100 % 7`, fail allocation 1 (16 bytes). | Failure from reserving the nonzero single-digit remainder, then exact retry `2`. |
| BNAR-10 | `-1234 / 1234`, fail allocation 1 (16 bytes). | Equal-magnitude quotient fails to construct `1`. Retry returns negative `1`. |
| BNAR-11 | `-1234 % 1234` with allocation 1 armed to fail. | Success and canonical nonnegative zero, with zero allocation attempts. Existing remainder tests exercise larger and smaller dividends. |
| BNAR-12 | `-3 / 10` with allocation 1 armed to fail. | Success and canonical nonnegative zero, with zero allocation attempts. Existing division tests use greater dividend magnitudes. |

## Modular exponentiation

Use base `2`, exponent `3`, and modulus `7`, except where stated. Fresh arithmetic values start without digit storage and these operations request the 16-byte minimum capacity. The first call allocates the result object. Subsequent requests come from the stages below. Assert call count and request kind, capture `get_error()` promptly, inspect initialized canonical zero on a post-object failure, and delete the returned object before checking zero live slots. Verify all three input values and rerun the same input after injection. Existing BN-O25 owns failure of allocation 1.

| ID | Checkpoint | Expected result and evidence |
|---|---|---|
| BNAR-13 | Negative modulus `-7` with positive exponent `3`. Arm failure after allocation 1. | Return initialized zero with `FT_ERR_INVALID_ARGUMENT`. Verify only the result object was requested. Existing domain-order test uses a negative exponent and positive modulus. |
| BNAR-14 | Base `14`, exponent `3`, modulus `7`. | Return initialized canonical zero with success after base reduction. Existing modular-power bodies do not reach the zero-residue early exit for a positive exponent. |
| BNAR-15 | Fail allocation 3, copying modulus after successful exponent copy. | `FT_ERR_NO_MEMORY`. The earlier exponent copy is freed while the returned zero owner remains valid. Existing large-exponent failure rejects the exponent copy first. |
| BNAR-16 | Fail allocation 4, allocating the initial digit buffer in `result.assign("1")`. | `FT_ERR_NO_MEMORY`. Both copied inputs release their buffers and the returned result is initialized zero. |
| BNAR-17 | Fail allocation 5 at `*this % modulus_value`, copying magnitude 2 into its temporary proxy. | Exact allocation error is propagated by `store_value` before assigning the proxy. The initialized result returns zero and no temporary storage survives. |
| BNAR-18 | Fail allocation 6, copying the successful first modulo proxy into the local base. | Exact allocation error is propagated from assignment. The successful modulo proxy and input copies release their buffers. |
| BNAR-19 | Fail allocation 7 in the first odd iteration at `result * base`. The initial result is 1, so multiplication requests storage for a magnitude copy. | Exact allocation error propagates before copying into local product. |
| BNAR-20 | Fail allocation 8, copying the successful first odd-iteration multiplication proxy into local product. | The multiplication proxy releases its buffer. The returned zero retains the allocation error. |
| BNAR-21 | Fail allocation 9, first odd-iteration `product % modulus_value`, when the product magnitude 2 is copied into the remainder proxy. | Exact error propagates and the local product buffer is released. |
| BNAR-22 | Use base `-2` and modulus `5`. Fail allocation 7 at `base + modulus_value` after staging the negative remainder. | Exact allocation error propagates from negative-remainder normalization. Retry gives `2`. |
| BNAR-23 | Use exponent `2`. Fail allocation 7 at `base * base` in the first, even iteration. | Exact allocation error propagates from the first square. Retry gives `4`. No odd-product call precedes this reservation. |

Later loop allocations depend on decimal width, buffer capacity reuse and multiplication or division path selection. Define additional stages with verified request traces before choosing failure indices. Plain initialization creates a zero value without allocating digits, so failed result-object initialization is held until an actual fallible step exists.

## Proxy operators

Start each forwarding case with a named successful proxy from `2 + 3`. Call just the listed operator with an initialized right operand. Assert proxy success, assign into an initialized destination, and verify exact value. In error cases, use a named proxy from `25 / 0`, pass a valid right operand, arm and observe zero allocation attempts, and check the returned proxy and class error retain `FT_ERR_DIVIDE_BY_ZERO`. The existing failed `operator+` chain retains its own registration.

| ID | Operation | Expected result |
|---|---|---|
| BNAR-24 | Successful proxy `+ 2`. | `7`. |
| BNAR-25 | Successful proxy `- 2`. | `3`. |
| BNAR-26 | Successful proxy `* 2`. | `10`. |
| BNAR-27 | Successful proxy `/ 2`. | `2`. |
| BNAR-28 | Successful proxy `% 2`. | `1`. |
| BNAR-29 | Failed proxy `- 2`. | Prior divide error, no new work. |
| BNAR-30 | Failed proxy `* 2`. | Prior divide error, no new work. |
| BNAR-31 | Failed proxy `/ 2`. | Prior divide error, no new work. |
| BNAR-32 | Failed proxy `% 2`. | Prior divide error, no new work. |

## Existing-body corrections

| ID | Existing body | Change |
|---|---|---|
| BNAR-C01 | `test_big_number_division_reuses_multiples_for_signed_wide_operands` | Record the rejected allocation in the division and modulus calls independently. Division rejects quotient reserve first. Modulus rejects its remainder reserve first. Neither reaches the products table. |
| BNAR-C02 | `test_big_number_wide_divisor_table_can_retry_after_allocation_failure` | Observe successful reserve requests before the 1,296-byte table failure on each route and check all tracked temporary buffers after proxy disposal. The cap reaches the table, but the body currently verifies only the resulting error and retry output. |
| BNAR-C03 | `test_big_number_mod_pow_large_exponent_and_allocation_retry` | Observe allocation of the owner and rejection of the 161-byte exponent copy before modulus copy. Retry the original 160-digit exponent after restoring allocation and check `129178092070375075311913512543` using an independently computed integer result. The current body retries with a different value. |
| BNAR-C04 | `test_big_number_reports_second_operand_lock_error_and_retries` | Its first operand has no mutex, so the existing override cannot demonstrate releasing a real first lock on a second-acquisition failure. Engage both mutexes and target only the higher-address operand with a scoped hook. Record one real acquisition and matching release on the first mutex before retry. |

Count **32 missing ordinary tests and four existing-body corrections**. The previously accepted BN-O25 allocation case keeps its original count.
