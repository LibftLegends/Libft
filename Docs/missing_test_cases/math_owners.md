# Math lifecycle owner test ledger

[Math dual number and spline owners draft registrations](math_owner_transfers_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 115 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#math_owners-115) lists their IDs and registrations and supersedes their original missing labels below.

This document reconciles lifecycle candidates for `ft_dual_number`, `ft_cubic_spline`, and the seven vector/matrix/quaternion resource owners against public declarations, source, `Libft/AGENTS.md`, and actual `FT_TEST` bodies. It is separate from the helper ledger in `math.md`.

No production, test, or build files were changed; no builds or tests were run. The audit inspected `ft_dual_number.hpp` / `math_autodiff.cpp`, `ft_cubic_spline.hpp` / `math_polynomial.cpp`, `vector2/3/4.hpp`, `matrix2/3/4.hpp`, `quaternion.hpp`, corresponding linear algebra sources, and the Math lifecycle test files.

## Declaration and contract scope

- `ft_dual_number` declares default and `(double value, double derivative)` constructors, default/value/copy/move `initialize` overloads, explicit `move`, `destroy`, and thread-safety helpers. `Libft/AGENTS.md` explicitly permits the specialized Math value constructor; its implementation routes setup through `initialize(value, derivative)`.
- `ft_cubic_spline` declares only a default constructor, copy/move `initialize` overloads, explicit `move`, `destroy`, and thread-safety helpers. It initializes its five vector members in `initialize()`.
- The seven linear algebra owners each have default and value constructors and lifecycle APIs. Their value constructors are also explicitly exempted by the Math constructor exception.
- `ft_dual_number_proxy` is expressly an error/value forwarding proxy and is excluded as a lifecycle owner.
- Authoritative `Libft/AGENTS.md` rules used here: `destroy()` in uninitialized/already-destroyed state is a success no-op; `initialize()` on initialized state aborts; copy/move source state is validated before self identity; destination may be uninitialized, destroyed, or initialized; destroyed source propagates destroyed destination; failed copy/move leaves destination destroyed.

## `ft_dual_number`

| ID | Status | One-test behavior | Evidence |
|---|---|---|---|
| MATH-DL-01 | MISSING | `destroy()` on never-initialized owner succeeds and leaves state uninitialized. | No body calls destroy before initialization; `math_autodiff.cpp::destroy` early-returns success unless initialized. |
| MATH-DL-02 | COVERED | A second destroy after teardown succeeds. | `test_math_dual_number_initialize_destroy_cycle` asserts initial/init/destroyed states and second destroy success. Corrects old MATH-01, which mistakenly said missing. |
| MATH-DL-22 | STRENGTHEN | Assert dual-number state remains destroyed after the second successful `destroy()`. | `test_math_dual_number_initialize_destroy_cycle` checks state after first destroy and asserts the second return, but does not check state again. |
| MATH-DL-03 | MISSING | Successful destroy then reinitialize same owner and verify reset then newly supplied value/derivative. | Same lifecycle test stops after second destroy; `initialize()` permits destroyed state and resets both fields. |
| MATH-DL-04 | MISSING | Default `initialize()` on initialized owner aborts. | No death test; source has explicit initialized-state abort. |
| MATH-DL-05 | MISSING | `initialize(value, derivative)` on initialized owner aborts. | No overload death test; it delegates to guarded default `initialize()`. |
| MATH-DL-06 | MISSING | Live `initialize(const&)` self-copy succeeds and preserves both components. | `test_math_dual_number_copy_and_move_initialise` copies to distinct fresh object; source has `this == &other` fast path. |
| MATH-DL-07 | MISSING | Live explicit `move(self)` succeeds and preserves both components. | No self-move assertion; source has initialized-source validation then identity fast path. |
| MATH-DL-08 | MISSING | Live rvalue self-initialize succeeds and preserves components. | No direct rvalue self case; public overload delegates to `move()`. Kept distinct as a public overload. |
| MATH-DL-09 | MISSING | Copy initialize from distinct uninitialized source aborts. | No dual source-state death test; `initialize(const&)` explicitly aborts on uninitialized source. |
| MATH-DL-10 | MISSING | Explicit `move()` from distinct uninitialized source aborts. | No move source-state death test; `move()` explicitly aborts on uninitialized source. |
| MATH-DL-11 | MISSING | Rvalue initialize from uninitialized source aborts. | No direct rvalue failure body; overload delegates to `move()`. |
| MATH-DL-12 | MISSING | Copy from destroyed source returns success and leaves destination destroyed with reset fields. | No body; source has a distinct destroyed-source propagation branch. |
| MATH-DL-13 | MISSING | Explicit move from destroyed source returns success and leaves destination destroyed. | No body; `move()` has its own destroyed-source branch. |
| MATH-DL-14 | MISSING | Rvalue initialize from destroyed source returns success and leaves destination destroyed. | No body; public overload delegates to `move()`. |
| MATH-DL-15 | MISSING | Copy live source over initialized destination; assert new components and source unchanged. | Existing copy body targets a fresh destination; source destroys an initialized destination before copy. |
| MATH-DL-16 | MISSING | Explicit successful move over initialized destination; assert transfer and source reset. | `test_math_dual_number_move_lock_failure_leaves_source_intact` has an initialized destination only on failure; successful move targets fresh destination. |
| MATH-DL-17 | MISSING | Rvalue initialize live source over initialized destination; assert transfer and source reset. | `test_math_dual_number_copy_and_move_initialise` uses fresh moved destination; no matching overwrite body. |
| MATH-DL-18 | MISSING | Copy live source into destroyed destination and verify initialized copied state. | No destroyed-destination copy body; lifecycle contract permits it. |
| MATH-DL-19 | MISSING | Explicit move live source into destroyed destination and verify initialized state. | No destroyed-destination `move()` body. |
| MATH-DL-20 | MISSING | Rvalue initialize live source into destroyed destination and verify initialized state. | No destroyed-destination rvalue body. |
| MATH-DL-21 | COVERED | Lock failure leaves move destination destroyed and source intact/thread-safe. | `test_math_dual_number_move_lock_failure_leaves_source_intact` asserts `FT_ERR_INTERNAL`, destination destroyed, source `7.0/2.0`, source mutex true. |
| MATH-DL-F1 | MISSING | Inject failure when copy initialize locks a thread-safe source; assert error, destroyed destination, and unchanged source fields/mutex. | `pt_recursive_mutex_lock_override_error_code` is deterministic and `initialize(const&)` has an explicit lock-error branch. Current failure test applies the seam to explicit `move()`, not copy initialize. |
| MATH-DL-F2 | MISSING | Fail the CMA-backed outer recursive-mutex wrapper allocation during `enable_thread_safety()`; verify valid initialized state and successful retry. | CMA-linked nothrow `operator new` calls `cma_malloc`; assert captured no-memory status, no published mutex/false safety, restored live-slot baseline, then retry. |
| MATH-DL-F3 | MISSING | Fail inner native mutex storage allocation during `enable_thread_safety()`; verify valid initialized state and successful retry. | Set `pt_recursive_mutex_fail_native_allocation_for_test`; capture returned status before any getter, then explicitly clear/capture the thread-local hook before assertions. After failed wrapper cleanup, assert the captured hook value shows it was consumed, the wrapper slot was reclaimed, and retry succeeds. |

Other direct lifecycle evidence: `test_math_dual_number_thread_safety_toggle` asserts false→enable→true→disable→false. `test_math_dual_number_copy_and_move_initialise` verifies live copy and rvalue move into fresh objects. `test_math_dual_number_move_and_thread_safety_preserve_math_errors` verifies source mutex state during move. These do not assert the missing state pairs above.

## `ft_cubic_spline`

| ID | Status | One-test behavior | Evidence |
|---|---|---|---|
| MATH-CS-01 | MISSING | `destroy()` on never-initialized spline succeeds and leaves state uninitialized. | No body calls destroy before initialization; `math_polynomial.cpp::destroy` early-returns success unless initialized. |
| MATH-CS-02 | COVERED | Repeated destroy after teardown succeeds. | `test_math_cubic_spline_initialize_destroy_cycle` asserts initial/init/destroyed states and a second successful destroy. Corrects old MATH-03, which mistakenly said missing. |
| MATH-CS-21 | STRENGTHEN | Assert spline state remains destroyed after the second successful `destroy()`. | `test_math_cubic_spline_initialize_destroy_cycle` checks state after first destroy and asserts second return, but does not check state again. |
| MATH-CS-03 | MISSING | Successful destroy then reinitialize same spline and verify all five member vectors initialize cleanly. | The lifecycle body stops after repeated destroy; `initialize()` initializes each member vector after destroyed state. |
| MATH-CS-04 | MISSING | Default `initialize()` on initialized spline aborts. | No death test; source has explicit initialized-state abort. |
| MATH-CS-05 | MISSING | Live copy self-initialize succeeds and retains all coefficient vectors. | `test_math_cubic_spline_copy_move_initialise` copies to a distinct fresh destination; source has identity fast path. |
| MATH-CS-06 | MISSING | Live explicit `move(self)` succeeds and preserves spline vectors. | No self-move body; source has identity fast path after source-state validation. |
| MATH-CS-07 | MISSING | Live rvalue self-initialize succeeds and preserves spline vectors. | No direct rvalue self body; overload delegates to `move()`. |
| MATH-CS-08 | MISSING | Copy initialize from uninitialized source aborts. | No source-state death test; explicit source guard exists. |
| MATH-CS-09 | MISSING | Explicit `move()` from uninitialized source aborts. | No move source-state death test; explicit source guard exists. |
| MATH-CS-10 | MISSING | Rvalue initialize from uninitialized source aborts. | No direct rvalue failure body; overload delegates to `move()`. |
| MATH-CS-11 | MISSING | Copy from destroyed source returns success and leaves destination destroyed. | No body; source has destroyed-source propagation branch. |
| MATH-CS-12 | MISSING | Explicit move from destroyed source returns success and leaves destination destroyed. | No body; `move()` has a separate destroyed-source branch. |
| MATH-CS-13 | MISSING | Rvalue initialize from destroyed source returns success and leaves destination destroyed. | No body; public overload delegates to `move()`. |
| MATH-CS-14 | MISSING | Copy live source over initialized destination and verify new coefficient storage. | Existing copy body targets a fresh destination; source destroys initialized destination before copy. |
| MATH-CS-15 | MISSING | Explicit successful move over initialized destination verifies transfer/source reset. | `test_math_cubic_spline_guarded_move_failure_keeps_source_storage` exercises initialized destination only on a failure; success test targets fresh destination. |
| MATH-CS-16 | MISSING | Rvalue initialize live source over initialized destination succeeds and verifies transfer/source reset. | No matching successful overwrite body. |
| MATH-CS-17 | MISSING | Copy live source into destroyed destination and verify initialized copied state. | No body; lifecycle contract permits destroyed destination. |
| MATH-CS-18 | MISSING | Explicit move live source into destroyed destination and verify initialized transferred state. | No body. |
| MATH-CS-19 | MISSING | Rvalue initialize live source into destroyed destination and verify initialized transferred state. | No body. |
| MATH-CS-20 | COVERED | Guarded move allocation failure leaves destination destroyed and source storage/value/mutex intact. | `test_math_cubic_spline_guarded_move_failure_keeps_source_storage` asserts `FT_ERR_NO_MEMORY`, destination destroyed, source vector size 128/value 9.0, source vector safety true. |
| MATH-CS-F1 | MISSING | Inject recursive-mutex lock failure during copy initialize; assert returned error, destination destroyed, source values/storage unchanged. | `pt_recursive_mutex_lock_override_error_code` deterministically reaches the explicit `lock_error` branch in `ft_cubic_spline::initialize(const&)`. No spline test sets the seam. |
| MATH-CS-F2 | MISSING | Inject recursive-mutex lock failure during explicit move; assert returned error, destination destroyed, source values/storage unchanged. | Same seam reaches `ft_cubic_spline::move` source lock branch. Existing guarded move test injects CMA allocation failure later in vector copying, not this lock failure. |
| MATH-CS-F3 | MISSING | CMA allocation failure while copy-initializing the first populated spline member (`_x_values`) returns failure, destroys partial destination, and preserves source storage. | Populate only source `_x_values` beyond inline capacity before enabling the controller; fail its first reserve. Existing guarded move test exercises a copy path through `move()` only, not `initialize(const&)`. |
| MATH-CS-F4 | MISSING | Fail the CMA-backed outer recursive-mutex wrapper allocation during spline `enable_thread_safety()`; verify valid initialized state and successful retry. | CMA-linked nothrow `operator new` calls `cma_malloc`; assert captured no-memory status, no published mutex/false safety, restored live-slot baseline, then retry. |
| MATH-CS-F5 | MISSING | Fail inner native mutex storage allocation during spline `enable_thread_safety()`; verify valid initialized state and successful retry. | Set `pt_recursive_mutex_fail_native_allocation_for_test`; capture returned status before any getter, then explicitly clear/capture the thread-local hook before assertions. After failed wrapper cleanup, assert the captured hook value shows it was consumed, the wrapper slot was reclaimed, and retry succeeds. |

Other direct evidence: `test_math_cubic_spline_move_transfers_heap_storage` verifies storage pointer transfer under CMA restriction, source mutex and reuse; `test_math_cubic_spline_copy_move_initialise` verifies copy/rvalue move into fresh destinations; `test_math_cubic_spline_thread_safety_toggle` tests helper transitions.

## Seven vector/matrix/quaternion owners

The seven types are `vector2`, `vector3`, `vector4`, `matrix2`, `matrix3`, `matrix4`, and `quaternion`. Each numbered row below is one type/method/state case. The old grouped `MATH-05` is corrected per type. Rows state exact test-body evidence; function names are from `test_math_linear_algebra_*.cpp` unless otherwise noted.

| ID | Status | One-test behavior | Evidence |
|---|---|---|---|
| MATH-LA-01 | MISSING | Fresh uninitialized `vector2::destroy()` is success/no-op. | No fresh-destroy body; additional lifecycle file only has vector2 destroy-twice. |
| MATH-LA-02 | MISSING | Fresh uninitialized `vector3::destroy()` is success/no-op. | No fresh-destroy body. |
| MATH-LA-03 | MISSING | Fresh uninitialized `vector4::destroy()` is success/no-op. | No fresh-destroy body. |
| MATH-LA-04 | MISSING | Fresh uninitialized `matrix2::destroy()` is success/no-op. | No fresh-destroy body. |
| MATH-LA-05 | STRENGTHEN | Fresh uninitialized `matrix3::destroy()` explicitly returns `FT_ERR_SUCCESS`. | `test_matrix3_destroy_uninitialised_succeeds` helper discards the return; outer body asserts only no SIGABRT. |
| MATH-LA-06 | MISSING | Fresh uninitialized `matrix4::destroy()` is success/no-op. | No fresh-destroy body. |
| MATH-LA-07 | MISSING | Fresh uninitialized `quaternion::destroy()` is success/no-op. | No fresh-destroy body. |
| MATH-LA-08 | STRENGTHEN | Both `vector2::destroy()` calls after teardown explicitly return `FT_ERR_SUCCESS`. | `test_vector2_destroy_twice_succeeds` helper discards both returns; outer body asserts only no SIGABRT. |
| MATH-LA-09 | MISSING | Repeated `vector3::destroy()` succeeds. | No repeated-destroy body. |
| MATH-LA-10 | MISSING | Repeated `vector4::destroy()` succeeds. | No repeated-destroy body. |
| MATH-LA-11 | MISSING | Repeated `matrix2::destroy()` succeeds. | No repeated-destroy body. |
| MATH-LA-12 | MISSING | Repeated `matrix3::destroy()` succeeds. | No repeated-destroy body. |
| MATH-LA-13 | MISSING | Repeated `matrix4::destroy()` succeeds. | No repeated-destroy body. |
| MATH-LA-14 | MISSING | Repeated `quaternion::destroy()` succeeds. | No repeated-destroy body. |
| MATH-LA-15 | MISSING | Live self-copy initialize preserves `vector2`. | No `initialize(v)` with same object; source has self identity fast path. |
| MATH-LA-16 | MISSING | Live self-copy initialize preserves `vector3`. | Same. |
| MATH-LA-17 | MISSING | Live self-copy initialize preserves `vector4`. | Same. |
| MATH-LA-18 | MISSING | Live self-copy initialize preserves `matrix2`. | Same. |
| MATH-LA-19 | MISSING | Live self-copy initialize preserves `matrix3`. | Same. |
| MATH-LA-20 | MISSING | Live self-copy initialize preserves `matrix4`. | Same. |
| MATH-LA-21 | MISSING | Live self-copy initialize preserves `quaternion`. | Same. |
| MATH-LA-22 | MISSING | `initialize(rvalue_self)` preserves `vector2`. | `test_vector2_self_move_initialised_keeps_values` only calls explicit `move(self)`. |
| MATH-LA-23 | MISSING | `initialize(rvalue_self)` preserves `vector3`. | Self-move test only calls `move(self)`. |
| MATH-LA-24 | MISSING | `initialize(rvalue_self)` preserves `vector4`. | Self-move test only calls `move(self)`. |
| MATH-LA-25 | MISSING | `initialize(rvalue_self)` preserves `matrix2`. | Self-move test only calls `move(self)`. |
| MATH-LA-26 | MISSING | `initialize(rvalue_self)` preserves `matrix3`. | Self-move test only calls `move(self)`. |
| MATH-LA-27 | MISSING | `initialize(rvalue_self)` preserves `matrix4`. | Self-move test only calls `move(self)`. |
| MATH-LA-28 | MISSING | `initialize(rvalue_self)` preserves `quaternion`. | Self-move test only calls `move(self)`. |
| MATH-LA-29 | MISSING | Explicit `move()` from distinct uninitialized `vector2` source aborts. | Per-class abort file asserts copy-source death for each type, not move-source death. `move()` has an explicit source-state guard. |
| MATH-LA-30 | MISSING | Explicit `move()` from distinct uninitialized `vector3` source aborts. | Same. |
| MATH-LA-31 | MISSING | Explicit `move()` from distinct uninitialized `vector4` source aborts. | Same. |
| MATH-LA-32 | MISSING | Explicit `move()` from distinct uninitialized `matrix2` source aborts. | Same. |
| MATH-LA-33 | MISSING | Explicit `move()` from distinct uninitialized `matrix3` source aborts. | Same. |
| MATH-LA-34 | MISSING | Explicit `move()` from distinct uninitialized `matrix4` source aborts. | Same. |
| MATH-LA-35 | MISSING | Explicit `move()` from distinct uninitialized `quaternion` source aborts. | Existing `test_quaternion_self_move_uninitialised_aborts` uses self as source; distinct-source path not directly asserted. |
| MATH-LA-36 | MISSING | Uninitialized self `move(self)` aborts for `vector2`. | Only quaternion has this exact self/uninitialized death body; AGENTS requires source validation before self no-op. |
| MATH-LA-37 | MISSING | Uninitialized self `move(self)` aborts for `vector3`. | No direct body. |
| MATH-LA-38 | MISSING | Uninitialized self `move(self)` aborts for `vector4`. | No direct body. |
| MATH-LA-39 | MISSING | Uninitialized self `move(self)` aborts for `matrix2`. | No direct body. |
| MATH-LA-40 | MISSING | Uninitialized self `move(self)` aborts for `matrix3`. | No direct body. |
| MATH-LA-41 | MISSING | Uninitialized self `move(self)` aborts for `matrix4`. | No direct body. |
| MATH-LA-42 | FIXTURE REPAIR | Repair the existing quaternion self-move death-test fixture to use a valid default-constructed owner. | `test_quaternion_self_move_uninitialised_aborts` asserts SIGABRT, but its helper creates only raw bytes via `memset` and `reinterpret_cast`; it never begins a `quaternion` object lifetime. This is a fixture repair for the existing registration, not a new registration. Windows also needs safe process isolation because the current SIGABRT helper uses `siglongjmp` across a nontrivial local owner. |
| MATH-LA-43 | MISSING | Successful copy initialize over live `vector2` destination replaces it. | Existing copy bodies initialize fresh destinations; no success overwrite state. |
| MATH-LA-44 | MISSING | Successful copy initialize over live `vector3` destination replaces it. | Same. |
| MATH-LA-45 | MISSING | Successful copy initialize over live `vector4` destination replaces it. | Same. |
| MATH-LA-46 | MISSING | Successful copy initialize over live `matrix2` destination replaces it. | Same. |
| MATH-LA-47 | MISSING | Successful copy initialize over live `matrix3` destination replaces it. | Same. |
| MATH-LA-48 | MISSING | Successful copy initialize over live `matrix4` destination replaces it. | Same. |
| MATH-LA-49 | MISSING | Successful copy initialize over live `quaternion` destination replaces it. | Same. |
| MATH-LA-50 | MISSING | Rvalue `initialize()` over live `vector2` destination succeeds and resets source. | Rvalue success examples use fresh destinations; direct `move()` success does not exercise this overload/state. |
| MATH-LA-51 | COVERED | Rvalue `initialize()` over live `vector3` destination succeeds and resets source payload while preserving source mutex/state. | `test_vector3_move_initialization_keeps_source_mutex` asserts exact destination values, zeroed source values, and source safety remains enabled. Successful moved-from source is not required to be destroyed. |
| MATH-LA-52 | MISSING | Rvalue `initialize()` over live `vector4` destination succeeds and resets source. | Same. |
| MATH-LA-53 | MISSING | Rvalue `initialize()` over live `matrix2` destination succeeds and resets source. | Same. |
| MATH-LA-54 | MISSING | Rvalue `initialize()` over live `matrix3` destination succeeds and resets source. | Same. |
| MATH-LA-55 | MISSING | Rvalue `initialize()` over live `matrix4` destination succeeds and resets source. | Same. |
| MATH-LA-56 | MISSING | Rvalue `initialize()` over live `quaternion` destination succeeds and resets source. | Same. |
| MATH-LA-57 | MISSING | Explicit `move()` into destroyed `vector2` destination transfers values. | `test_math_linear_algebra_lifecycle_destroyed_destination.cpp` exercises rvalue initialize, not explicit `move()`. |
| MATH-LA-58 | MISSING | Explicit `move()` into destroyed `vector3` destination transfers values. | Same. |
| MATH-LA-59 | MISSING | Explicit `move()` into destroyed `vector4` destination transfers values. | Same. |
| MATH-LA-60 | MISSING | Explicit `move()` into destroyed `matrix2` destination transfers values. | Same. |
| MATH-LA-61 | MISSING | Explicit `move()` into destroyed `matrix3` destination transfers values. | Same. |
| MATH-LA-62 | MISSING | Explicit `move()` into destroyed `matrix4` destination transfers values. | Same. |
| MATH-LA-63 | MISSING | Explicit `move()` into destroyed `quaternion` destination transfers values. | Same. |
| MATH-LA-64 | MISSING | Explicit `move()` from destroyed `vector2` source leaves destination destroyed. | Existing destroyed-source test covers copy only and checks no SIGABRT; no direct `move()`. |
| MATH-LA-65 | MISSING | Explicit `move()` from destroyed `vector3` source leaves destination destroyed. | Existing test exercises rvalue initialize, not direct `move()`. |
| MATH-LA-66 | MISSING | Explicit `move()` from destroyed `vector4` source leaves destination destroyed. | Existing test covers copy only. |
| MATH-LA-67 | MISSING | Explicit `move()` from destroyed `matrix2` source leaves destination destroyed. | Existing test exercises rvalue initialize, not direct `move()`. |
| MATH-LA-68 | MISSING | Explicit `move()` from destroyed `matrix3` source leaves destination destroyed. | Existing test covers copy only. |
| MATH-LA-69 | MISSING | Explicit `move()` from destroyed `matrix4` source leaves destination destroyed. | Existing test exercises rvalue initialize, not direct `move()`. |
| MATH-LA-70 | MISSING | Explicit `move()` from destroyed `quaternion` source leaves destination destroyed. | Existing test covers copy only. |
| MATH-LA-71 | MISSING | Rvalue initialize from destroyed `vector2` source asserts success and destroyed destination. | No rvalue source-state body; copy test only checks no abort. |
| MATH-LA-72 | MISSING | Rvalue initialize from destroyed `vector4` source asserts success and destroyed destination. | No rvalue source-state body; copy test only checks no abort. |
| MATH-LA-73 | MISSING | Rvalue initialize from destroyed `matrix3` source asserts success and destroyed destination. | No rvalue source-state body; copy test only checks no abort. |
| MATH-LA-74 | MISSING | Rvalue initialize from destroyed `quaternion` source asserts success and destroyed destination. | No rvalue source-state body; copy test only checks no abort. |
| MATH-LA-75 | MISSING | Copy initialize from destroyed `vector3` source asserts success and destroyed destination. | No copy source-state body; existing rvalue case only checks no abort. |
| MATH-LA-76 | MISSING | Copy initialize from destroyed `matrix2` source asserts success and destroyed destination. | No copy source-state body; existing rvalue case only checks no abort. |
| MATH-LA-77 | MISSING | Copy initialize from destroyed `matrix4` source asserts success and destroyed destination. | No copy source-state body; existing rvalue case only checks no abort. |
| MATH-LA-78 | STRENGTHEN | Assert return and destroyed destination after destroyed-source copy for `vector2`. | `test_vector2_initialize_copy_from_destroyed_source_succeeds` only asserts no SIGABRT; helper discards call result/state. |
| MATH-LA-79 | STRENGTHEN | Assert return and destroyed destination after destroyed-source copy for `vector4`. | `test_vector4_initialize_copy_from_destroyed_source_succeeds` only asserts no SIGABRT. |
| MATH-LA-80 | STRENGTHEN | Assert return and destroyed destination after destroyed-source copy for `matrix3`. | `test_matrix3_initialize_copy_from_destroyed_source_succeeds` only asserts no SIGABRT. |
| MATH-LA-81 | STRENGTHEN | Assert return and destroyed destination after destroyed-source copy for `quaternion`. | `test_quaternion_initialize_copy_from_destroyed_source_succeeds` only asserts no SIGABRT. |
| MATH-LA-82 | STRENGTHEN | Assert return and destroyed destination after destroyed-source rvalue init for `vector3`. | `test_vector3_initialize_move_from_destroyed_source_succeeds` only asserts no SIGABRT. |
| MATH-LA-83 | STRENGTHEN | Assert return and destroyed destination after destroyed-source rvalue init for `matrix2`. | `test_matrix2_initialize_move_from_destroyed_source_succeeds` only asserts no SIGABRT. |
| MATH-LA-84 | STRENGTHEN | Assert return and destroyed destination after destroyed-source rvalue init for `matrix4`. | `test_matrix4_initialize_move_from_destroyed_source_succeeds` only asserts no SIGABRT. |
| MATH-LA-85 | MISSING | `vector2::initialize(rvalue)` from a distinct uninitialized source aborts. | No rvalue-source death test; `initialize(vector2&&)` delegates to `move()` and must be tested as its own public entry point. |
| MATH-LA-86 | MISSING | `vector3::initialize(rvalue)` from a distinct uninitialized source aborts. | No matching body; source guard in `move()` precedes the state/alias fast paths. |
| MATH-LA-87 | MISSING | `vector4::initialize(rvalue)` from a distinct uninitialized source aborts. | No matching body; source guard in `move()` precedes the state/alias fast paths. |
| MATH-LA-88 | MISSING | `matrix2::initialize(rvalue)` from a distinct uninitialized source aborts. | No matching body; source guard in `move()` precedes the state/alias fast paths. |
| MATH-LA-89 | MISSING | `matrix3::initialize(rvalue)` from a distinct uninitialized source aborts. | No matching body; source guard in `move()` precedes the state/alias fast paths. |
| MATH-LA-90 | MISSING | `matrix4::initialize(rvalue)` from a distinct uninitialized source aborts. | No matching body; source guard in `move()` precedes the state/alias fast paths. |
| MATH-LA-91 | MISSING | `quaternion::initialize(rvalue)` from a distinct uninitialized source aborts. | No matching body; source guard in `move()` precedes the state/alias fast paths. |
| MATH-LA-92 | MISSING | `vector2::initialize(rvalue_self)` in uninitialized state aborts. | No body covers this public rvalue overload and alias/state pair; use a valid default-constructed owner held outside the Windows signal-jump callback. |
| MATH-LA-93 | MISSING | `vector3::initialize(rvalue_self)` in uninitialized state aborts. | No matching body; preserve the real object outside a callback containing only the method call. |
| MATH-LA-94 | MISSING | `vector4::initialize(rvalue_self)` in uninitialized state aborts. | No matching body; preserve the real object outside a callback containing only the method call. |
| MATH-LA-95 | MISSING | `matrix2::initialize(rvalue_self)` in uninitialized state aborts. | No matching body; preserve the real object outside a callback containing only the method call. |
| MATH-LA-96 | MISSING | `matrix3::initialize(rvalue_self)` in uninitialized state aborts. | No matching body; preserve the real object outside a callback containing only the method call. |
| MATH-LA-97 | MISSING | `matrix4::initialize(rvalue_self)` in uninitialized state aborts. | No matching body; preserve the real object outside a callback containing only the method call. |
| MATH-LA-98 | MISSING | `quaternion::initialize(rvalue_self)` in uninitialized state aborts. | Current explicit `move(self)` registration uses invalid raw storage; it does not cover this public rvalue overload. |
| MATH-LA-99 | MISSING | `vector2::initialize(self)` in uninitialized state aborts. | No self-copy uninitialized body; source-state validation precedes same-object return. |
| MATH-LA-100 | MISSING | `vector3::initialize(self)` in uninitialized state aborts. | No matching body; source-state validation precedes same-object return. |
| MATH-LA-101 | MISSING | `vector4::initialize(self)` in uninitialized state aborts. | No matching body; source-state validation precedes same-object return. |
| MATH-LA-102 | MISSING | `matrix2::initialize(self)` in uninitialized state aborts. | No matching body; source-state validation precedes same-object return. |
| MATH-LA-103 | MISSING | `matrix3::initialize(self)` in uninitialized state aborts. | No matching body; source-state validation precedes same-object return. |
| MATH-LA-104 | MISSING | `matrix4::initialize(self)` in uninitialized state aborts. | No matching body; source-state validation precedes same-object return. |
| MATH-LA-105 | MISSING | `quaternion::initialize(self)` in uninitialized state aborts. | No matching body; source-state validation precedes same-object return. |
| MATH-LA-106 | MISSING | `vector2::move(self)` in destroyed state returns success and preserves destroyed state. | No destroyed self-move body; `move()` checks self identity before committing source state. |
| MATH-LA-107 | MISSING | `vector3::move(self)` in destroyed state returns success and preserves destroyed state. | No matching body; lifecycle contract allows destroyed source and the self path leaves the same object unchanged. |
| MATH-LA-108 | MISSING | `vector4::move(self)` in destroyed state returns success and preserves destroyed state. | No matching body; distinct from explicit move from a destroyed other object. |
| MATH-LA-109 | MISSING | `matrix2::move(self)` in destroyed state returns success and preserves destroyed state. | No matching body; the explicit self path is a direct public behavior. |
| MATH-LA-110 | MISSING | `matrix3::move(self)` in destroyed state returns success and preserves destroyed state. | No matching body; the explicit self path is a direct public behavior. |
| MATH-LA-111 | MISSING | `matrix4::move(self)` in destroyed state returns success and preserves destroyed state. | No matching body; the explicit self path is a direct public behavior. |
| MATH-LA-112 | MISSING | `quaternion::move(self)` in destroyed state returns success and preserves destroyed state. | No matching body; the explicit self path is a direct public behavior. |
| MATH-LA-113 | MISSING | `vector2::initialize(rvalue_self)` in destroyed state returns success and preserves destroyed state. | No matching body for the public rvalue overload; source state is destroyed and implementation delegates to `move()`. |
| MATH-LA-114 | MISSING | `vector3::initialize(rvalue_self)` in destroyed state returns success and preserves destroyed state. | No matching body; public overload/state behavior remains independently assertable. |
| MATH-LA-115 | MISSING | `vector4::initialize(rvalue_self)` in destroyed state returns success and preserves destroyed state. | No matching body; public overload/state behavior remains independently assertable. |
| MATH-LA-116 | MISSING | `matrix2::initialize(rvalue_self)` in destroyed state returns success and preserves destroyed state. | No matching body; public overload/state behavior remains independently assertable. |
| MATH-LA-117 | MISSING | `matrix3::initialize(rvalue_self)` in destroyed state returns success and preserves destroyed state. | No matching body; public overload/state behavior remains independently assertable. |
| MATH-LA-118 | MISSING | `matrix4::initialize(rvalue_self)` in destroyed state returns success and preserves destroyed state. | No matching body; public overload/state behavior remains independently assertable. |
| MATH-LA-119 | MISSING | `quaternion::initialize(rvalue_self)` in destroyed state returns success and preserves destroyed state. | No matching body; public overload/state behavior remains independently assertable. |
| MATH-LA-120 | MISSING | `vector2::initialize(self)` in destroyed state returns success and preserves destroyed state. | No same-object copy body for this state; copy source is permitted and the self branch returns success without changing lifecycle state. |
| MATH-LA-121 | MISSING | `vector3::initialize(self)` in destroyed state returns success and preserves destroyed state. | No matching body; distinct from copy initialization from a destroyed other object. |
| MATH-LA-122 | MISSING | `vector4::initialize(self)` in destroyed state returns success and preserves destroyed state. | No matching body; distinct from copy initialization from a destroyed other object. |
| MATH-LA-123 | MISSING | `matrix2::initialize(self)` in destroyed state returns success and preserves destroyed state. | No matching body; distinct from copy initialization from a destroyed other object. |
| MATH-LA-124 | MISSING | `matrix3::initialize(self)` in destroyed state returns success and preserves destroyed state. | No matching body; distinct from copy initialization from a destroyed other object. |
| MATH-LA-125 | MISSING | `matrix4::initialize(self)` in destroyed state returns success and preserves destroyed state. | No matching body; distinct from copy initialization from a destroyed other object. |
| MATH-LA-126 | MISSING | `quaternion::initialize(self)` in destroyed state returns success and preserves destroyed state. | No matching body; distinct from copy initialization from a destroyed other object. |

**Per-type source reconciliation:** the shared `math_linear_algebra_constructors.cpp` defines `vector2` copy/move/rvalue initialize at 196/226/258; `vector3` at 340/371/405; `vector4` at 490/522/558; `matrix2` at 647/681/716; `matrix3` at 808/842/877; and `matrix4` at 980/1014/1049. `quaternion` has corresponding definitions in `math_linear_algebra_quaternion.cpp` at 162/214/250. For each type, source validates an uninitialized source before the self-identity fast path; destroyed source is accepted and leaves a distinct destination destroyed; rvalue initialize delegates to explicit move. Same-object copy, explicit move, and rvalue initialize have separate public entry points and no matching state-specific bodies for the newly listed self/state pairs.

**Cross-prefix body audit:** `test_math_linear_algebra.cpp` adds the successful vector3 rvalue overwrite and matrix4 copy/move lock-failure cases; the full `test_math_linear_algebra_lifecycle_*.cpp` and allocation-failure suites were checked. No other test prefix contains a missing LA lifecycle transition. `test_math_linear_algebra_lifecycle_methods_complete.cpp` covers default init and successful move-init/explicit-move fresh/live paths; `test_math_linear_algebra_lifecycle_per_class.cpp` covers double initialize abort and copy from uninitialized source abort for all seven; `test_math_linear_algebra_lifecycle_self_move.cpp` covers initialized explicit `move(self)` for all seven; `test_math_linear_algebra_lifecycle_destroyed_destination.cpp` separately covers copy and rvalue-move initialization into destroyed destinations for all seven; `test_math_linear_algebra_lifecycle_state_matrix.cpp` covers no-abort destroyed-source paths but does not assert return/state; `test_math_linear_algebra_lifecycle_additional.cpp` has the sole vector2 repeated destroy and matrix3 fresh destroy examples.

## Deterministic failure sites for dual and spline

| Owner / case | Source failure branch | Exact deterministic seam | Existing assertion / disposition |
|---|---|---|---|
| Dual `initialize()` / `initialize(value, derivative)` | Primitive field reset/value assignment; no allocation or fallible sub-object setup. | No failure seam needed. | Do not invent a CMA-init failure test. Repeated initialize is an abort contract, not an allocation failure. |
| Dual `initialize(const&)` | Source recursive-mutex lock can fail after destination setup; branch destroys destination and returns lock error. | `pt_recursive_mutex_lock_override_error_code`; source first enables thread safety. | No copy lock-failure test; MATH-DL-F1. |
| Dual explicit `move()` | Source recursive-mutex lock failure leaves destination destroyed and source values/mutex intact. | Same lock override. | Covered exactly by `test_math_dual_number_move_lock_failure_leaves_source_intact`; it checks return, destination state, both source components and safety flag. |
| Dual `enable_thread_safety()` outer allocation | Allocation of the `pt_recursive_mutex` wrapper through `new(std::nothrow)` fails. | `operator new(size, std::nothrow)` in `Modules/CMA/cma_global_overloads.cpp` calls `cma_malloc`; linked by `mk/modules/CMA.mk`. | Add independent CMA failure case: capture `FT_ERR_NO_MEMORY` before getters, restore failure control before assertions, assert still initialized, `_mutex == nullptr`, false safety, live CMA slots return to baseline, then retry enable successfully and clean up before controller end. |
| Dual `enable_thread_safety()` inner allocation | The recursive mutex backing `std::mutex` allocation fails after wrapper allocation succeeds. | `pthread_recursive_mutex.cpp` has the one-shot test hook `pt_recursive_mutex_fail_native_allocation_for_test`, consumed immediately before `std::malloc`. | Add independent inner-allocation case; assert captured no-memory status, owner still initialized, no published mutex/false safety, live CMA slot baseline restored after wrapper cleanup, hook consumed/reset, then retry successfully. |
| Spline `enable_thread_safety()` outer allocation | Allocation of the `pt_recursive_mutex` wrapper through `new(std::nothrow)` fails. | `operator new(size, std::nothrow)` in `Modules/CMA/cma_global_overloads.cpp` calls `cma_malloc`; linked by `mk/modules/CMA.mk`. | Add independent CMA failure case: capture status before getters, restore failure control before assertions, assert initialized state/no published mutex/false safety, live CMA slots baseline, then retry successfully and clean up before controller end. |
| Spline `enable_thread_safety()` inner allocation | Recursive mutex backing `std::mutex` allocation fails after wrapper allocation succeeds. | `pthread_recursive_mutex.cpp` test hook `pt_recursive_mutex_fail_native_allocation_for_test` is consumed before `std::malloc`. | Add independent inner-allocation case; assert captured no-memory status, initialized state/no mutex/false safety, CMA live slots baseline restored, hook consumed/reset, then successful retry before controller end. |
| Spline `initialize(const&)` lock | Source outer recursive mutex lock can fail before member copy. | `pt_recursive_mutex_lock_override_error_code`; call `source.enable_thread_safety()` first. | No matching test; MATH-CS-F1. |
| Spline `initialize(const&)` vector copy | Copy of populated member vectors can fail during `ft_vector::copy_from`, followed by spline destination cleanup. | `cma_set_alloc_limit` with source data larger than vector small-buffer storage. | Existing `test_math_cubic_spline_guarded_move_failure_keeps_source_storage` exercises the copy mechanism through explicit move, not copy initialize. Copy branch remains MATH-CS-F3. |
| Spline explicit `move()` lock | Source outer recursive mutex lock can fail before vector transfer/copy. | `pt_recursive_mutex_lock_override_error_code`; enable spline-level source safety, not only member-vector safety. | No matching test; MATH-CS-F2. |
| Spline explicit `move()` vector copy | Thread-safe member vector prevents storage transfer; copy may fail and destination is destroyed while source retains values. | `cma_set_alloc_limit`. | Covered by `test_math_cubic_spline_guarded_move_failure_keeps_source_storage`, with destination destroyed and source size/value/safety checked. |
| Dual divide/log/exp operation errors | Invalid values or arithmetic results record `_operation_error`; they are not object initialization failures. | No lifecycle injection seam applies. | `test_math_dual_number_proxy_chain_propagates_error`, `test_math_dual_number_quotient_handles_extreme_derivative_scales`, and `test_math_dual_number_move_and_thread_safety_preserve_math_errors` cover representative value/error behavior. Keep separate from lifecycle cause counts. |

## Counts, corrections, unresolved scope

- `ft_dual_number`: 22 MISSING, 2 COVERED.
- `ft_cubic_spline`: 23 MISSING, 2 COVERED.
- Seven linear algebra owners: 115 MISSING, 1 COVERED, 9 STRENGTHEN, 1 FIXTURE REPAIR.
- **Local total: 160 MISSING, 11 STRENGTHEN, 5 COVERED, 1 FIXTURE REPAIR.** Every MISSING row names one owner, public entry point/overload, and state. The 45 dual/spline MISSING cases were admitted previously; the 115 LA MISSING cases are now reconciled for parent intake. This pass did not edit the global tracker.
- Strengthen-existing rows comprise 9 LA assertion improvements (LA-05, LA-08, LA-78–84) and 2 dual/spline post-destroy state checks. LA-42 is a fixture repair, not an outcome-strengthen registration. The 21 signal-test replay repairs are separate fixture work.
- Historical MATH-01/MATH-03 (dual/spline repeated destroy) are COVERED, not MISSING. Historical MATH-05 is repeated destroy, split across the seven linear algebra owners: vector2 has an existing no-abort case to strengthen; the other six repeated-destroy cases remain MISSING. The matrix3 fresh-destroy strengthen row is a separate lifecycle behavior.
- Historical grouped MATH-05 maps to the seven exact repeat-destroy sites: vector2 is STRENGTHEN because its existing body only asserts no SIGABRT and the helper discards both returns and state; the other six repeated-destroy sites remain MISSING. These cases are already present in the LA inventory and are not subtracted from the local candidate count. Historical grouped MATH-06 maps to seven destroyed and seven uninitialized explicit `move(self)` states; six uninitialized self cases and all seven destroyed self cases are MISSING, while quaternion uninitialized self retains its existing raw-storage fixture repair and is not a new registration. MATH-05/06's old PROVISIONAL labels do not imply any subtraction from this row count: each status is resolved above, and all newly admitted behavior cases remain explicit rows.
- Historical MATH-02/MATH-04 (dual/spline initialized self-move) are confirmed MISSING by the lifecycle contract and source self branch.
- Destroyed-source linear algebra tests only assert no abort: call results are discarded and state is not checked. Their 7 behaviors are STRENGTHEN; complementary absent overloads/direct methods remain separately listed. Fresh `matrix3::destroy()` and repeated `vector2::destroy()` bodies also discard return values, so those are STRENGTHEN, not COVERED.
- Thread-safety copy/move preservation policy is unresolved and excluded; current docs do not state whether copy should reproduce mutex enablement. Thread-safety enable has two separate deterministic failure targets per owner: outer wrapper allocation via CMA-linked nothrow `new`, and inner native storage via the one-shot test hook.
- Windows replayability remains a separate fixture question for abort tests that construct nontrivial local owners inside `test_expect_sigabrt_signal` callbacks: the Windows implementation uses `siglongjmp`, which skips those destructors. Do not treat those rows as new missing behaviors pending a process-isolation fixture; the raw quaternion case specifically needs fixture repair of its existing registration.
- Exact Windows replay set: seven initialize-twice tests in `test_math_linear_algebra_lifecycle_abort.cpp`, seven uninitialized-source copy tests in `test_math_linear_algebra_lifecycle_per_class.cpp`, and seven destroyed-runtime guard tests in `test_math_linear_algebra_lifecycle_state_matrix.cpp`. Keep genuine owner objects in the outer `FT_TEST` scope, set callback target pointers to those owners, and make each signal callback a trivial method call with no local nontrivial objects; this lets `siglongjmp` return without skipping a destructor in the callback frame. These 21 repairs are separate from API behavior counts. For quaternion, replace raw storage with a default-constructed lifecycle-uninitialized object; that is the separate LA-42 fixture repair.
- The seven destroyed-source success registrations must replace “no SIGABRT” checks with direct calls and assertions for return code and destination state; initialize source/destination objects in the `FT_TEST` body, destroy source before the call, and avoid signal-jump wrappers entirely. This is the existing 7-case STRENGTHEN set (LA-78–84), not 7 new behaviors.
- Successful moved-from states follow reset-payload semantics where the current source/tests show that behavior: dual source remains initialized with zeroed value/derivative; spline source remains initialized with reset member storage; LA owner sources remain initialized with zero or identity payload. `AGENTS.md` does not require successful moved-from objects to become destroyed. Destroyed-source propagation is a separate allowed source state and must leave the destination destroyed.
- Separate next-batch spline failure candidates are intentionally outside this count: fail later member-vector reserves in `initialize(const&)` by populating all five source vectors and scheduling the CMA controller after the first `N` successful heap reserves; for `move()` copy fallback, enable at least one source member mutex before scheduling failures to force copying rather than storage transfer. The currently counted CS-F3 isolates only the first `_x_values` reserve; existing move failure coverage also targets the first populated member.
- This sheet does not enumerate every destroyed-state accessor/operation abort, value-constructor abort path, destructor invocation timing, or partial member-vector initialization allocation site. Those require a separate explicit intake scope. The quaternion raw-storage self-move death test is not reliable because it invokes a member on storage without constructing the object; use a valid default-constructed owner for this lifecycle state, not raw storage.
