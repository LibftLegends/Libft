# Logger lifecycle arguments and ownership follow-up

[Logger transitions draft registrations](logger_transition_drafts.md) are awaiting compilation and execution. The original audit follows.

Static Windows review of `ft_logger` and `ft_log_context_guard` lifecycle arguments, owner transitions, and thread-safety ownership. Source review covered `Libft/AGENTS.md`, `logger.hpp`, `logger.cpp`, `logger_log_context_guard.cpp`, and the registered logger test bodies. No source, test, build, or rollup files were changed; no tests or builds were run.

The logger-prefixed test set contains **87 registered `FT_TEST` bodies across 9 files**. LOG-A01 resolves the earlier uncounted LOG-L06. LOG-A02 describes the already accepted LOG-L07. The other eight rows are incremental to the accepted slice.

## Lifecycle cases

Each physical row is one independently registered test case. Destroyed-source copy/move propagation is retained as the documented expected lifecycle behavior. For `ft_logger`, this means propagating the destroyed state; it does not claim `_last_error` propagation because `ft_logger` stores an instance `_error_code` and does not expose `_last_error` behavior.

| ID | Class and entry point | One-test assertion | Evidence and coverage boundary |
|---|---|---|---|
| LOG-A01 | `ft_logger::initialize(const ft_logger&)`, destroyed source | Destroy a source, copy-initialize a distinct destination from it, and assert success plus destroyed destination state. | `logger.cpp` explicitly permits a destroyed source and copies its state. No `ft_logger` test body exercises this source state; existing copy coverage uses a live source. |
| LOG-A02 | `ft_logger::initialize(ft_logger&&)`, destroyed source | Destroy a source, rvalue-initialize a distinct destination, and assert success and destroyed-state propagation to both objects. | The overload accepts destroyed state and writes it to the destination; no matching body. Existing move tests transfer live sources. |
| LOG-A03 | `ft_logger::move(ft_logger&)`, destroyed source | Destroy a source, call the explicit `move` entry point into a distinct destination, and assert success and destroyed-state propagation. | `move()` forwards to the rvalue overload. Existing `move` tests use live sources; retain a separate registration for this public entry point, consistent with LOG-L03b. |
| LOG-A04 | Live `ft_logger` move owner transition | Move a thread-safe live source; assert the destination owns the mutex, the source no longer reports thread-safe, and the moved-from source can be initialized and enable safety again. | Existing move bodies verify destination safety/global transfer, but do not assert source mutex detachment or source reuse. Source code transfers `_mutex` and clears it on the source. |
| LOG-A05 | `ft_log_context_guard::initialize(const ft_log_context_guard&)`, destroyed source | Destroy a source guard, copy-initialize a distinct destination, and assert success with destination destroyed and inactive. | Source implementation copies `_initialised_state`; current guard copy coverage uses a live source. |
| LOG-A06 | `ft_log_context_guard::initialize(ft_log_context_guard&&)`, destroyed source | Destroy a source guard, rvalue-initialize a distinct destination, and assert success with both objects destroyed and inactive. | Source implementation propagates destroyed state and leaves the moved-from object destroyed; current guard move coverage uses a live source. |
| LOG-A07 | `ft_log_context_guard::move(ft_log_context_guard&)`, destroyed source | Destroy a source guard, call explicit `move` into a distinct destination, and assert the documented destroyed-state result. | `move()` forwards to the rvalue overload. Existing explicit guard `move` coverage uses a live source. |
| LOG-A08 | Guard copy into an active destination | Give source and destination different active field groups; copy-initialize destination from source; verify the destination's prior group is retired and the copied group remains until its last owner is destroyed. | Existing copy coverage targets a fresh destination. The source retains the shared copied group while destination replacement must release its prior owner. |
| LOG-A09 | Guard move into an active destination | Give source and destination different active groups; move source into destination; verify the old destination group retires, source becomes inactive, and destination retains the transferred group. | Existing move coverage targets a fresh destination. Implementation destroys the destination before transferring `_group`; no body asserts replacement of an already active destination. |
| LOG-A10 | Guard field-array initialization with null pointer and zero count | On an active guard, call `initialize(ft_nullptr, 0U)`; assert success and that the previous group is released and the guard becomes inactive. | Existing body checks null with a positive count and then retries with a valid field. The `field_count == 0U` branch accepts a null array and replaces the old group, which is not asserted. |

**Incremental total: nine lifecycle cases.** LOG-A02 is baseline evidence.

## Provisional incremental cases

**Provisional incremental total: 0 cases.** No additional failure-injection row was promoted in this bounded pass. Existing provisional failure-site candidates remain tracked separately in `logger.md`. Concurrent direct `ft_logger` operations racing with lifecycle calls are excluded because `Modules/Logger/README.md` explicitly requires callers to synchronize those operations.

## Count treatment

- The 10 rows above each represent one unique proposed registration. LOG-A02 is already counted, while LOG-A01 and LOG-A03–10 add nine lifecycle registrations.
- Existing LOG-L06/LOG-L07 destroyed-source `ft_logger` cases remain valid and are preserved here as LOG-A01/LOG-A02 detail; LOG-A03 separately covers the explicit `move` entry point.
- These 10 rows are not a replacement for the existing checklist's accepted-slice or provisional totals. Do not silently add them to another rollup without reconciling overlap by behavior and registration.
- No assertion about a `ft_logger` destroyed-source `_last_error` value is included. The class uses `_error_code`, while the AGENTS source-diagnostic propagation clause is for classes that expose `_last_error`; the documented destroyed-state propagation remains the expected contract.
