# Math dual-number proxy follow-up

[Math dual number proxy draft registrations](math_proxy_drafts.md) are awaiting compilation and execution. The original audit follows.

Static Windows source and registered-body inventory for `ft_dual_number_proxy` in `ft_dual_number.hpp`, `math_autodiff.cpp`, `test_math_autodiff.cpp`, and `test_math_dual_number_lifecycle.cpp`. No source/tests/builds were changed or run.

The ordinary ledger covers the four arithmetic formulas on `ft_dual_number`, arithmetic failure behavior, and scalar conversion failure checkpoints. This follow-up inventories the public proxy-specific constructors, member arithmetic, and successful conversion route. Each row is an independent outcome.

## Missing proxy bodies

| ID | Status | One-test outcome | Source/body evidence |
|---|---|---|---|
| MATH-DP-01 | MISSING | Default proxy reports success and converts to an owning dual `(0,0)`. | Default constructor initializes `_value(0,0)` and success. No default-proxy body found. |
| MATH-DP-02 | MISSING | Error-code proxy reports the supplied error and converts to an owning zero-valued dual carrying that error. | Error constructor sets both proxy and nested dual error; no direct body found. |
| MATH-DP-03 | MISSING | Value-and-error proxy copies the supplied dual payload and requested error. | Initialize a dual `(2,3)`, construct proxy with a distinct error code, assert `get_error()`, convert and assert payload/error. No body covers this public constructor. |
| MATH-DP-04 | MISSING | Copy construction of a successful proxy preserves its payload and success status. | Create a proxy from a live `(2,3)` dual and copy-construct; assert copy status and conversion payload. No proxy copy-construction body found. |
| MATH-DP-05 | MISSING | Copy construction of an error proxy preserves the error. | Copy-construct from an error-code proxy; assert both proxy errors and converted dual error. The existing divide-by-zero chain converts its original proxy without copying it. |
| MATH-DP-06 | MISSING | Move construction transfers proxy payload/error and resets the source proxy error to success. | Move-construct from an error proxy; assert destination error and converted payload/error, then source `get_error() == FT_ERR_SUCCESS`. No move-construction body found. |
| MATH-DP-07 | MISSING | Proxy member `operator+` computes value and derivative sums. | Construct proxy for `(2,3)`, add live `(5,7)`, assert result proxy `(7,10)` and success. Existing direct formula candidates exercise `ft_dual_number::operator+`, not this overload. |
| MATH-DP-08 | MISSING | Proxy member `operator-` computes value and derivative differences. | Proxy `(5,7)` minus live `(2,3)` yields `(3,4)` and success. No proxy member subtraction assertion found. |
| MATH-DP-09 | MISSING | Proxy member `operator*` applies the product rule. | Proxy `(2,3)` times live `(5,7)` yields `(10,29)` and success. No proxy member multiplication assertion found. |
| MATH-DP-10 | MISSING | Proxy member `operator/` computes a finite nonzero quotient and derivative. | Proxy `(6,4)` divided by live `(2,1)` yields `(3,0.5)` and success. Existing quotient tests exercise the dual-number overload. |
| MATH-DP-11 | MISSING | Proxy member `operator+` propagates a pre-existing proxy error. | Start with error proxy; add a valid live dual and assert resulting proxy error remains the original code. No proxy-member error-forwarding body found. |
| MATH-DP-12 | MISSING | Proxy member `operator-` propagates a pre-existing proxy error. | Start with error proxy; subtract a valid live dual and assert resulting proxy error remains the original code. |
| MATH-DP-13 | MISSING | Proxy member `operator*` propagates a pre-existing proxy error. | Start with error proxy; multiply by a valid live dual and assert resulting proxy error remains the original code. |
| MATH-DP-14 | MISSING | Proxy member `operator/` propagates a pre-existing proxy error. | Start with error proxy; divide by a valid nonzero live dual and assert resulting proxy error remains the original code. This is separate from generating a divide-by-zero error on the dual-number overload. |
| MATH-DP-15 | STRENGTHEN | Verify the successful pointer conversion publishes success before value access. | `test_math_dual_number_quotient_handles_extreme_derivative_scales` already verifies the non-null owner, exact value and derivative. Capture the success diagnostic before those getters, which overwrite it. |
| MATH-DP-16 | MISSING | Move a successful value proxy and reset its source. | Move a live proxy with payload `(2,3)`. Assert the moved proxy has that payload and success, and the source proxy is valid and reports the reset value and derivative `(0,0)` when converted. Destroy both returned owners through their normal owning paths. |
| MATH-DP-17 | MISSING | Value-and-error constructor reports a failing source-lock acquisition. | Enable synchronization on the live dual `(2,3)`, inject `FT_ERR_INTERNAL` on its acquisition, and request a different error in the constructor. Confirm lock failure takes precedence and source payload/mutex remain unchanged. |
| MATH-DP-18 | MISSING | Copy construction reports a failing nested source-lock acquisition. | Enable synchronization on the test-visible nested value of a valid proxy. Deny its copy acquisition with `FT_ERR_INTERNAL`; preserve the source, publish the exact copy failure on the destination proxy, and retry. The current constructor reads the destination's reset operation field instead of the returned copy error. |
| MATH-DP-19 | MISSING | Move construction reports a failing nested source-lock acquisition and preserves the source's operation error. | Enable synchronization on the test-visible nested value of a proxy with a prior `FT_ERR_INVALID_ARGUMENT`. Deny its move acquisition with `FT_ERR_INTERNAL`. The destination reports the lock error and the prior source error, payload and mutex remain unchanged. Current move construction reads the reset destination field and resets the source proxy status even after failure. |

## Contract holds and scope

- `ft_dual_number_proxy` is an error/value forwarding helper, not a lifecycle owner; its contained `ft_dual_number` owns normal lifecycle cleanup. Proxy construction/copy/move here means the proxy's public value operations, not a separate lifecycle-state matrix.
- The only registered proxy-specific test is `test_math_dual_number_proxy_chain_propagates_error`. It constructs the divide-by-zero proxy through `ft_dual_number::operator/`, converts it to a pointer, and checks the converted dual's error. It does not assert proxy `get_error()`, proxy copy/move, proxy member arithmetic, or a successful conversion.
- `math_autodiff_remaining.md` MATH-AD-03–06 cover the base dual-number arithmetic formulas; they do not call the proxy member overloads declared on `ft_dual_number_proxy`.
- `math_autodiff_failure_followup.md` MADF-20/21 cover conversion allocation failure and nested-copy lock failure. They are failure checkpoints and remain separate from MATH-DP-15.
- No separate expectation is assigned to global last-error state or to NaN/infinity/overflow outcomes. The reviewed public contract does not establish those as additional outcomes.

Count **18 missing ordinary cases** and **one existing-body correction**. For MATH-DP-18/19, inspect the failed proxy's error without converting a nested value whose lifecycle state is D.
