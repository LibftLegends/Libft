# Math broader review progress

[Math dual number and spline owners draft registrations](math_owner_transfers_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math big number wrappers draft registrations](math_big_wrappers_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math linear algebra mutex management draft registrations](math_linear_mutex_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math polynomial and spline guards draft registrations](math_polynomial_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math transform and interval boundaries draft registrations](math_transforms_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math spline ownership draft registrations](math_spline_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math FFT and convolution draft registrations](math_spectral_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math roll allocation draft registrations](math_roll_allocation_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math roll expressions and helpers draft registrations](math_roll_boundaries_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math integer classification draft registrations](math_integer_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math statistics draft registrations](math_statistics_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math automatic differentiation failures draft registrations](math_ad_faults_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math automatic differentiation results draft registrations](math_ad_results_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math automatic differentiation guards draft registrations](math_ad_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math dual number proxy draft registrations](math_proxy_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math owner locks draft registrations](math_transfer_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math single locks and transforms draft registrations](math_unary_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math binary lock errors draft registrations](math_binary_drafts.md) are awaiting compilation and execution. The original audit follows.

[Reconciled 83 earlier cases](math_reconciliation.md). The additional lock-count assertions await verification.

The broader source and registered-test review is complete for the families listed in the [Math build manifest](../../mk/modules/Math.mk). The inventories record accepted cases, existing-body corrections, and source or contract work before implementation and native Windows verification.

| Family | Evidence and remaining review |
|---|---|
| Scalar, classification and statistics helpers | [Original low-level audit](math.md), [scalar and statistics follow-up](math_scalar_public_followup.md), [integer and classification follow-up](math_integer_classification_followup.md), and [storage and range](math_statistics_storage_and_range.md). Thirteen cases cover copy allocation, ordered and inline routes, and finite intermediate overflow. Nonpositive-input contracts remain in the scalar ledger. |
| Big Number GCD/LCM wrappers | [Operand guards and failure checkpoints](math_big_number_wrapper_followup.md) adds 32 cases, including all 16 overload/operand lifecycle combinations. [Arithmetic unwind](math_big_number_arithmetic_unwind.md) adds 30 later allocations through Euclidean, quotient, sign and product stages. |
| FFT, convolution and interval arithmetic | [Prior helper review](math.md), [FFT storage and guards](math_fft_storage_followup.md), and [interval operations](math_interval_remaining.md). Adds 68 cases across aliasing, staged growth, address-ordered locks, inactive vectors, coefficient preservation and interval calls. The interval error-precedence policy and checked access under FFT's outer locks remain source follow-ups. |
| Autodiff, polynomial and spline | [Owner lifecycle cases](math_owners.md), [ordinary autodiff](math_autodiff_remaining.md), [autodiff guards and failure checkpoints](math_autodiff_failure_followup.md), and [polynomial and spline](math_polynomial_remaining.md). The final pass adds [dual proxy cases](math_dual_proxy_followup.md) and [spline ownership and unwind](math_spline_owner_unwind_followup.md). |
| Linear algebra | [Owner cases](math_owners.md), [quaternion guards](math_quaternion_guards.md), [public lifecycle and native mutex failures](math_linear_algebra_public_guards.md), [operation locks](math_linear_algebra_operation_locks.md), ordinary [vector](math_vectors_ordinary_remaining.md), [matrix](math_matrices_ordinary_remaining.md) and [quaternion](math_quaternion_ordinary_remaining.md) methods, and [owner failure diagnostics](math_linear_owner_failure_followup.md). |
| Roll parser and evaluator | [Ordinary public cases](math_roll_ordinary_remaining.md), [allocation and unwind](math_roll_allocation_followup.md), and [direct helper review](math_roll_helper_followup.md). Sampling distribution stays in RNG. Undocumented spellings remain tracked in the ordinary ledger. |

The first checkpoint added **35 cases**, including **16 lifecycle**. The transform, interval, autodiff and spline review added **194 cases**, including **86 lifecycle**, and five existing-body corrections. Linear algebra and roll added **326 cases**, including **172 lifecycle**, and four existing-body corrections. The final pass adds **139 cases**, including **62 lifecycle**, and three existing-body corrections. Math now holds **897 accepted cases**.

| Follow-up | Implementation boundary |
|---|---|
| FFT and spline locked access | Check access statuses before consuming spans or coefficient data, keep the necessary lock held across access, and preserve the source on failed staged spline commit. [FFT storage](math_fft_storage_followup.md) [Spline ownership](math_spline_owner_unwind_followup.md) |
| Computation error and range | Preserve dual proxy errors, the full gradient on publication failure, representable statistics results and legitimate small convolution coefficients. [Dual proxies](math_dual_proxy_followup.md) [Autodiff failure](math_autodiff_failure_followup.md) [Statistics](math_statistics_storage_and_range.md) [Convolution](math_fft_storage_followup.md) |
| Contracts and platform fixtures | Decide interval error precedence, non-finite and cutoff semantics, native mutex teardown behavior and optional roll spellings where explicitly held. Repair the registered Windows raw-storage and callback-local abort fixtures. [Interval](math_interval_remaining.md) [Matrix](math_matrices_ordinary_remaining.md) [Roll](math_roll_ordinary_remaining.md) [Windows fixtures](test_abort_helper_windows_reliability.md) |
