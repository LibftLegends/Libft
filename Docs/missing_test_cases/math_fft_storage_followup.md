# FFT and convolution alias, allocation, and lifecycle cases

[Math FFT and convolution draft registrations](math_spectral_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#math_fft_storage_followup-16) lists 16 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

The [implementation](../../Modules/Math/math_fft.cpp), [Math API contract](../../Modules/Math/README.md#fft-and-intervals), [existing bodies](../../Test/Test/test_math_fft.cpp), and [vector storage implementation](../../Modules/Template/vector.hpp) govern this pass. Earlier MATH-FFT-01–08 and MATH-CONV-01–03 retain their accounting.

## Aliasing and numerical output

Unless specified, each transform uses live vectors R = [1, 2] and I = [3, 4], with O and P as distinct live output vectors. The forward two-point transform yields real [3, -1] and imaginary [7, -1]. The inverse on those original inputs yields real [1.5, -0.5] and imaginary [3.5, -0.5]. Assert both output lengths and all elements. For a partially aliased output, verify the input whose vector is not overwritten remains unchanged. Each row makes one transform call.

| ID | Call / setup | Expected outcome |
|---|---|---|
| MFST-01 | `math_fft(R, I, R, I)` | Forward two-point result in direct in-place outputs. Existing forward body uses crossed outputs. |
| MFST-02 | `math_ifft(R, I, I, R)` | Inverse two-point result in crossed outputs. Existing inverse body uses direct in-place outputs. |
| MFST-03 | `math_fft(R, I, R, P)` | Correct forward result with only real output aliasing its own input. |
| MFST-04 | `math_fft(R, I, O, I)` | Correct forward result with only imaginary output aliasing its own input. |
| MFST-05 | `math_fft(R, I, I, P)` | Correct forward result when real output overwrites the original imaginary vector. Its old values must first be copied to P. |
| MFST-06 | `math_fft(R, I, O, R)` | Correct forward result when imaginary output overwrites the original real vector. Its old values must first be copied to O. |
| MFST-07 | `math_ifft(R, I, R, P)` | Correct inverse result with only real output aliasing its own input. |
| MFST-08 | `math_ifft(R, I, O, I)` | Correct inverse result with only imaginary output aliasing its own input. |
| MFST-09 | `math_ifft(R, I, I, P)` | Correct inverse result when real output overwrites the original imaginary vector. |
| MFST-10 | `math_ifft(R, I, O, R)` | Correct inverse result when imaginary output overwrites the original real vector. |
| MFST-11 | `math_fft(R, R, O, P)` | Both outputs equal [3, -1]. The shared input remains [1, 2]. |
| MFST-12 | `math_ifft(R, R, O, P)` | Both outputs equal [1.5, -0.5]. The shared input remains [1, 2]. |
| MFST-13 | `math_ifft(R, I, O, O)` with a sentinel in O. | Reject with `FT_ERR_INVALID_ARGUMENT` and preserve O. The direct shared-output rejection currently calls only forward FFT. |
| MFST-14 | Convolve [1, 2, 3] and [-2, 4] into a third vector with an existing sample. | Result [-2, 0, 2, 12], both inputs preserved. The direct success body publishes into the first input. |
| MFST-15 | Convolve one input [1, 2] with itself into a separate result vector. | Result [1, 4, 4], original contents preserved. |
| MFST-16 | Convolve [1, 2] with itself while all three arguments refer to that vector. | Result [1, 4, 4]. This exercises a single deduplicated vector and staged publication back into it. |
| MFST-17 | Convolve the one-sample vectors [`0x1p-41`] and [1]. | The only coefficient is exactly `0x1p-41`. All transforms have length one, so this value involves no frequency-stage roundoff. Current code clears small nonzero coefficients unconditionally. |

## Allocation with logical output preservation

Construct live inputs and sentinel outputs before activating the CMA controller. For FFT, use two 64-element inputs with a unit impulse at index zero and zero imaginary values. Start both outputs at size one, within vector inline capacity. Each output reserve requests 512 bytes. In second-allocation cases, verify the successful first reservation and the failed second attempt. Original output lengths and samples must survive. A successful reserve may retain its capacity. Reset the fault before retry. The forward result has 64 real ones and 64 imaginary zeros. The inverse result has 64 real values of 1/64 and 64 imaginary zeros.

For convolution, use two initialized inputs with exactly 32 elements and capacities of 32 after resize. Fill them with ones and twos. The work vector requests 2,048 bytes for four 64-element component planes. Growing the result to size 63 requests 504 bytes. Assert exact attempts, no leaked workspace before controller teardown, original samples/length in the result and both operands on failure, and retry with coefficient `2 * min(k + 1, 63 - k)` for each output index k.

| ID | Operation | Allocation checkpoint and outcome |
|---|---|---|
| MFST-18 | Forward FFT | Reject allocation 1 at real reserve. Imaginary reserve never runs. Return `FT_ERR_NO_MEMORY`. |
| MFST-19 | Forward FFT | Let real reserve grow, reject allocation 2 at imaginary reserve, and verify both logical outputs preserved. The existing failure body pre-reserves real storage so it cannot prove this transition. |
| MFST-20 | Inverse FFT | Reject allocation 1 at real reserve, leaving imaginary reserve unattempted and both outputs unchanged. |
| MFST-21 | Inverse FFT | Let real reserve grow, reject allocation 2 at imaginary reserve, and verify logical output preservation. |
| MFST-22 | Convolution with a distinct result containing a sentinel | Allocate workspace, then reject result growth. Return `FT_ERR_NO_MEMORY`. Workspace was released and result unchanged. |
| MFST-23 | Convolution into the first input | Allocate workspace, then reject aliased result growth. Return `FT_ERR_NO_MEMORY` with both inputs intact. |
| MFST-24 | Convolution into the second input | Allocate workspace, then reject aliased result growth. Return `FT_ERR_NO_MEMORY` with both inputs intact. |

The current transform reserve-failure body can additionally capture the single imaginary reserve attempt and retry the same configuration. The existing convolution allocation-failure body can record that the rejected request was workspace allocation and that result growth was never attempted. These are two existing-body corrections.

## Address-ordered lock acquisition failures

Use the [targeted recursive mutex fixture](cpp_big_number_arithmetic_locks.md) from the C++ owner inventory. Enable synchronization for all vectors in one array and pass operands in a scrambled order. Select the failing mutex by sorted address and observe matching releases for earlier acquisitions in reverse order. Verify no later acquisition, no operation-phase storage request, exact returned lock error, and unchanged vectors. Confirm no lock remains with `has_active_lock()` before querying values. Then reset the failure and retry. Each row injects one distinct acquisition stage.

| ID | Call | Failing acquisition |
|---|---|---|
| MFST-25 | FFT | First |
| MFST-26 | FFT | Second |
| MFST-27 | FFT | Third |
| MFST-28 | FFT | Fourth |
| MFST-29 | IFFT | First |
| MFST-30 | IFFT | Second |
| MFST-31 | IFFT | Third |
| MFST-32 | IFFT | Fourth |
| MFST-33 | Convolution | First |
| MFST-34 | Convolution | Second |
| MFST-35 | Convolution | Third |

## Lifecycle guards

In each row, use distinct normally constructed vectors and valid shapes. Only the indicated vector is inactive. U means default-constructed, D means initialized and explicitly destroyed. Leave all vector mutexes disabled and keep the fixtures outside the abort callback. Each call reaches the selected vector's lifecycle guard before allocating working storage. The existing tests do not invoke any transform or convolution with an inactive distinct vector.

| ID | Public function | Inactive vector |
|---|---|---|
| MFST-36 | `math_fft` | real input, U |
| MFST-37 | `math_fft` | real input, D |
| MFST-38 | `math_fft` | imaginary input, U |
| MFST-39 | `math_fft` | imaginary input, D |
| MFST-40 | `math_fft` | real output, U |
| MFST-41 | `math_fft` | real output, D |
| MFST-42 | `math_fft` | imaginary output, U |
| MFST-43 | `math_fft` | imaginary output, D |
| MFST-44 | `math_ifft` | real input, U |
| MFST-45 | `math_ifft` | real input, D |
| MFST-46 | `math_ifft` | imaginary input, U |
| MFST-47 | `math_ifft` | imaginary input, D |
| MFST-48 | `math_ifft` | real output, U |
| MFST-49 | `math_ifft` | real output, D |
| MFST-50 | `math_ifft` | imaginary output, U |
| MFST-51 | `math_ifft` | imaginary output, D |
| MFST-52 | `math_convolution` | first input, U |
| MFST-53 | `math_convolution` | first input, D |
| MFST-54 | `math_convolution` | second input, U |
| MFST-55 | `math_convolution` | second input, D |
| MFST-56 | `math_convolution` | result, U |
| MFST-57 | `math_convolution` | result, D |

## Defensive source follow-up

Operations obtain outer vector locks and then re-enter vector methods that can fail while acquiring their own locks. Validate nested access status before using a size or pointer and only publish after all required accesses succeed. Keep the existing lock lifetime and alias support. No unchecked-pointer fixture is proposed. Logical validation of supported sizes and allocation checks above uses bounded inputs.

Count **57 new cases**, 22 lifecycle and 35 ordinary, plus two existing-body corrections.
