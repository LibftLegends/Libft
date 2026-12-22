# Thread and pool argument-state reconciliation

Static audit of the public `ft_thread` and `ft_thread_pool` APIs against `thread.hpp`, `thread_pool.hpp`, their implementations, current test bodies and existing Threading missing-case ledgers. This slice is limited to object/callable arguments whose lifecycle or ownership state may affect thread and pool operations. No source, tests, builds or rollups were changed.

## `ft_thread` arguments

`ft_thread` is constructor-managed: it has no public `initialize()` or `destroy()` and no U/I/D lifecycle state. Its callable constructor accepts a callable and copied value arguments; there is no lifecycle-state contract on those argument values. Its move constructor and move assignment accept `ft_thread&&`, whose relevant observable dimension is joinability and ownership of the start payload / optional safety mutex.

The direct `ft_thread` test file currently has **3 registered tests** (`test_ft_thread_enable_thread_safety_allocates_mutex`, `test_ft_thread_lock_cycle_resets_errno`, and `test_ft_thread_join_respects_thread_safety`). The lifecycle inventory [thread_owner_barrier_cancel.md](thread_owner_barrier_cancel.md) already distinguishes live and idle/unjoinable move-constructor sources (TCO-L03/L04), live-source move assignment over a live destination or previously joined destination (TCO-L05/L06), self-move, lock failures, capture cleanup, and safety-mutex ownership (TCO-L07, L15–L19, and L20–L24). Those are ownership states, not U/I/D lifecycle states; no additional U/D argument case applies to this class, and no new registration is proposed.

The older [threading_core.md](threading_core.md) is explicitly superseded for `ft_thread`; do not add its draft rows on top of the TCO inventory. The low-level `pt_thread_*` tests exercise native handles and are not wrapper argument-state coverage.

## `ft_thread_pool::move(other)` argument states

`ft_thread_pool` is lifecycle-managed, and `move(ft_thread_pool &other)` inspects the source object's lifecycle state before transfer. The verified source-argument matrix is already represented in [thread_pool_lifecycle.md](thread_pool_lifecycle.md):

| Source argument `other` state | Existing body / ledger finding | New row |
| --- | --- | ---: |
| U (constructed, not initialized) | No direct body invokes this state. TP-G15 already specifies the source lifecycle abort and destination-preservation assertion. | 0 |
| I (initialized) | `test_thread_pool_move_constructor_preserves_execution` calls `move(source_pool)` on an initialized source and verifies destination execution. It does not assert source reinitialization; TP-G06 already tracks that separate post-move source-state assertion. | 0 |
| D (explicitly destroyed while object lifetime remains active) | No direct body invokes this state. TP-G09 already specifies the destroyed-source branch and destination/source postconditions. | 0 |

Thus **all 3 source argument states have existing findings**: I has current body evidence; U and D are already counted MISSING in the pool ledger. This review adds **0 new cases** and does not change the existing 42 pool test-change count (41 MISSING plus 1 strengthen), four separate contract mismatches, two provisional cancellation-overload cases, or reused TH-C01/TH-G03 resource cases.

`ft_thread_pool` constructor arguments are numeric configuration values, `submit` takes a callable and optional `ft_cancellation_token`, and `move` is its only public method taking another `ft_thread_pool`. The cancellation token's valid/default/cancelled ownership cases are already assigned to [threading_cancellation.md](threading_cancellation.md); no token U/D state is re-added here. Pool receiver states, including initialized-destination replacement (TP-G08), remain in the existing pool lifecycle ledger and are not source-argument states.

## Test-body counts

- Direct `ft_thread` bodies: **3** in `test_pthread_thread_thread_safety.cpp`; no direct wrapper move body exists today. The specific move-source cases remain TCO inventory, not covered registrations.
- Direct `ft_thread_pool` bodies: **9** across `test_thread_pool.cpp` and `test_template_thread_pool_thread_safety.cpp`; exactly one currently asserts `move()` with an initialized source.
- New accepted rows: **0**. Existing TCO and TP findings cover the applicable argument-state gaps; no lifecycle U/D distinction exists for `ft_thread` itself.

