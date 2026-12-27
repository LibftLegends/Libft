# `ft_bitset` follow-up inventory

[CPP_class bitset draft registrations](cpp_class_bitset_followup_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source and direct `FT_TEST` body review, 2026-12-07. Documentation only: no tests, builds, or source changes. The implementation is `Modules/CPP_class/bitset.hpp` and `cpp_class_bitset.cpp`. The existing baseline rows CPP-L30 and CPP-L31 already claim lifecycle/bounds and allocation/retry coverage; this note adds no duplicate of those claims. The scope matrix still marks CPP_class partial, and the atomic census's 217 CPP_class accepted cases does not enumerate `ft_bitset` additions. IDs below are local to this follow-up and are not additions to either central total.

## Direct body evidence checked

The three direct files are `Test/Test/test_template_bitset.cpp`, `test_template_bitset_thread_safety.cpp`, and `test_template_bitset_thread_safety_contract.cpp`. Their registrations directly establish basic set/reset/flip/test/clear use, set/reset/test/flip out-of-range diagnostics, zero and exact-block sizing, maximum-size allocation failure/retry, cross-block copy, allocation-failed copy retry, inactive-method and duplicate-initialize aborts, error-query lifecycle behavior, default destroy, enable/disable/access, move preserving thread safety, busy teardown retry, caller-held-source-lock rejection, and injected source-lock failures for copy/move. The cross-block copy body proves destination independence for one bit. These covered behaviors are evidence only and contribute zero cases below.

## Additional independently runnable scenarios

U = uninitialised, I = initialized, D = destroyed. Each row is one proposed registration. For normal cleanup, explicitly destroy initialized receivers after assertions.

| ID | Status | Scenario and exact fixture/assertions | Basis / non-overlap |
|---|---|---|---|
| BITSET-01 | MISSING | Self-copy initialize: initialize one `ft_bitset` with 9 bits, set bit 4, call `value.initialize(value)`, then assert success, size 9, bit 4 set, and successful destroy. | Copy implementation has an explicit self-source no-op branch. Existing cross-block copy uses distinct objects. |
| BITSET-02 | MISSING | Self-move: initialize one 9-bit value, enable thread safety, set bit 4, call `value.move(value)`, then assert success, size 9, safety remains enabled, bit 4 remains set, and destroy succeeds. | `move` has its own self-source no-op branch. Existing move tests use distinct source and destination. |
| BITSET-03 | MISSING | Copy into I destination: initialize source at 2 blocks + 1 bit and set first/last bits; initialize destination at 3 bits and set bit 2; call `destination.initialize(source)`. Assert destination has source size/content, source retains both bits, destination's old bit is absent, then destroy both. | Contract allows replacing initialized destination; existing copy only initializes a fresh destination. |
| BITSET-04 | MISSING | Move into I destination: initialize source at two blocks plus one bit and set first and last bits; initialize destination at three bits and set bit two. Call `destination.move(source)`, check destination bits and exact transferred allocation, verify the old allocation was released, and capture the source D state with a read-only test accessor. | Contract allows replacing an initialized destination. A callable diagnostic or successful reinitialize alone cannot prove D rather than all other inactive states. |
| BITSET-05 | MISSING | Lock without a mutex: initialize an 8-bit value without enabling safety; set `acquired` to `FT_TRUE`, call `lock(&acquired)`, assert success and `acquired == FT_FALSE`; call `unlock(FT_FALSE)`, assert success through `get_error()`, then destroy. | `lock_internal` explicitly succeeds with no mutex and clears the output flag. Current lock access body exercises only an enabled mutex. |
| BITSET-06 | MISSING | Repeated enable: initialize an 8-bit value, enable safety twice, assert both return success and safety stays enabled; disable once, assert safety is disabled and destroy succeeds. | `enable_thread_safety` explicitly treats an existing mutex as success. Existing enable/disable tests enable only once. |
| BITSET-07 | MISSING | Copy-initialize a live destination from a real initialized-then-destroyed source. | Both end D. Release the destination's prior storage and preserve the source diagnostic captured before destination teardown. No backing allocation is attempted. AGENTS explicitly permits D source propagation. |
| BITSET-08 | MISSING | Directly move from a real D source into a live destination. | Both end D, old destination storage is freed and no new block is allocated. Capture the source diagnostic before calling move and verify it after stored-state publication. |
| BITSET-09 | MISSING | Enable thread safety on a live bitset and reject the outer recursive mutex allocation. | Exactly one ordinary wrapper allocation attempt. Require no-memory status, no mutex publication, bit storage retained and a usable retry. |
| BITSET-10 | MISSING | Permit wrapper allocation and set `pt_recursive_mutex_fail_native_allocation_for_test` immediately before enabling. | The one-shot native hook is consumed, the outer wrapper is released before controller cleanup, bits and owner state are retained, and enable can be retried. |

## Contract conflicts and unresolved boundaries

| Topic | Disposition | Evidence and next decision |
|---|---|---|
| Copy/move from D | SPECIFIED | `Libft/AGENTS.md` explicitly allows D-source copy and move propagation. BITSET-07 and BITSET-08 assert that contract when replacing live owners. Review the remaining receiver states separately. |
| Deterministic mutex allocation failure | SPECIFIED | BITSET-09 uses an ordinary CMA allocation denial and BITSET-10 uses the PThread native-allocation flag. Neither path is a bitset backing-storage allocation failure. |
| Largest-size arithmetic boundary | Unresolved; excluded | `initialize_data` computes rounded block count and multiplies it by `sizeof(ft_size_t)` before `cma_malloc`. Existing maximum-size test reaches a deterministic denied CMA allocation and validates retry; it does not establish a safe independently specified arithmetic-overflow input/result. No synthetic huge allocation is proposed. |

## Totals

This follow-up contains **10 independently specified missing cases**, nine lifecycle and one ordinary. The CPP-L30/CPP-L31 behaviors that have direct regression bodies are not recounted.
