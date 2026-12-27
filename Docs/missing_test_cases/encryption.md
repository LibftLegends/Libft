# Encryption module test coverage audit

[Encryption aead lifecycle draft registrations](encryption_aead_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

The [broader Encryption review](encryption_module_review.md) gives the current module total and links the follow-ups for lifecycle, provider stages, hashing, dispatch and file operations. ENC-L28 and the grouped provider hold are reconciled there.

Audit scope: public declarations and supported behaviors in `Libft/Modules/Encryption`, compared against actual `FT_TEST` bodies under `Libft/Test/Test/test_encryption_*.cpp`. Encryption is distinct from Encoding. Counts are individual outcomes. Documentation only; no tests/builds run.

## Evidence and contracts

- Lifecycle rules: `Libft/AGENTS.md` authoritative lifecycle section (state 0 uninitialized, 1 destroyed, 2 initialized; destroy succeeds in states 0/1; initialize while state 2 and guarded use outside state 2 abort; initialized source required for copy/move except self no-op; destroyed source propagates destroyed state).
- AEAD declaration: `Libft/Modules/Encryption/encryption_aead_context.hpp`; implementation: `Libft/Modules/Encryption/Encryption_aead.cpp`.
- `test_encryption_aead_copy_move.cpp` contains four tests: independent synchronized contexts, thread safety toggles, GCM known answer/bad-tag plaintext clearing, and invalid length/pointer rejection/recovery. The recovery test initializes then successfully calls `initialize_encrypt`, establishing working state 2; ENC-L03b is COVERED, with a direct field assertion only a strengthening of that existing body. No direct AEAD context destroy, move, copy/rvalue init, reset, lifecycle state field, or guard-abort assertions were found.
- `test_encryption_aead.cpp::test_encryption_aead_tls_integration` tests TLS integration; later `api_tls_client` move assertions do not cover the AEAD context.
- `test_expect_sigabrt_signal` is available in `Libft/Test/test_internal.hpp` for abort assertions.
- Deterministic mutex hooks: `cma_set_alloc_limit` applies to the project's global `operator new` via `CMA/cma_global_overloads.cpp`; `pt_recursive_mutex_fail_native_allocation_for_test` forces the inner native allocation failure (`PThread/pthread_recursive_mutex.cpp`, test declaration in `pthread_internal.hpp`); `pt_recursive_mutex_lock_override_error_code` forces lock returns (`PThread/pthread_recursive_lock_mutex.cpp`, declared in `recursive_mutex.hpp`). No Encryption test currently uses them for AEAD.
- AEAD native OpenSSL allocation/context-copy/provider failures have no confirmed deterministic seam. RSA tests already cover `rsa_set_force_mod_inverse_failure`; no separate deterministic native/keygen allocation seam was found.
- Other Encryption tests cover entropy/RNG failure, block hook swaps/concurrency/name allocation failure, hardware override/query, save/open/write failures, secure wipe, and hash/vector/provider outcomes. No additional ordinary missing rows promoted here. Test group listing is `Libft/mk/test/test_groups.mk:156-167`; provider setup file broader compile discovery is not confirmed by that group list.

## Lifecycle

**Current MISSING: 41 independent rows.** ENC-L28 remains provisional pending a Windows child-process death fixture. Historic ENC-L03's grouped state row and representative ENC-L06/L07 guard rows are superseded by this table. ENC-L03b transitions to COVERED / strengthen existing body. Historic ENC-L04 remains one move-success row.

| ID | Status | Independent outcome and assertion | Evidence |
|---|---|---|---|
| ENC-L03a | MISSING | Default `_initialised_state` is 0. | Constructor `Encryption_aead.cpp:24-32`; field test-visible in header. |
| ENC-L03b | COVERED (strengthen existing body) | Successful initialize leaves state 2. | Existing `test_encryption_aead_validates_lengths_and_recovers_from_invalid_arguments` calls initialize then `initialize_encrypt`; optional exact field assert belongs in that body. |
| ENC-L03c | MISSING | Successful destroy from state 2 leaves state 1. | `Encryption_aead.cpp::destroy`; no explicit context destroy assertion. |
| ENC-L03d | MISSING | Destroy from state 0 returns success and retains state 0. | Source branch and AGENTS contract; no test assertion. |
| ENC-L03e | MISSING | Destroy from state 1 returns success and retains state 1. | Source branch and AGENTS contract; no test assertion. |
| ENC-L03f | MISSING | Initialize while state 2 aborts. | Explicit guard in `initialize`; no AEAD abort assertion. |
| ENC-L04 | MISSING | Explicit move of configured initialized context lets destination continue/finalize and consumes source to state 1 with pointers/mutex transferred. | `Encryption_aead_context::move`; no AEAD-context move body. TLS client move is unrelated. |
| ENC-L28 | PROVISIONAL (Windows child-process fixture required) | Copy initialize from uninitialized distinct source aborts. | `initialize(const&)` source state check before destination mutation. |
| ENC-L29 | MISSING | Rvalue initialize from uninitialized distinct source aborts. | `initialize(&&)` source state check. |
| ENC-L30 | MISSING | Explicit move from uninitialized distinct source aborts. | `move()` source state check. |
| ENC-L31 | MISSING | Copy initialize from destroyed source leaves destination destroyed. | Source branch; AGENTS lifecycle contract permits destroyed-source propagation. |
| ENC-L32 | MISSING | Rvalue initialize from destroyed source leaves destination destroyed. | Rvalue delegates to move; destroyed-source propagation in `move()`. |
| ENC-L33 | MISSING | Explicit move from destroyed source leaves destination destroyed. | `move()` destroyed-source branch. |
| ENC-L34 | MISSING | Initialized self copy-initialize is a no-op success and retains usable state. | Self check precedes source-state/destination destruction in copy initializer. |
| ENC-L35 | MISSING | Initialized self rvalue-initialize is a no-op success and retains usable state. | Self check precedes source-state/destination destruction in rvalue initializer. |
| ENC-L36 | MISSING | Initialized self explicit move is a no-op success and retains usable state. | Self check in `move()`. |
| ENC-L37 | MISSING | Copy-initialize from distinct initialized source creates usable independent destination while source remains usable. | `EVP_CIPHER_CTX_copy` and move commit; no test. |
| ENC-L38 | MISSING | Rvalue-initialize from distinct initialized source transfers usable state and consumes source. | Rvalue initializer delegates to `move()`; no test. |
| ENC-L39 | MISSING | `enable_thread_safety` outer `new (nothrow)` allocation failure returns `FT_ERR_NO_MEMORY`, no mutex attached, context remains usable. | CMA global operator-new limit controls this allocation. |
| ENC-L40 | MISSING | `enable_thread_safety` inner `pt_recursive_mutex::initialize` native storage allocation failure returns error and leaves mutex detached/context usable. | `pt_recursive_mutex_fail_native_allocation_for_test` forces this exact stage. |
| ENC-L41 | MISSING | Copy initialization from thread-safe source fails while constructing destination mutex at inner native allocation stage; destination destroyed, source remains usable. | Same inner allocation flag, reached after successful source context copy and source lock. Use a configured thread-safe source; assert the one-shot failure flag was consumed/reset, destination is destroyed, and source remains usable. Distinct from direct enable failure. |
| ENC-L42 | MISSING | Copy initialization with thread-safe source and forced source-lock error returns that error; temporary state cleaned and destination destroyed. | `pt_recursive_mutex_lock_override_error_code`; use a fresh, uninitialized destination so source locking is the first failing stage. |
| ENC-L43 | MISSING | Explicit move with thread-safe source and forced source-lock error returns that error and destination is destroyed; source ownership remains uncommitted. | Same lock override; use a fresh destination so source locking is the first failing stage. Distinct move failure/commit branch. |
| ENC-L08 | MISSING | `enable_thread_safety` on state `FT_CLASS_STATE_UNINITIALISED` aborts through lifecycle guard. | `Encryption_aead_context::enable_thread_safety` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L09 | MISSING | `enable_thread_safety` on state `FT_CLASS_STATE_DESTROYED` aborts through lifecycle guard. | `Encryption_aead_context::enable_thread_safety` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L10 | MISSING | `disable_thread_safety` on state `FT_CLASS_STATE_UNINITIALISED` aborts through lifecycle guard. | `Encryption_aead_context::disable_thread_safety` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L11 | MISSING | `disable_thread_safety` on state `FT_CLASS_STATE_DESTROYED` aborts through lifecycle guard. | `Encryption_aead_context::disable_thread_safety` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L12 | MISSING | `is_thread_safe` on state `FT_CLASS_STATE_UNINITIALISED` aborts through lifecycle guard. | `Encryption_aead_context::is_thread_safe` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L13 | MISSING | `is_thread_safe` on state `FT_CLASS_STATE_DESTROYED` aborts through lifecycle guard. | `Encryption_aead_context::is_thread_safe` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L14 | MISSING | `initialize_encrypt` on state `FT_CLASS_STATE_UNINITIALISED` aborts through lifecycle guard. | `Encryption_aead_context::initialize_encrypt` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L15 | MISSING | `initialize_encrypt` on state `FT_CLASS_STATE_DESTROYED` aborts through lifecycle guard. | `Encryption_aead_context::initialize_encrypt` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L16 | MISSING | `initialize_decrypt` on state `FT_CLASS_STATE_UNINITIALISED` aborts through lifecycle guard. | `Encryption_aead_context::initialize_decrypt` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L17 | MISSING | `initialize_decrypt` on state `FT_CLASS_STATE_DESTROYED` aborts through lifecycle guard. | `Encryption_aead_context::initialize_decrypt` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L18 | MISSING | `update_aad` on state `FT_CLASS_STATE_UNINITIALISED` aborts through lifecycle guard. | `Encryption_aead_context::update_aad` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L19 | MISSING | `update_aad` on state `FT_CLASS_STATE_DESTROYED` aborts through lifecycle guard. | `Encryption_aead_context::update_aad` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L20 | MISSING | `update` on state `FT_CLASS_STATE_UNINITIALISED` aborts through lifecycle guard. | `Encryption_aead_context::update` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L21 | MISSING | `update` on state `FT_CLASS_STATE_DESTROYED` aborts through lifecycle guard. | `Encryption_aead_context::update` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L22 | MISSING | `finalize` on state `FT_CLASS_STATE_UNINITIALISED` aborts through lifecycle guard. | `Encryption_aead_context::finalize` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L23 | MISSING | `finalize` on state `FT_CLASS_STATE_DESTROYED` aborts through lifecycle guard. | `Encryption_aead_context::finalize` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L24 | MISSING | `set_tag` on state `FT_CLASS_STATE_UNINITIALISED` aborts through lifecycle guard. | `Encryption_aead_context::set_tag` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L25 | MISSING | `set_tag` on state `FT_CLASS_STATE_DESTROYED` aborts through lifecycle guard. | `Encryption_aead_context::set_tag` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L26 | MISSING | `reset` on state `FT_CLASS_STATE_UNINITIALISED` aborts through lifecycle guard. | `Encryption_aead_context::reset` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |
| ENC-L27 | MISSING | `reset` on state `FT_CLASS_STATE_DESTROYED` aborts through lifecycle guard. | `Encryption_aead_context::reset` calls `errno_abort_if_uninitialised_or_destroyed`; no test assertion. |

These 20 guard rows (ENC-L08–L27) are method/state-specific outcomes. The methods independently exposed in the public header are `enable_thread_safety`, `disable_thread_safety`, `is_thread_safe`, `initialize_encrypt`, `initialize_decrypt`, `update_aad`, `update`, `finalize`, `set_tag`, and `reset`; each explicitly invokes the common guard, and each state has a distinct expected abort case. Existing bodies exercise successful calls while initialized only. The six baseline state outcomes plus move, source-state branches, self cases, copy/rvalue success, mutex allocation stages, and source-lock errors produce the 41 missing rows above. Relative to historic ENC-L03/L04 (2 rows), the count change is +39 after L03b moves to COVERED; old representative L06/L07 are retired into the 20 method/state rows.

### Lifecycle count ledger

| MISSING | PROVISIONAL | COVERED | DRAFTED | Confirmed rows |
|---:|---:|---:|---:|---:|
| 41 | 3 (ENC-L28, ENC-O04, ENC-O05) | 3 (ENC-L01/02 and L03b) | 0 | 44 |

On Windows, the uninitialized-source copy-initialize abort fixture must run in a child process: the function constructs a nontrivial local `temporary_context` before the source-state guard, so the in-process longjmp abort helper would bypass its destructor. For the other simple guard rows, place normally constructed source/receiver objects outside the callback and call only the guarded method inside it. These cases should use valid ordinary fixed buffers where method arguments require them and reach the state guard before any lock acquisition or OpenSSL operation. Source-only hold (not counted): for copy initialize, rvalue initialize, and explicit move, a self-call on an uninitialized object returns success at the identity check before source-state validation. AGENTS requires an initialized source for copy/move semantics. Treat these three U-self ordering questions as unresolved contract candidates, not proposed tests.\n\n## Other supported API outcomes

**Confirmed missing: 0 rows.**

| ID | Status | Candidate | Reason held |
|---|---|---|---|
| ENC-O04 | PROVISIONAL | Selected OpenSSL update/finalize/tag provider failure and recovery. | No exact deterministic provider-stage hook established. |
| ENC-O05 | PROVISIONAL | RSA native/keygen allocation failure. | Existing modular-inverse hook is covered; no separate native failure seam found. |

## Static-only ownership note

`disable_thread_safety()` invokes mutex `destroy()`, then deletes and clears the pointer even if destroy returned an error. `pt_recursive_mutex::destroy()` can return `FT_ERR_THREAD_BUSY` when locked. This is a source-only ownership/lifecycle review hold; no repro or fixture attempt is specified here.

## Scope exclusions

- Do not use Encoding tests for Encryption coverage.
- Do not count `api_tls_client` lifecycle assertions as AEAD context coverage.
- Keep OpenSSL provider failures held until an exact deterministic hook is demonstrated.
- No exploit/reproducer is included.
