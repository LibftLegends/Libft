# Math evaluator and roll allocation checkpoints

[Math roll allocation draft registrations](math_roll_allocation_drafts.md) are awaiting compilation and execution. The original audit follows.

The [integer evaluator](../../Modules/Math/math_eval.cpp), [dice evaluator](../../Modules/Math/math_roll.cpp), [vector storage](../../Modules/Template/vector.hpp) and [current evaluator and roll bodies](../../Test/Test/test_math_roll.cpp) establish the covered routes. Existing deep-expression tests verify successful evaluation. There is no existing failure test that selects either parent/group growth request or the final owning integer allocation.

Use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.cpp). Build all character fixtures before enabling it. An expression with 17 matched pairs of parentheses forces growth from inline capacity 8 to 16, then to 32. For integer evaluators, the element is the production `s_math_eval_frame`. Record both requests as 16 and 32 frame widths, using a scoped hook at entry to capture the element count and failed size if needed. The dice parser uses 16 and 32 elements of `int32_t`. There is no random outcome dependency when using `1d1`.

For each injection case, take the live-slot baseline before calling the public function and inspect it immediately after its null result, before ending the controller. Log denied request size, successful requests that preceded it, and confirm no later ordinary allocation. Remove injection and retry the exact input through the same public function. Release the successful result through `cma_free`.

## Result allocation and nesting unwind

| ID | Public function and input | Exact selected stage and expected retry |
|---|---|---|
| MRAF-01 | `math_eval("7")` | Fail ordinary allocation 1, the returned integer. No parser heap request. Retry returns 7. |
| MRAF-02 | `math_eval`, 17 pairs around `7` | Fail allocation 1, parent capacity 16. Return null and never allocate capacity 32 or the integer. Retry returns 7. |
| MRAF-03 | `math_eval`, 17 pairs around `7` | Allow capacity 16, fail allocation 2 for capacity 32. Parent storage returns to baseline. Retry returns 7. |
| MRAF-04 | `math_eval`, 17 pairs around `7` | Allow both parent allocations, fail allocation 3 for the integer. Parent storage has already been released at the rejected request. Retry returns 7. |
| MRAF-05 | `math_roll("7")` | Fail allocation 1 at the delegated integer result. Confirm the dice buffer path never ran. Retry returns 7. |
| MRAF-06 | `math_roll`, 17 pairs around `7` | Fail allocation 1 at capacity 16 in the delegated evaluator. Retry returns 7. |
| MRAF-07 | `math_roll`, 17 pairs around `7` | Allow capacity 16, fail allocation 2 at capacity 32. No dice buffer or final integer. Retry returns 7. |
| MRAF-08 | `math_roll`, 17 pairs around `7` | Fail allocation 3 after both capacities have succeeded. Confirm no dice buffer and that parser storage is already released. Retry returns 7. |
| MRAF-09 | `math_roll("1d1")` | Fail allocation 1, four bytes for the mutable expression copy. No result request. Retry returns 1. |
| MRAF-10 | `math_roll`, 17 pairs around `1d1` | Allow the 38-byte mutable expression buffer, fail allocation 2 for 16 group offsets. Confirm buffer release and retry returns 1. |
| MRAF-11 | `math_roll`, 17 pairs around `1d1` | Allow mutable buffer and capacity 16, fail allocation 3 for 32 group offsets. Confirm both buffer and offsets are released. Retry returns 1. |
| MRAF-12 | `math_roll("1d1")` | Fail allocation 2 for the returned integer. Observe that the four-byte expression buffer was already freed despite both requests having the same size. Retry returns 1. |
| MRAF-13 | `math_roll`, 17 pairs around `1d1` | Let the expression buffer and both group capacities succeed. Fail allocation 4 for the final integer. All temporaries have already been freed. Retry returns 1. |

## Rejection after staged work

These cases observe allocations without denying them. A false result alone is insufficient to identify where rejection occurred.

| ID | Public function and input | Expected result and released resources |
|---|---|---|
| MRAF-14 | `math_roll("1d1?")` | Allocates one mutable copy, then rejects punctuation. The buffer is freed and no integer is requested. |
| MRAF-15 | `math_roll`, 17 matched pairs around `1d1/0` | Valid syntax allows mutable storage and both group growth requests. Inner group evaluation rejects division by zero. No integer is requested and all storage is freed. |
| MRAF-16 | `math_roll("1d1/0")` | Top-level evaluation rejects division by zero after creating the mutable buffer. That buffer is freed and no integer is requested. |
| MRAF-17 | `math_eval`, 17 opening parentheses, `7`, then only 16 closing parentheses | Both parent growth requests succeed before the final unmatched parent is reported. Return null and free the stack without allocating the result. |

Strengthen `test_math_eval_uses_stack_storage_for_flat_expression` by verifying a single ordinary allocation of the result integer and zero live slots after releasing it. Its current cap establishes success with no request exceeding four bytes, but does not establish exact request count. This is one existing-body correction.

Count **17 ordinary cases**. Fixtures use only short defined input strings and print no allocator-sensitive memory contents.
