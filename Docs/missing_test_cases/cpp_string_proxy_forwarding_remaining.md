# `ft_string_proxy` forwarding: remaining cases

[CPP_class string proxies draft registrations](cpp_class_string_proxies_drafts.md) are awaiting compilation and execution. The original audit follows.

This inventory covers the member proxy `operator+` in [the public header](../../Modules/CPP_class/class_string.hpp) and [implementation](../../Modules/CPP_class/cpp_class_string_methods.cpp). The successful chain in `test_cpp_class_string_proxy_assignment_can_retry_after_copy_failure` calls the member overloads explicitly for C-string and char. The separately named `test_ft_string_operator_plus_chain_from_char_prefix_succeeds` currently asserts an allocation error in direct char-prefix concatenation.

The proxy type is explicitly exempt from lifecycle helpers/state guards under `Libft/AGENTS.md`'s proxy exception. The underlying `ft_string` operands still obey lifecycle guards. Rows below are separate, independently runnable outcomes; no allocation or failure-path bug reproduction is proposed.

| ID | Independent fixture and oracle | Evidence / status |
|---|---|---|
| SPF-01 | Build a successful proxy from `left + "-"`, then append an initialized `ft_string` via the proxy `operator+(const ft_string&)`; check `get_error()==FT_ERR_SUCCESS`, convert/assign the result, and verify exact concatenated bytes and unchanged inputs. | **UNCOVERED** — existing successful explicit chain uses proxy+C-string then proxy+char; no proxy+`ft_string` RHS assertion found. The overload delegates to the same underlying `ft_string` concatenation but is a distinct public forwarding signature. |
| SPF-02 | Create an error proxy from a deterministic failed concatenation; chain proxy+initialized `ft_string`, then check the chained proxy retains the original error and conversion/assignment propagates it to the destination. | **UNCOVERED** — `ft_string_proxy::operator+(const ft_string&)` has an early error-forwarding branch, but no focused test asserts that branch. Allocation failure can be induced with the existing CMA test controller; restore controller before observing/cleanup. |
| SPF-03 | As SPF-02, but chain proxy+C-string after the initial error and assert the same diagnostic is preserved. | **UNCOVERED** — no focused assertion of the proxy+C-string early error-forwarding branch. Existing successful chaining exercises its success branch only. |
| SPF-04 | As SPF-02, but chain proxy+char after the initial error and assert the same diagnostic is preserved. | **UNCOVERED** — no focused assertion of the proxy+char early error-forwarding branch. Existing successful chaining exercises its success branch only. |
| SPF-05 | With a successful proxy on the left, pass a default uninitialized `ft_string` as the RHS to proxy+`ft_string`; run through the existing SIGABRT expectation helper and assert lifecycle abort. | **UNCOVERED** — the proxy forwards to the underlying concatenation, whose append of an `ft_string` checks RHS lifecycle state. No focused proxy-chain operand guard body found. |
| SPF-06 | As SPF-05, but use an initialized then destroyed RHS `ft_string`; assert lifecycle abort. | **UNCOVERED** — destroyed RHS is an independent lifecycle guard branch; no focused proxy-chain operand guard body found. |

## Fixture details

- Invoke `proxy.operator+(right)` explicitly so the member overload is selected instead of the parallel free overload.
- For SPF-02–04, construct an error proxy directly with `FT_ERR_INVALID_ARGUMENT` before the target operation. Verify exact forwarding without risking allocation failure while constructing the error proxy returned by the member.
- For SPF-05/06, build a successful proxy from a plain initialized empty string and run the guard in a child-process fixture. Concatenation constructs a temporary string before reaching the RHS guard, so this call still crosses a nontrivial destructor even with no backing allocation. The [Windows abort reliability review](test_abort_helper_windows_reliability.md) describes the child fixture requirement.
- No separate proxy lifecycle-guard fixture is applicable: `ft_string_proxy` has no lifecycle state by contract. Proxy conversion allocation edge cases and proxy assignment retry are tracked by the existing focused tests/ownership ledger and are outside this remaining forwarding set.
- No separate successful proxy+C-string or proxy+char row is listed because the existing explicit chain already exercises both. The accessor inventory's broader direct operator coverage does not add a missing proxy-forwarding oracle.

**6 independently runnable missing cases.** Only this inventory file was added; implementation and test files were not changed.
