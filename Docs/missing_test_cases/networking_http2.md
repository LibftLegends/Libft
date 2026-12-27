# Networking HTTP/2 lifecycle case ledger

[Networking HTTP/2 owner lifecycle draft registrations](networking_h2_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking HTTP/2 operation guards draft registrations](networking_h2_ops_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: `http2_header_field`, `http2_frame`, `http2_settings_state`, and `http2_stream_manager` declared in `Libft/Modules/Networking/http2_client.hpp` and implemented in 
etworking_http2_client.cpp`. Audited Windows native production contracts and actual FT_TEST bodies, including API-prefixed tests (`test_api_request.cpp`, `test_api_http2_streaming.cpp`). `Libft/AGENTS.md` lifecycle rules apply. This is a count-only ledger; no source/test/build edits or runs.

## Counting and contract rules

One row is one public method + one independently assertable lifecycle state/result. Initialize overloads and the named `move()` helper are separate public entry points. Source states (uninitialized/destroyed/initialized) and destination states (uninitialized/destroyed/initialized) are separate where production has a distinct branch. A `COVERED` row requires an FT_TEST body that asserts the lifecycle result/state, not merely successful HTTP/2 operation. `MISSING` means a stable production contract exists and the corresponding test body is absent. `PROVISIONAL` means the exact case or deterministic failure assertion needs further contract/seam confirmation.

Per authoritative AGENTS contract: `initialize()` on an initialized object aborts; copy/move initialize from uninitialized source aborts; destroyed source propagation is permitted and leaves destination destroyed; self-copy/self-move is success/no-op; initialized destination is destroyed before replacement; destroy is no-abort and no-op-success for uninitialized/destroyed states. Error queries abort only in uninitialized state and are valid in destroyed state. Operations guarded through `errno_abort_if_uninitialised_or_destroyed` abort in both uninitialized and destroyed state. Production source confirms those rules for these classes, except where an implementation failure detail is marked provisional below.

## `http2_header_field`

Public lifecycle surface: `initialize()`, `initialize(const&)`, `initialize(&&)`, `move()`, `destroy()`, `enable_thread_safety()`, `disable_thread_safety()`, `is_thread_safe()`. No instance `get_error` API.

| ID | Method/state behavior | Evidence/status |
|---|---|---|
| `NET-H2-HF-01` | `initialize()` from uninitialized succeeds | COVERED by `test_http2_header_field_move_transfers_storage`, which asserts successful initialization before move/reuse. |
| `NET-H2-HF-02` | `initialize()` from destroyed succeeds/reinitializes | COVERED by `test_http2_header_compression_roundtrip` (`test_api_request.cpp:2315`): `append_header` explicitly destroys `field_entry`, then calls `initialize()` again for the next field and asserts success. |
| `NET-H2-HF-03` | `initialize()` from initialized aborts | MISSING. Explicit `errno_abort_lifecycle`; no duplicate-init FT_TEST. |
| `NET-H2-HF-04` | `initialize(const&)` self-copy | MISSING. Source returns success before state checks; no assertion. |
| `NET-H2-HF-05` | `initialize(const&)` with uninitialized source aborts | MISSING. Source guard explicit; no assertion. |
| `NET-H2-HF-06` | `initialize(const&)` from destroyed source propagates destroyed destination | MISSING. No assertion. |
| `NET-H2-HF-07` | `initialize(const&)` from initialized source into uninitialized destination copies fields | COVERED indirectly by `test_http2_header_compression_roundtrip` (`test_api_request.cpp:2315`): `headers.push_back(field_entry)` takes the lvalue overload; `ft_vector` uses default construction + `initialize(const&)` for lifecycle elements. The body then destroys/reuses the source and compares stored names/values. |
| `NET-H2-HF-08` | `initialize(const&)` from initialized source into destroyed destination | MISSING. Distinct destination-state transition; no assertion. |
| `NET-H2-HF-09` | `initialize(const&)` replaces initialized destination | MISSING. Production calls destination destroy first; no live-destination test. |
| `NET-H2-HF-10` | `initialize(&&)` self source | MISSING. No direct rvalue self-init body. |
| `NET-H2-HF-11` | `initialize(&&)` with uninitialized source aborts | MISSING. Explicit guard; no assertion. |
| `NET-H2-HF-12` | `initialize(&&)` from destroyed source propagates destroyed state | MISSING. No assertion. |
| `NET-H2-HF-13` | `initialize(&&)` transfers initialized source into uninitialized destination and leaves source destroyed | MISSING. The existing named `move()` test exercises the helper, not the rvalue overload. |
| `NET-H2-HF-14` | `initialize(&&)` transfers into destroyed destination | MISSING. No assertion. |
| `NET-H2-HF-15` | `initialize(&&)` replaces initialized destination | MISSING. No assertion. |
| `NET-H2-HF-16` | `move(self)` no-op | COVERED by `test_http2_header_field_move_transfers_storage`, which calls `source.move(source)` and checks successful later transfer. |
| `NET-H2-HF-17` | `move()` distinct initialized source -> uninitialized destination; source destroyed and storage transferred | COVERED by `test_http2_header_field_move_transfers_storage`, which asserts source state and pointer-stable transferred values. |
| `NET-H2-HF-18` | `move()` from uninitialized source aborts | MISSING. Same contract as rvalue overload, separate method entry point. |
| `NET-H2-HF-19` | `move()` from destroyed source propagates destroyed state | MISSING. No assertion. |
| `NET-H2-HF-20` | `move()` into destroyed destination | MISSING. No assertion. |
| `NET-H2-HF-21` | `move()` replaces initialized destination | MISSING. No assertion. |
| `NET-H2-HF-22` | `destroy()` from uninitialized returns success | MISSING. No direct body. |
| `NET-H2-HF-23` | `destroy()` from destroyed returns success | MISSING. No repeat-destroy body. |
| `NET-H2-HF-24` | `destroy()` returns success, releases name/value storage, and leaves destroyed state | STRENGTHEN. `test_http2_header_compression_roundtrip` asserts direct destroy success and successful same-object reinitialization, but does not inspect the released storage or destroyed state immediately after destroy. Add those postconditions to this existing behavior case; do not register a duplicate missing case.
| `NET-H2-HF-25` | `enable_thread_safety()` while uninitialized aborts | MISSING. Explicit guarded method; no death test. |
| `NET-H2-HF-26` | `enable_thread_safety()` while destroyed aborts | MISSING. Explicit guarded method; no death test. |
| `NET-H2-HF-27` | `enable_thread_safety()` on initialized object returns success | COVERED by `test_http2_header_field_move_transfers_storage`, which asserts the call succeeds. The `is_thread_safe()` query state remains a distinct case. |
| `NET-H2-HF-28` | repeated enable remains enabled/success | MISSING. No state-query/idempotence assertion. |
| `NET-H2-HF-29` | `disable_thread_safety()` while uninitialized aborts | MISSING. |
| `NET-H2-HF-30` | `disable_thread_safety()` while destroyed aborts | MISSING. |
| `NET-H2-HF-31` | disable from enabled initialized state clears mutex | MISSING. |
| `NET-H2-HF-32` | disable when already disabled returns success | MISSING. |
| `NET-H2-HF-33` | `is_thread_safe()` reports false on default/uninitialized object | MISSING. Getter itself has no lifecycle abort guard; a baseline-state assertion is not found. |
| `NET-H2-HF-34` | `is_thread_safe()` reports false after destroy | MISSING. No destroy/query assertion. |
| `NET-H2-HF-35` | `is_thread_safe()` reports true after successful enable | MISSING. Existing body enables the source then transfers, but never asserts the getter on that enabled object. |

## `http2_frame`

| ID | Method/state behavior | Evidence/status |
|---|---|---|
| `NET-H2-FR-01` | `initialize()` from uninitialized succeeds | COVERED across frame codec and lifecycle tests. |
| `NET-H2-FR-02` | `initialize()` after destroy succeeds | MISSING. No same-frame destroy/reinitialize test. |
| `NET-H2-FR-03` | duplicate `initialize()` aborts | MISSING. Explicit abort guard; no direct duplicate-init body. |
| `NET-H2-FR-04` | copy-init self source | MISSING. |
| `NET-H2-FR-05` | copy-init from uninitialized source aborts | MISSING. |
| `NET-H2-FR-06` | copy-init from destroyed source propagates destroyed destination and `_last_error` | COVERED by `test_http2_frame_destroyed_source_propagates_copy_state`. |
| `NET-H2-FR-07` | copy-init from initialized source to uninitialized destination copies scalar/payload/thread-safety/error state | COVERED by `test_http2_frame_copy_move_preserve_state`. |
| `NET-H2-FR-08` | copy-init from initialized source to destroyed destination | MISSING. |
| `NET-H2-FR-09` | copy-init replaces initialized destination | MISSING. |
| `NET-H2-FR-10` | rvalue-init self source is a no-op | MISMATCH. AGENTS requires self-init success/no-op, but implementation falls through copy-init then destroys the aliased source. A test can document the required behavior but current source will fail it. |
| `NET-H2-FR-11` | rvalue-init from uninitialized source aborts | MISSING. |
| `NET-H2-FR-12` | rvalue-init from destroyed source propagates destroyed destination | MISSING; the covered destroyed-source case calls the const-reference overload. |
| `NET-H2-FR-13` | rvalue-init from initialized source to uninitialized destination transfers state and destroys source | COVERED by `test_http2_frame_copy_move_preserve_state`. |
| `NET-H2-FR-14` | rvalue-init into destroyed destination | MISSING. |
| `NET-H2-FR-15` | rvalue-init replaces initialized destination | MISSING. |
| `NET-H2-FR-16` | `move(self)` preserves initialized state | MISMATCH. The helper delegates to the rvalue overload and therefore destroys the aliased frame, contrary to AGENTS self-move no-op. |
| `NET-H2-FR-17` | `move()` from initialized source to uninitialized destination | MISSING. Existing transfer invokes rvalue `initialize`, not `move()`. |
| `NET-H2-FR-18` | `move()` from uninitialized source aborts | MISSING. |
| `NET-H2-FR-19` | `move()` from destroyed source propagates destroyed destination | MISSING. |
| `NET-H2-FR-20` | `move()` into destroyed destination | MISSING. |
| `NET-H2-FR-21` | `move()` replaces initialized destination | MISSING. |
| `NET-H2-FR-22` | `destroy()` uninitialized no-op success | MISSING. |
| `NET-H2-FR-23` | `destroy()` destroyed no-op success | MISSING. |
| `NET-H2-FR-24` | `destroy()` initialized returns success | COVERED by `test_http2_frame_error_queries_follow_lifecycle_contract`. This does not directly assert every reset field/state. |
| `NET-H2-FR-25` | `enable_thread_safety()` uninitialized abort | MISSING. |
| `NET-H2-FR-26` | enable on destroyed abort | MISSING. |
| `NET-H2-FR-27` | `enable_thread_safety()` on initialized object returns success | COVERED by frame codec and settings tests, which assert the returned success. |
| `NET-H2-FR-28` | repeated enable is idempotent and remains enabled | MISSING. |
| `NET-H2-FR-29` | `disable_thread_safety()` uninitialized abort | MISSING. |
| `NET-H2-FR-30` | disable on destroyed abort | MISSING. |
| `NET-H2-FR-31` | disable enabled initialized state and query disabled | MISSING. |
| `NET-H2-FR-32` | disable already-disabled initialized state | MISSING. |
| `NET-H2-FR-33` | `is_thread_safe()` on uninitialized object reports false | MISSING. |
| `NET-H2-FR-34` | `is_thread_safe()` on destroyed object reports false | MISSING. |
| `NET-H2-FR-39` | `is_thread_safe()` reports true after successful enable | COVERED by `test_http2_frame_copy_move_preserve_state` for copied/moved enabled frames. |
| `NET-H2-FR-40` | `is_thread_safe()` reports false on initialized object with no mutex | MISSING. No direct false-query assertion before enable. |
| `NET-H2-FR-35` | `get_error()` uninitialized aborts | COVERED by `test_http2_frame_error_queries_follow_lifecycle_contract`. |
| `NET-H2-FR-36` | `get_error_str()` uninitialized aborts | COVERED by same body. |
| `NET-H2-FR-37` | error queries while initialized report `_last_error` | COVERED by same body after `set_type`. |
| `NET-H2-FR-38` | error queries in destroyed state remain valid and report `_last_error` | COVERED by same body after destroy. |
| `NET-H2-FR-41` | `destroy()` marks frame destroyed and resets payload/type/flags/stream identifier | STRENGTHEN of `NET-H2-FR-24`. The current body checks destroy success and error query, but does not assert these reset values/state. Extend the existing destroy behavior assertion; do not add a separate case. |

## `http2_stream_manager`

| ID | Method/state behavior | Evidence/status |
|---|---|---|
| `NET-H2-SM-01` | `initialize()` from uninitialized succeeds | COVERED by direct manager lifecycle/functional FT_TEST setup. |
| `NET-H2-SM-02` | initialize from destroyed state succeeds with clean reusable state | COVERED by `test_http2_stream_manager_move_needs_no_allocation_and_preserves_state`: it asserts move leaves source destroyed, then calls source.initialize(), opens a new stream, and asserts its default window. |
| `NET-H2-SM-03` | duplicate initialize aborts | MISSING. |
| `NET-H2-SM-04` | copy-init self source | MISSING. |
| `NET-H2-SM-05` | copy-init from uninitialized source aborts | MISSING. |
| `NET-H2-SM-06` | copy-init from destroyed source propagates destroyed state and error | COVERED by `test_http2_stream_manager_destroyed_source_propagates_copy_state`. |
| `NET-H2-SM-07` | copy-init initialized source into uninitialized destination, preserving streams/windows/error | COVERED by `test_http2_stream_manager_copy_preserve_stream_state`, which asserts successful copy, initialized destination, error state, and copied payload. |
| `NET-H2-SM-44` | copy-init keeps source and destination stream payloads independently mutable | MISSING. The copy body verifies copied content, but never changes one side and proves the other side is unchanged. `ft_map::copy_from` copies entries and falls back to mapped `http2_stream_state` value assignment (including its `ft_string` member); FT_TEST does not assert read/write non-aliasing. |
| `NET-H2-SM-08` | copy-init initialized source into destroyed destination | MISSING. |
| `NET-H2-SM-09` | copy-init replaces initialized destination | MISSING. |
| `NET-H2-SM-10` | rvalue-init self source | MISSING. |
| `NET-H2-SM-11` | rvalue-init uninitialized source aborts | MISSING. |
| `NET-H2-SM-12` | rvalue-init destroyed source propagates destroyed state | MISSING. |
| `NET-H2-SM-13` | rvalue-init initialized source to uninitialized destination, transfers state and destroys source | COVERED by `test_http2_stream_manager_move_preserve_stream_state`. |
| `NET-H2-SM-14` | rvalue-init into destroyed destination | MISSING. |
| `NET-H2-SM-15` | rvalue-init replaces initialized destination | MISSING. |
| `NET-H2-SM-16` | `move(self)` no-op preserves state | COVERED by `test_http2_stream_manager_move_needs_no_allocation_and_preserves_state`, which calls `destination.move(destination)` and checks retained windows/data afterward. |
| `NET-H2-SM-17` | named `move()` initialized source to uninitialized destination | COVERED by `test_http2_stream_manager_move_needs_no_allocation_and_preserves_state` (separate body in `test_http2_stream_append.cpp`). |
| `NET-H2-SM-18` | named `move()` uninitialized source aborts | MISSING. |
| `NET-H2-SM-19` | named `move()` destroyed source propagates destroyed destination | MISSING. |
| `NET-H2-SM-20` | named `move()` into destroyed destination | MISSING. |
| `NET-H2-SM-21` | named `move()` replaces initialized destination | MISSING. |
| `NET-H2-SM-22` | destroy uninitialized no-op success | MISSING. |
| `NET-H2-SM-23` | destroy destroyed no-op success | MISSING. |
| `NET-H2-SM-24` | initialized `destroy()` returns success, clears the map, restores window defaults, and marks the manager destroyed | STRENGTHEN. `test_http2_stream_manager_error_queries_follow_lifecycle_contract` asserts direct destroy success and valid error queries afterward, but not map/window/state cleanup. Add those postconditions to this same destroy fixture; SM25 and SM43 are folded into this one behavior/task. |
| `NET-H2-SM-26` | enable thread safety uninitialized abort | MISSING. |
| `NET-H2-SM-27` | enable thread safety destroyed abort | MISSING. |
| `NET-H2-SM-28` | `enable_thread_safety()` on initialized object returns success | COVERED by `test_http2_stream_append.cpp`, which asserts success. Enabled-state query is a separate case. |
| `NET-H2-SM-29` | repeated enable is idempotent and remains enabled | MISSING. |
| `NET-H2-SM-30` | disable thread safety uninitialized abort | MISSING. |
| `NET-H2-SM-31` | disable thread safety destroyed abort | MISSING. |
| `NET-H2-SM-32` | disable enabled initialized object; query disabled state | MISSING. |
| `NET-H2-SM-33` | disable already-disabled initialized object | MISSING. |
| `NET-H2-SM-34` | `is_thread_safe()` reports false in uninitialized state | MISSING. |
| `NET-H2-SM-35` | `is_thread_safe()` reports false in destroyed state | MISSING. |
| `NET-H2-SM-40` | `is_thread_safe()` reports true after enable | MISSING. No body asserts enabled manager query. |
| `NET-H2-SM-41` | `is_thread_safe()` reports false on initialized manager without mutex | COVERED by copy/move manager tests asserting false. |
| `NET-H2-SM-36` | `get_error()` uninitialized aborts | COVERED by `test_http2_stream_manager_error_queries_follow_lifecycle_contract`. |
| `NET-H2-SM-37` | `get_error_str()` uninitialized aborts | COVERED by same body. |
| `NET-H2-SM-38` | error queries while initialized report current `_last_error` | COVERED by same body and flow-control tests. |
| `NET-H2-SM-39` | error queries in destroyed state remain valid/report retained `_last_error` | COVERED by same error-query body. |

Manager accepted net-new test IDs are 27 lifecycle cases (`SM-03`–`05`, `SM-08`–`12`, `SM-14`–`15`, `SM-18`–`23`, `SM-26`–`27`, `SM-29`–`35`, `SM-40`, `SM-44`) plus 34 operational guard cases (`NET-H2-OPS-SM01`–`SM17`, each uninitialized and destroyed). The disabled-state query belongs with `SM-32`; no separate `SM-42` case is counted. `SM-24` is one strengthened existing destroy fixture, not a second or third case. `SM-44` remains MISSING as a distinct copy-alias assertion, pending root review.

| ID | Method/state behavior | Evidence/status |
|---|---|---|
| `NET-H2-ST-01` | `initialize()` from uninitialized succeeds | COVERED by `test_http2_settings_apply_remote_settings` and settings bodies. |
| `NET-H2-ST-02` | initialize after destroy succeeds | MISSING. |
| `NET-H2-ST-03` | duplicate initialize aborts | MISSING. |
| `NET-H2-ST-04` | copy-init self source | MISSING. |
| `NET-H2-ST-05` | copy-init from uninitialized source aborts | MISSING. |
| `NET-H2-ST-06` | copy-init from destroyed source propagates destroyed state | MISSING. |
| `NET-H2-ST-07` | copy-init initialized source to uninitialized destination copies settings | MISSING; remote-settings application only exercises current-state operation. |
| `NET-H2-ST-08` | copy-init initialized source to destroyed destination | MISSING. |
| `NET-H2-ST-09` | copy-init replaces initialized destination | MISSING. |
| `NET-H2-ST-10` | rvalue-init self source is a no-op | MISMATCH. AGENTS requires self-init success/no-op, but implementation falls through copy-init then destroys the aliased settings object. A test can document the required behavior but current source will fail it. |
| `NET-H2-ST-11` | rvalue-init from uninitialized source aborts | MISSING. |
| `NET-H2-ST-12` | rvalue-init from destroyed source propagates destroyed state | MISSING. |
| `NET-H2-ST-13` | rvalue-init initialized source to uninitialized destination and destroys source | MISSING. |
| `NET-H2-ST-14` | rvalue-init into destroyed destination | MISSING. |
| `NET-H2-ST-15` | rvalue-init replaces initialized destination | MISSING. |
| `NET-H2-ST-16` | `move(self)` preserves initialized state | MISMATCH. The helper delegates to the rvalue overload and destroys the aliased settings object, contrary to AGENTS self-move no-op. |
| `NET-H2-ST-17` | named `move()` transfers initialized source to uninitialized destination | MISSING. |
| `NET-H2-ST-18` | named `move()` from uninitialized source aborts | MISSING. |
| `NET-H2-ST-19` | named `move()` from destroyed source propagates destroyed destination | MISSING. |
| `NET-H2-ST-20` | named `move()` into destroyed destination | MISSING. |
| `NET-H2-ST-21` | named `move()` replaces initialized destination | MISSING. |
| `NET-H2-ST-22` | `destroy()` uninitialized no-op success | MISSING. |
| `NET-H2-ST-23` | `destroy()` destroyed no-op success | MISSING. |
| `NET-H2-ST-24` | `destroy()` initialized state marks destroyed | MISSING. No direct call in settings tests. |

## Totals and exclusions

| Class | Cases | COVERED | MISSING | PROVISIONAL | MISMATCH | STRENGTHEN |
|---|---:|---:|---:|---:|---:|---:|
| `http2_header_field` | 35 | 6 | 28 | 0 | 0 | 1 |
| `http2_frame` | 41 | 11 | 27 | 0 | 2 | 1 |
| `http2_stream_manager` | 41 | 13 | 27 | 0 | 0 | 1 |
| `http2_settings_state` | 24 | 1 | 21 | 0 | 2 | 0 |
| **Total** | **141** | **31** | **103** | **0** | **4** | **3** |

Lifecycle statuses sum to 141: 31 COVERED, 103 MISSING, 0 PROVISIONAL, 4 MISMATCH, and 3 STRENGTHEN. Existing coverage is retained once; it is not incremental. This supersedes temporary method-family subtotal rows 14–17 for HTTP/2 in `missing-tests-methods-network-io.md`; do not add those coarse groups on top of these IDs. This slice is separate from the earlier socket/transport delta; it does not reuse NET-T or NET-S IDs.

### Left outside this lifecycle-method ledger

- Operational API matrices such as every `set_*`, `get_*`, stream operation, settings application, and header field assignment after uninitialized/destroyed state are not expanded here. Implementations guard many of them through `lock()`/`errno_abort_if_uninitialised_or_destroyed`; a follow-up that counts each public operation × uninitialized/destroyed state would be a separate expanded scope. Do not treat operational protocol/codec coverage as evidence for those lifecycle guards.
- Failure injection for nested `ft_string`, `ft_map`, and mutex allocation/copy paths requires separate seam/rollback inspection; no speculative rollback rows are included.
- `http2_stream_state` is a plain nested record with no lifecycle API; excluded.
- Destructor-only cleanup is implicit language behavior and not counted as a separate user-callable lifecycle method.
- Four self-rvalue behaviors are classified MISMATCH (`NET-H2-FR-10/16`, `NET-H2-ST-10/16`): production destroys the aliased object although AGENTS requires self-init/self-move to be a no-op. They are tracked outside the MISSING count because a test expecting the contract would fail against current implementation.







## Operational method guards: uninitialized and destroyed owners

This section adds every public operational instance method whose implementation reaches the class lifecycle guard (`lock()` or direct `errno_abort_if_uninitialised_or_destroyed`). Each U row means the same public operation called on an uninitialized owner; each D row means the call on a destroyed owner. Where a function validates arguments before the lock, the listed case must pass valid arguments so the tested branch actually reaches the lifecycle guard. Conversely, those early invalid-argument returns are separately called out below because they bypass lifecycle state validation.

No searched body in `test_api_request.cpp`, `test_api_http2_streaming.cpp`, or the focused HTTP/2 codec/settings/stream tests intentionally invokes these operations on an uninitialized/destroyed owner. Functional tests call them on initialized owners. All cases below are therefore MISSING. IDs use one case per method × state.

### `http2_header_field` operations (12 methods × 2 states = 24 cases)

| Method | Uninitialized case | Destroyed case | Guard-reach input requirement |
|---|---|---|---|
| `set_name` | `NET-H2-OPS-HF01-U` M | `NET-H2-OPS-HF01-D` M | initialized `ft_string` argument |
| `set_name_from_cstr` | `NET-H2-OPS-HF02-U` M | `NET-H2-OPS-HF02-D` M | non-null C string |
| `set_name_from_buffer` | `NET-H2-OPS-HF03-U` M | `NET-H2-OPS-HF03-D` M | non-null buffer for positive length, or null with zero length |
| `set_value` | `NET-H2-OPS-HF04-U` M | `NET-H2-OPS-HF04-D` M | initialized `ft_string` argument |
| `set_value_from_cstr` | `NET-H2-OPS-HF05-U` M | `NET-H2-OPS-HF05-D` M | non-null C string |
| `set_value_from_buffer` | `NET-H2-OPS-HF06-U` M | `NET-H2-OPS-HF06-D` M | non-null buffer for positive length, or null with zero length |
| `assign` | `NET-H2-OPS-HF07-U` M | `NET-H2-OPS-HF07-D` M | two initialized `ft_string` arguments |
| `assign_from_cstr` | `NET-H2-OPS-HF08-U` M | `NET-H2-OPS-HF08-D` M | both C strings non-null |
| `assign_from_buffers` | `NET-H2-OPS-HF09-U` M | `NET-H2-OPS-HF09-D` M | both pointer/length pairs valid |
| `copy_name` | `NET-H2-OPS-HF10-U` M | `NET-H2-OPS-HF10-D` M | initialized output string |
| `copy_value` | `NET-H2-OPS-HF11-U` M | `NET-H2-OPS-HF11-D` M | initialized output string |
| `clear` | `NET-H2-OPS-HF12-U` M | `NET-H2-OPS-HF12-D` M | no arguments |

### `http2_frame` operations (10 methods × 2 states = 20 cases)

| Method | Uninitialized case | Destroyed case | Guard-reach input requirement |
|---|---|---|---|
| `set_type` | `NET-H2-OPS-FR01-U` M | `NET-H2-OPS-FR01-D` M | scalar input |
| `get_type` | `NET-H2-OPS-FR02-U` M | `NET-H2-OPS-FR02-D` M | valid output reference |
| `set_flags` | `NET-H2-OPS-FR03-U` M | `NET-H2-OPS-FR03-D` M | scalar input |
| `get_flags` | `NET-H2-OPS-FR04-U` M | `NET-H2-OPS-FR04-D` M | valid output reference |
| `set_stream_identifier` | `NET-H2-OPS-FR05-U` M | `NET-H2-OPS-FR05-D` M | scalar input |
| `get_stream_identifier` | `NET-H2-OPS-FR06-U` M | `NET-H2-OPS-FR06-D` M | valid output reference |
| `set_payload` | `NET-H2-OPS-FR07-U` M | `NET-H2-OPS-FR07-D` M | initialized `ft_string` argument |
| `set_payload_from_buffer` | `NET-H2-OPS-FR08-U` M | `NET-H2-OPS-FR08-D` M | non-null buffer for positive length, or null with zero length |
| `copy_payload` | `NET-H2-OPS-FR09-U` M | `NET-H2-OPS-FR09-D` M | initialized output string |
| `clear_payload` | `NET-H2-OPS-FR10-U` M | `NET-H2-OPS-FR10-D` M | no arguments |

### `http2_stream_manager` operations (17 methods × 2 states = 34 cases)

All these methods call `lock()` before validation or state access, so ordinary valid inputs reach the abort guard in both states.

| Method | Uninitialized case | Destroyed case |
|---|---|---|
| `open_stream` | `NET-H2-OPS-SM01-U` M | `NET-H2-OPS-SM01-D` M |
| `append_data` | `NET-H2-OPS-SM02-U` M | `NET-H2-OPS-SM02-D` M |
| `close_stream` | `NET-H2-OPS-SM03-U` M | `NET-H2-OPS-SM03-D` M |
| `get_stream_buffer` | `NET-H2-OPS-SM04-U` M | `NET-H2-OPS-SM04-D` M |
| `update_priority` | `NET-H2-OPS-SM05-U` M | `NET-H2-OPS-SM05-D` M |
| `get_priority` | `NET-H2-OPS-SM06-U` M | `NET-H2-OPS-SM06-D` M |
| `update_remote_initial_window` | `NET-H2-OPS-SM07-U` M | `NET-H2-OPS-SM07-D` M |
| `update_local_initial_window` | `NET-H2-OPS-SM08-U` M | `NET-H2-OPS-SM08-D` M |
| `get_local_window` | `NET-H2-OPS-SM09-U` M | `NET-H2-OPS-SM09-D` M |
| `get_remote_window` | `NET-H2-OPS-SM10-U` M | `NET-H2-OPS-SM10-D` M |
| `increase_local_window` | `NET-H2-OPS-SM11-U` M | `NET-H2-OPS-SM11-D` M |
| `increase_remote_window` | `NET-H2-OPS-SM12-U` M | `NET-H2-OPS-SM12-D` M |
| `reserve_send_window` | `NET-H2-OPS-SM13-U` M | `NET-H2-OPS-SM13-D` M |
| `update_connection_local_window` | `NET-H2-OPS-SM14-U` M | `NET-H2-OPS-SM14-D` M |
| `update_connection_remote_window` | `NET-H2-OPS-SM15-U` M | `NET-H2-OPS-SM15-D` M |
| `get_connection_local_window` | `NET-H2-OPS-SM16-U` M | `NET-H2-OPS-SM16-D` M |
| `get_connection_remote_window` | `NET-H2-OPS-SM17-U` M | `NET-H2-OPS-SM17-D` M |

## `http2_settings_state` operations (10 methods × 2 states = 20 cases)

| Method | Uninitialized case | Destroyed case | Guard-reach input requirement |
|---|---|---|---|
| `apply_remote_settings` | `NET-H2-OPS-ST01-U` M | `NET-H2-OPS-ST01-D` M | initialized frame and stream manager; owner settings guard executes first |
| `update_local_initial_window` | `NET-H2-OPS-ST02-U` M | `NET-H2-OPS-ST02-D` M | ordinary valid window and initialized stream manager; settings guard executes before range validation |
| `update_remote_initial_window` | `NET-H2-OPS-ST03-U` M | `NET-H2-OPS-ST03-D` M | ordinary valid window and initialized stream manager; settings guard executes before range validation |
| `get_header_table_size` | `NET-H2-OPS-ST04-U` M | `NET-H2-OPS-ST04-D` M | no arguments |
| `get_enable_push` | `NET-H2-OPS-ST05-U` M | `NET-H2-OPS-ST05-D` M | no arguments |
| `get_max_concurrent_streams` | `NET-H2-OPS-ST06-U` M | `NET-H2-OPS-ST06-D` M | no arguments |
| `get_initial_local_window` | `NET-H2-OPS-ST07-U` M | `NET-H2-OPS-ST07-D` M | no arguments |
| `get_initial_remote_window` | `NET-H2-OPS-ST08-U` M | `NET-H2-OPS-ST08-D` M | no arguments |
| `get_max_frame_size` | `NET-H2-OPS-ST09-U` M | `NET-H2-OPS-ST09-D` M | no arguments |
| `get_max_header_list_size` | `NET-H2-OPS-ST10-U` M | `NET-H2-OPS-ST10-D` M | no arguments |

### Early argument-return paths / contract-audit queue

These are observable state-dependent precedence cases, separate from the valid-input U/D guard rows above. Source first returns `FT_FALSE` for null/invalid arguments; no lifecycle guard runs. Whether invalid-argument rejection is allowed to precede lifecycle misuse is not explicitly resolved by the module contract, so classify these as **PROVISIONAL (contract precedence)** rather than silently expecting an abort. A companion valid-input test is required to exercise the lifecycle guard rows.

| ID | Method/state/input ordering | Production behavior and classification |
|---|---|---|
| `NET-H2-OPS-P01` | Uninitialized `set_name_from_cstr(nullptr)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P02` | Destroyed `set_name_from_cstr(nullptr)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P03` | Uninitialized `set_value_from_cstr(nullptr)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P04` | Destroyed `set_value_from_cstr(nullptr)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P05` | Uninitialized `set_name_from_buffer(nullptr, positive_length)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P06` | Destroyed `set_name_from_buffer(nullptr, positive_length)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P07` | Uninitialized `set_value_from_buffer(nullptr, positive_length)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P08` | Destroyed `set_value_from_buffer(nullptr, positive_length)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P09` | Uninitialized `assign_from_cstr(nullptr, valid_value)` or `(valid_name, nullptr)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P10` | Destroyed `assign_from_cstr(nullptr, valid_value)` or `(valid_name, nullptr)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P11` | Uninitialized `assign_from_buffers` with null pointer and positive length | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P12` | Destroyed `assign_from_buffers` with null pointer and positive length | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P13` | Uninitialized `http2_frame::set_payload_from_buffer(nullptr, positive_length)` | Returns false before `lock()`; PROVISIONAL precedence. |
| `NET-H2-OPS-P14` | Destroyed `http2_frame::set_payload_from_buffer(nullptr, positive_length)` | Returns false before `lock()`; PROVISIONAL precedence. |

The `assign_from_buffers` P11/P12 cases combine null name/value alternatives because both are the same public method and same early return/outcome; split the variants if a future test needs to pin each argument position separately. The source has no comparable state-bypass path in stream manager or settings operations: their owner guard runs before the data/range checks. All 17 stream-manager operational methods take the lifecycle lock before argument validation, so uninitialized/destroyed guard tests may use ordinary valid fixtures; invalid values would also encounter the lifecycle abort first.

### Operational case totals and merge instructions

| Classification | Lifecycle methods (previous section) | Operational methods (this section) | Combined HTTP/2 slice |
|---|---:|---:|---:|
| COVERED | 31 | 0 | 31 |
| MISSING | 103 | 98 | 201 |
| PROVISIONAL | 0 | 14 | 14 |
| MISMATCH | 4 | 0 | 4 |
| STRENGTHEN | 3 | 0 | 3 |
| **Total cases** | **141** | **112** | **253** |

Operational IDs do not duplicate `NET-H2-*` lifecycle IDs. The 14 provisional rows are exact early-return inputs, not evidence that the valid-input lifecycle guards are absent. Source behavior is clear; only whether invalid-argument rejection should preempt the AGENTS lifecycle abort contract needs contract-owner review. No implementation/contract mismatch is asserted for these precedence-only cases. The four self-rvalue lifecycle mismatches are listed separately in the lifecycle slice.

Public free functions `http2_encode_frame`, `http2_decode_frame`, `http2_compress_headers`, and `http2_decompress_headers` can reach owner locks as well, but are not instance methods of these four classes and are excluded from this method × state subtotal. They may be separately enumerated if the task expands to public free-function guard coverage.











