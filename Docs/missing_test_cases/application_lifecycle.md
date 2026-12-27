# Application lifecycle and deterministic failure audit

[Application service transitions draft registrations](application_service_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application settings transitions draft registrations](application_settings_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application settings receiver guards draft registrations](application_settings_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source and test-body review, 2026-12-05. This is a focused slice of the Application module: `application_settings` and `application_auth_service` lifecycle declarations, plus direct deterministic initialization and path failures. It does not claim complete Application API coverage or add a module subtotal. Each candidate row below is one independently runnable `FT_TEST` behavior. Existing cases are evidence only where the body checks the stated result.

Sources: [`application_settings.hpp`](../../Modules/Application/application_settings.hpp), [`application_settings.cpp`](../../Modules/Application/application_settings.cpp), [`application_auth_service.hpp`](../../Modules/Application/application_auth_service.hpp), [`application_auth_service.cpp`](../../Modules/Application/application_auth_service.cpp), and [`README.md`](../../Modules/Application/README.md).

No source or test files were changed; no tests or builds were run.

## Existing body evidence

| Registered body | Exact lifecycle/failure evidence | Limits |
|---|---|---|
| `test_application_settings_move_transfers_storage_without_allocating` in [`test_application_settings_lifecycle.cpp`](../../Test/Test/test_application_settings_lifecycle.cpp) | Initializes source and destination, performs `destination.move(source)`, checks moved-from source reports uninitialized, checks path/key storage identity and scalar settings, exercises self-move, then reinitializes the moved-from source and observes empty root path. | Covers ordinary move, self-move, and moved-from reuse for settings. It does not call `initialize(const application_settings&)`, destroy, or move from a destroyed/uninitialized source. |
| `test_application_settings_location_preserves_both_paths_when_allocation_fails` in the same file | Injects CMA failure into `set_database_location`; checks `FT_ERR_NO_MEMORY` and both prior path values remain unchanged. | This fully covers historical `APP-O1`; do not register a duplicate allocation-failure case for that setter. |
| `test_application_settings_configuration_and_service_integration` in [`test_application_settings.cpp`](../../Test/Test/test_application_settings.cpp) | Initializes settings, uses `initialize(settings)` on a service, and explicitly destroys the service and settings once. | One destroy after successful initialization is not a fresh destroy, repeat-destroy, or destroy/reinitialize assertion. |
| `test_application_auth_service_uses_validated_path_and_preserves_self_move` in [`test_application_auth_service_ownership.cpp`](../../Test/Test/test_application_auth_service_ownership.cpp) | Initializes a service, verifies self-move preserves usable state, injects allocation failure into move to a fresh destination, checks source stays initialized, destination stays uninitialized, source path/session data remain, then successfully retries move. | Covers historical `APP-L2`/`APP-L3` and their retry outcomes. The large body also checks unrelated store, authentication, and session operations; those assertions do not create extra lifecycle cases. |
| `test_application_auth_service_rejects_path_escape` and `test_application_auth_service_rejects_absolute_database_path` in [`test_application_auth_service_path_safety.cpp`](../../Test/Test/test_application_auth_service_path_safety.cpp) | Both reject unsafe paths with `FT_ERR_INVALID_PATH` and check `is_initialised() == FT_FALSE`. | These cover traversal and absolute paths only; neither exercises empty path arguments. The assertion does not distinguish UNINITIALISED from DESTROYED state. |
| `test_application_auth_service_credential_record_uses_one_exact_allocation` and the session writer/decoder failure bodies in `test_application_auth_service_ownership.cpp` | Deterministically exercise direct helper allocation failures and preserve prior helper outputs. | These are covered helper-level bodies, not evidence for settings/auth-service lifecycle cleanup or storage backend failure behavior. |

## `application_settings` lifecycle

The public declarations provide default and parameterized initialization, copy/move initialization, explicit `move`, `destroy`, and `is_initialised`. `destroy()` is a no-op success for UNINITIALISED or DESTROYED objects; from INITIALISED it destroys all four owned strings, resets scalar defaults, and sets state to DESTROYED. The current focused lifecycle file has move coverage but no direct destroy call.

| ID | Status | One-test behavior | Source/body evidence |
|---|---|---|---|
| APP-L5a | MISSING | Call `destroy()` on a fresh settings object; assert success and it remains uninitialized. | Direct source branch at `application_settings.cpp::destroy`; no test body calls `destroy()` on fresh settings. |
| APP-L6a | MISSING | Initialize settings, call `destroy()` twice, assert both return success and the object remains non-initialized. | Destroyed-state no-op branch exists; current integration body calls destroy once and does not check the repeat result/state. |
| APP-L7a | MISSING | Destroy settings, initialize the same object with new settings, and assert only the new configuration is observable. | Source accepts reinitialization after `destroy`; this combines the old APP-L7a success and APP-L7b replacement assertions as one same-instance lifecycle test. No Application body covers destroy-then-initialize. |
| APP-SET-I01 | MISSING | Fail the default settings initialization at its allocating default algorithm-name string; assert `FT_ERR_NO_MEMORY`, DESTROYED parent state per lifecycle contract, then retry successfully and read the default algorithm. | `initialize()` initializes three empty strings and then the non-empty default algorithm name; CMA failure is deterministic. The current source clears the member strings but leaves the parent uninitialized. This case is newly accepted in the broader follow-up. |
| APP-SET-C01 | MISSING | Copy-initialize a fresh destination from a live settings source; verify copied fields and unchanged source. | `initialize(const application_settings&)` has a distinct copy implementation; current move test does not call it. |
| APP-SET-C02 | MISSING | Self-copy initialize live settings and verify the same settings remain usable and unchanged. | Explicit self-copy success branch in `initialize_from_copy`; no direct body found. |
| APP-SET-C03 | MISSING | Copy-initialize from a distinct uninitialized settings source and assert the lifecycle abort. | Explicit source guard in `initialize_from_copy`; no matching body found. |
| APP-SET-C04 | MISSING | Copy-initialize a preinitialized destination from a destroyed settings source and assert destination becomes destroyed. | Explicit destroyed-source branch calls `destroy()` on the preinitialized destination; `destroy()` changes its state to DESTROYED. No matching body found for this initialized-destination case. A fresh destination is a separate unresolved source mismatch: its `destroy()` is a no-op that leaves it UNINITIALISED, so the required destroyed-source propagation is not achieved for that pre-state. Do not merge the fresh-destination follow-up into this accepted case. |
| APP-SET-M01 | MISSING | Move from a destroyed settings source and assert destination becomes destroyed. | Explicit destroyed-source branch in `initialize_from_move`; current move body covers only an initialized source and self-move. |
| APP-SET-M02 | MISSING | Move from a distinct uninitialized settings source and assert lifecycle abort. | Explicit source guard; no matching body found. `initialize(std::move(source))` and `move(source)` delegate to the same helper and should not be double-counted as separate underlying behaviors. |

Copy allocation failure is deterministic through CMA, and source code explicitly destroys partial destination state. I have not split it into another row in this first slice: the next body-level review should choose one concrete member-string failure site and verify failure cleanup/retry assertions before assigning a separate case ID.

## `application_settings` operation-state guards

`application_settings.cpp` calls `errno_abort_if_uninitialised_or_destroyed` in each of the 17 public getters/setters below (source lines 284–432). The two receiver states are independent setups. Use valid method arguments and initialized getter outputs so the lifecycle guard is the first failing condition; for the DESTROYED setup initialize the receiver, then explicitly destroy it before calling the method. The method bodies currently found in Application tests use initialized settings; no Application-specific death body checks any of these receiver/method pairs.

| ID | Status | Method/state setup | Valid call arguments / assertion target |
|---|---|---|---|
| APP-SET-G01-U | MISSING | `set_database_location`, UNINITIALISED receiver | `"root", "database.json"`; lifecycle abort. |
| APP-SET-G01-D | MISSING | `set_database_location`, DESTROYED receiver | `"root", "database.json"`; lifecycle abort. |
| APP-SET-G02-U | MISSING | `get_database_root_path`, UNINITIALISED receiver | Initialized `ft_string` output; lifecycle abort before output mutation. |
| APP-SET-G02-D | MISSING | `get_database_root_path`, DESTROYED receiver | Initialized `ft_string` output; lifecycle abort before output mutation. |
| APP-SET-G03-U | MISSING | `get_database_relative_path`, UNINITIALISED receiver | Initialized `ft_string` output; lifecycle abort before output mutation. |
| APP-SET-G03-D | MISSING | `get_database_relative_path`, DESTROYED receiver | Initialized `ft_string` output; lifecycle abort before output mutation. |
| APP-SET-G04-U | MISSING | `set_encryption_key`, UNINITIALISED receiver | `"fixture-key"`; lifecycle abort. |
| APP-SET-G04-D | MISSING | `set_encryption_key`, DESTROYED receiver | `"fixture-key"`; lifecycle abort. |
| APP-SET-G05-U | MISSING | `get_encryption_key`, UNINITIALISED receiver | Initialized `ft_string` output; lifecycle abort before output mutation. |
| APP-SET-G05-D | MISSING | `get_encryption_key`, DESTROYED receiver | Initialized `ft_string` output; lifecycle abort before output mutation. |
| APP-SET-G06-U | MISSING | `set_encryption_algorithm_name`, UNINITIALISED receiver | `"aes-128-ecb-base64"`; lifecycle abort. |
| APP-SET-G06-D | MISSING | `set_encryption_algorithm_name`, DESTROYED receiver | `"aes-128-ecb-base64"`; lifecycle abort. |
| APP-SET-G07-U | MISSING | `get_encryption_algorithm_name`, UNINITIALISED receiver | Initialized `ft_string` output; lifecycle abort before output mutation. |
| APP-SET-G07-D | MISSING | `get_encryption_algorithm_name`, DESTROYED receiver | Initialized `ft_string` output; lifecycle abort before output mutation. |
| APP-SET-G08-U | MISSING | `set_encryption_enabled`, UNINITIALISED receiver | `FT_TRUE`; lifecycle abort. |
| APP-SET-G08-D | MISSING | `set_encryption_enabled`, DESTROYED receiver | `FT_TRUE`; lifecycle abort. |
| APP-SET-G09-U | MISSING | `is_encryption_enabled`, UNINITIALISED receiver | `ft_bool` output initialized to `FT_FALSE`; lifecycle abort before output mutation. |
| APP-SET-G09-D | MISSING | `is_encryption_enabled`, DESTROYED receiver | `ft_bool` output initialized to `FT_FALSE`; lifecycle abort before output mutation. |
| APP-SET-G10-U | MISSING | `set_manual_login_approval_enabled`, UNINITIALISED receiver | `FT_TRUE`; lifecycle abort. |
| APP-SET-G10-D | MISSING | `set_manual_login_approval_enabled`, DESTROYED receiver | `FT_TRUE`; lifecycle abort. |
| APP-SET-G11-U | MISSING | `is_manual_login_approval_enabled`, UNINITIALISED receiver | `ft_bool` output initialized to `FT_FALSE`; lifecycle abort before output mutation. |
| APP-SET-G11-D | MISSING | `is_manual_login_approval_enabled`, DESTROYED receiver | `ft_bool` output initialized to `FT_FALSE`; lifecycle abort before output mutation. |
| APP-SET-G12-U | MISSING | `set_login_signal_output_file_descriptor`, UNINITIALISED receiver | File descriptor `1`; lifecycle abort. |
| APP-SET-G12-D | MISSING | `set_login_signal_output_file_descriptor`, DESTROYED receiver | File descriptor `1`; lifecycle abort. |
| APP-SET-G13-U | MISSING | `get_login_signal_output_file_descriptor`, UNINITIALISED receiver | `int32_t` output initialized to `-1`; lifecycle abort before output mutation. |
| APP-SET-G13-D | MISSING | `get_login_signal_output_file_descriptor`, DESTROYED receiver | `int32_t` output initialized to `-1`; lifecycle abort before output mutation. |
| APP-SET-G14-U | MISSING | `set_login_signal_token_timeout_seconds`, UNINITIALISED receiver | Positive timeout `60`; lifecycle abort before value validation. |
| APP-SET-G14-D | MISSING | `set_login_signal_token_timeout_seconds`, DESTROYED receiver | Positive timeout `60`; lifecycle abort before value validation. |
| APP-SET-G15-U | MISSING | `get_login_signal_token_timeout_seconds`, UNINITIALISED receiver | `int64_t` output initialized to `-1`; lifecycle abort before output mutation. |
| APP-SET-G15-D | MISSING | `get_login_signal_token_timeout_seconds`, DESTROYED receiver | `int64_t` output initialized to `-1`; lifecycle abort before output mutation. |
| APP-SET-G16-U | MISSING | `set_login_session_timeout_seconds`, UNINITIALISED receiver | Positive timeout `60`; lifecycle abort before value validation. |
| APP-SET-G16-D | MISSING | `set_login_session_timeout_seconds`, DESTROYED receiver | Positive timeout `60`; lifecycle abort before value validation. |
| APP-SET-G17-U | MISSING | `get_login_session_timeout_seconds`, UNINITIALISED receiver | `int64_t` output initialized to `-1`; lifecycle abort before output mutation. |
| APP-SET-G17-D | MISSING | `get_login_session_timeout_seconds`, DESTROYED receiver | `int64_t` output initialized to `-1`; lifecycle abort before output mutation. |

The body sweep included `test_application_settings.cpp`, `test_application_settings_lifecycle.cpp`, and every `test_application*.cpp` body under `Libft/Test/Test`; calls through the auth service use initialized embedded settings. Do not duplicate these owner guard cases under the service or under CLI/Storage: they concern the settings receiver object itself.

## `application_auth_service` lifecycle boundary

The service owns a `kv_store`, settings copy, and database path. Its path overload first builds temporary `application_settings`; the settings overload then validates/copies settings, builds the safe path, initializes `kv_store`, copies settings, loads the persisted manual-approval flag, and marks the service INITIALISED. Failure after path construction calls `destroy_partial_copy_state`. The existing service move body covers live self-move and injected failed-move recovery, but no direct destroy/reinitialize body exists.

| ID | Status | One-test behavior | Source/body evidence |
|---|---|---|---|
| APP-L8a | MISSING | Explicitly destroy an initialized auth service twice and check both calls succeed and state remains destroyed/non-initialized. | AGENTS requires `destroy()` on an already destroyed object to be a success no-op, and source implements that branch. Existing bodies explicitly destroy once; none asserts the second call. |
| APP-L8b | TRACKED | Destroy and reinitialize the same service with a different database/configuration. | The case is specified and counted as APP-AUTH-L06 in [the service lifecycle checklist](application_auth_lifecycle_followup.md). |
| APP-SET-O01 | MISSING | Call the auth-service path overload with an empty database root and a valid relative name; assert `FT_ERR_INVALID_ARGUMENT` and unchanged uninitialized service state. | README explicitly requires non-empty root and relative path; `application_settings::set_database_location` rejects an empty root. Path-safety bodies cover absolute/traversal values, not empty root. |
| APP-SET-O02 | MISSING | Call the auth-service path overload with a valid root and empty relative name; assert `FT_ERR_INVALID_ARGUMENT` and unchanged uninitialized service state. | Same documented precondition, independently validated field; no direct empty-relative body found. Keep one failure behavior per test. |
| APP-O3b | PROVISIONAL | Probe capacity-adjacent path lengths against an implementation cap. | The Application README/source establish non-empty and root-contained paths but no fixed maximum length. Keep outside MISSING until a real cap/contract is identified; do not infer a boundary from allocator failure. |

The two `APP-SET-O0*` rows replace the old grouped `APP-O3a` “empty path” idea with the two explicit public input failures, rather than counting the grouped parent on top. Their underlying settings checks should not be counted again as additional Application setter registrations in this slice.

## Deterministic failure and overlap ledger

| Behavior | Classification | Evidence / boundary |
|---|---|---|
| Settings path replacement allocation failure | COVERED, historical `APP-O1` | `test_application_settings_location_preserves_both_paths_when_allocation_fails` checks `FT_ERR_NO_MEMORY` and both previous paths. |
| Auth initialization with traversal/absolute path | COVERED, historical `APP-O2` | The two path-safety bodies check `FT_ERR_INVALID_PATH` and `is_initialised() == FT_FALSE`. A future strengthening may assert exact internal DESTROYED/UNINITIALISED state; do not create another path-rejection ID. |
| Auth service move allocation failure, followed by successful retry | COVERED, historical `APP-L3` | One body checks source preservation and destination remains non-initialized after failure, then successful move. This is not a separate Storage move case. |
| Credential/session helper allocation failures | COVERED helper behavior | Exact output preservation and recovery are asserted in `test_application_auth_service_ownership.cpp`; exclude these from the lifecycle/service-initialization subtotal. |
| Auth service backend open/parse/load failure and retry | OVERLAPS Storage; not counted here | `application_auth_service::initialize(settings)` delegates to `kv_store::initialize`. Keep backend-file failure and same-object retry cases with Storage IDs (`STO-I1/I2` and related proposals); do not duplicate them as Application initialization failures. Application-specific cleanup after a `kv_store` failure needs its own assertion before an APP case is added. |
| CLI path/option parsing | Separate module; no matching Application lifecycle case | Application does not call CLI in the inspected declarations/implementations. CLI tests do not exercise settings/service objects. Preserve CLI’s own rows without aliasing these Application IDs. |

## Reconciliation notes

- The atomic math-services proposal lists eight unresolved Application rows: APP-L5a, APP-L6a, APP-L7a/b, APP-L8a/b, APP-O3a/b. This audit retains lifecycle uncertainty as provisional, replaces grouped APP-O3a with explicit empty-root and empty-relative cases because the README states the input rule, and keeps APP-O3b provisional because no fixed cap was found.
- Historical covered rows APP-L1/L2/L3/L4 and APP-O1/O2 remain evidence/aliases, not new registrations. The settings move body covers source reinitialization after move; it does not cover destroy then reinitialize.
- Added candidates APP-SET-C01–C04 / M01–M02 are scoped to declared `application_settings` methods with no matching body. The follow-up accepts APP-SET-I01 under the failed-initialization cleanup contract.
- `application_auth_service` copy-init, destroyed/uninitialized source, and move-from-destroyed branches remain unenumerated in this focused slice. Extend this document only after a separate body sweep chooses the next class/state slice.
