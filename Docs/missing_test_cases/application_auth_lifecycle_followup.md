# Application auth service lifecycle follow-up

[Application service transitions draft registrations](application_service_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application service receiver guards draft registrations](application_service_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

This inventory covers `application_auth_service` lifecycle transitions and its public receiver guards. It is an inventory of deterministic native Windows regression specs; it does not add or run tests. Use local temporary roots, minimal valid JSON stores, initialized output objects, and the existing lifecycle abort fixture. Avoid external services and real credentials.

The contract authority is [Libft/AGENTS.md](../../AGENTS.md): lifecycle source objects must be initialized for copy/move, destination may be uninitialized/destroyed/initialized, destroyed-source propagation ends destroyed, and operation methods that require an initialized receiver abort in both uninitialized and destroyed states. `application_auth_service` is not covered by a module exemption. The current source implements the public guards before operation argument processing, and its move overloads route through `initialize_from_move`.

Existing bodies were reconciled across `test_application_auth_service*.cpp` and `test_application_settings.cpp`; lifecycle evidence is summarized in [application_lifecycle.md](application_lifecycle.md). That ledger already includes APP-L8a (repeat destroy), APP-L8b (destroy/reinitialize, provisional), and APP-SET-O01/O02 (empty path fields). Those IDs are not repeated below. The successful move, self-move, and injected move-failure/retry are in `test_application_auth_service_uses_validated_path_and_preserves_self_move`; path escape and absolute-path rejection are already covered in `test_application_auth_service_path_safety.cpp`.

Each row below is one independently runnable test body. For receiver guards, use a well-formed ordinary argument for the specific method, make any output sentinel valid and initialized, and assert lifecycle abort before an output changes or an operation is performed. Suffix `-U` means an uninitialized service receiver; `-D` means a service initialized successfully and then destroyed.

## Public operation receiver-state matrix

| ID | Status | One-test behavior |
|---|---|---|
| APP-AUTH-G01-U | MISSING | On U receiver, call `register_user("fixture-user", "fixture-password")`; expect lifecycle abort. |
| APP-AUTH-G01-D | MISSING | On D receiver, call `register_user("fixture-user", "fixture-password")`; expect lifecycle abort. |
| APP-AUTH-G02-U | MISSING | On U receiver, call `authenticate_user` with fixture credentials and an initialized `FT_FALSE` output; expect abort before output mutation. |
| APP-AUTH-G02-D | MISSING | On D receiver, call `authenticate_user` with fixture credentials and an initialized `FT_FALSE` output; expect abort before output mutation. |
| APP-AUTH-G03-U | MISSING | On U receiver, call `user_exists("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G03-D | MISSING | On D receiver, call `user_exists("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G04-U | MISSING | On U receiver, call `remove_user("fixture-user")`; expect lifecycle abort. |
| APP-AUTH-G04-D | MISSING | On D receiver, call `remove_user("fixture-user")`; expect lifecycle abort. |
| APP-AUTH-G05-U | MISSING | On U receiver, call `set_manual_login_approval_enabled(FT_TRUE)`; expect lifecycle abort. |
| APP-AUTH-G05-D | MISSING | On D receiver, call `set_manual_login_approval_enabled(FT_TRUE)`; expect lifecycle abort. |
| APP-AUTH-G06-U | MISSING | On U receiver, call `is_manual_login_approval_enabled(output)`; expect abort before changing output. |
| APP-AUTH-G06-D | MISSING | On D receiver, call `is_manual_login_approval_enabled(output)`; expect abort before changing output. |
| APP-AUTH-G07-U | MISSING | On U receiver, call `set_login_approval_required_for_user("fixture-user", FT_TRUE)`; expect lifecycle abort. |
| APP-AUTH-G07-D | MISSING | On D receiver, call `set_login_approval_required_for_user("fixture-user", FT_TRUE)`; expect lifecycle abort. |
| APP-AUTH-G08-U | MISSING | On U receiver, call `is_login_approval_required_for_user("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G08-D | MISSING | On D receiver, call `is_login_approval_required_for_user("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G09-U | MISSING | On U receiver, call `approve_login("fixture-user")`; expect lifecycle abort. |
| APP-AUTH-G09-D | MISSING | On D receiver, call `approve_login("fixture-user")`; expect lifecycle abort. |
| APP-AUTH-G10-U | MISSING | On U receiver, call `revoke_login_approval("fixture-user")`; expect lifecycle abort. |
| APP-AUTH-G10-D | MISSING | On D receiver, call `revoke_login_approval("fixture-user")`; expect lifecycle abort. |
| APP-AUTH-G11-U | MISSING | On U receiver, call `is_login_approved("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G11-D | MISSING | On D receiver, call `is_login_approved("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G12-U | MISSING | On U receiver, call `set_login_signal_output_file_descriptor(17)`; expect lifecycle abort. |
| APP-AUTH-G12-D | MISSING | On D receiver, call `set_login_signal_output_file_descriptor(17)`; expect lifecycle abort. |
| APP-AUTH-G13-U | MISSING | On U receiver, call `get_login_signal_output_file_descriptor(output)`; expect abort before changing output. |
| APP-AUTH-G13-D | MISSING | On D receiver, call `get_login_signal_output_file_descriptor(output)`; expect abort before changing output. |
| APP-AUTH-G14-U | MISSING | On U receiver, call `set_login_signal_token_timeout_seconds(60)`; expect lifecycle abort. |
| APP-AUTH-G14-D | MISSING | On D receiver, call `set_login_signal_token_timeout_seconds(60)`; expect lifecycle abort. |
| APP-AUTH-G15-U | MISSING | On U receiver, call `get_login_signal_token_timeout_seconds(output)`; expect abort before changing output. |
| APP-AUTH-G15-D | MISSING | On D receiver, call `get_login_signal_token_timeout_seconds(output)`; expect abort before changing output. |
| APP-AUTH-G16-U | MISSING | On U receiver, call `set_login_session_timeout_seconds(60)`; expect lifecycle abort. |
| APP-AUTH-G16-D | MISSING | On D receiver, call `set_login_session_timeout_seconds(60)`; expect lifecycle abort. |
| APP-AUTH-G17-U | MISSING | On U receiver, call `get_login_session_timeout_seconds(output)`; expect abort before changing output. |
| APP-AUTH-G17-D | MISSING | On D receiver, call `get_login_session_timeout_seconds(output)`; expect abort before changing output. |
| APP-AUTH-G18-U | MISSING | On U receiver, call `end_user_session("fixture-user")`; expect lifecycle abort. |
| APP-AUTH-G18-D | MISSING | On D receiver, call `end_user_session("fixture-user")`; expect lifecycle abort. |
| APP-AUTH-G19-U | MISSING | On U receiver, call `is_user_logged_in("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G19-D | MISSING | On D receiver, call `is_user_logged_in("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G20-U | MISSING | On U receiver, call `get_logged_in_usernames` with an initialized vector; expect lifecycle abort before vector mutation. |
| APP-AUTH-G20-D | MISSING | On D receiver, call `get_logged_in_usernames` with an initialized vector; expect lifecycle abort before vector mutation. |
| APP-AUTH-G21-U | MISSING | On U receiver, call `get_failed_login_count("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G21-D | MISSING | On D receiver, call `get_failed_login_count("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G22-U | MISSING | On U receiver, call `get_consecutive_failed_login_count("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G22-D | MISSING | On D receiver, call `get_consecutive_failed_login_count("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G23-U | MISSING | On U receiver, call `get_last_failed_login_ip_address("fixture-user", output)` with an initialized string output; expect abort before changing it. |
| APP-AUTH-G23-D | MISSING | On D receiver, call `get_last_failed_login_ip_address("fixture-user", output)` with an initialized string output; expect abort before changing it. |
| APP-AUTH-G24-U | MISSING | On U receiver, call `get_last_failed_login_timestamp("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G24-D | MISSING | On D receiver, call `get_last_failed_login_timestamp("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G25-U | MISSING | On U receiver, call `get_last_successful_login_ip_address("fixture-user", output)` with an initialized string output; expect abort before changing it. |
| APP-AUTH-G25-D | MISSING | On D receiver, call `get_last_successful_login_ip_address("fixture-user", output)` with an initialized string output; expect abort before changing it. |
| APP-AUTH-G26-U | MISSING | On U receiver, call `get_last_successful_login_timestamp("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G26-D | MISSING | On D receiver, call `get_last_successful_login_timestamp("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G27-U | MISSING | On U receiver, call `get_login_session_client_ip_address("fixture-user", output)` with an initialized string output; expect abort before changing it. |
| APP-AUTH-G27-D | MISSING | On D receiver, call `get_login_session_client_ip_address("fixture-user", output)` with an initialized string output; expect abort before changing it. |
| APP-AUTH-G28-U | MISSING | On U receiver, call `get_login_session_timestamp("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G28-D | MISSING | On D receiver, call `get_login_session_timestamp("fixture-user", output)`; expect abort before changing output. |
| APP-AUTH-G29-U | MISSING | On U receiver, call `login_user` with fixture username/password, loopback test address, initialized string output, and `FT_FALSE` result; expect abort before output mutation. |
| APP-AUTH-G29-D | MISSING | On D receiver, call `login_user` with fixture username/password, loopback test address, initialized string output, and `FT_FALSE` result; expect abort before output mutation. |
| APP-AUTH-G30-U | MISSING | On U receiver, call `login_with_signal` with fixture username/code, loopback test address, initialized string output, and `FT_FALSE` result; expect abort before output mutation. |
| APP-AUTH-G30-D | MISSING | On D receiver, call `login_with_signal` with fixture username/code, loopback test address, initialized string output, and `FT_FALSE` result; expect abort before output mutation. |
| APP-AUTH-G31-U | MISSING | On U receiver, call `request_login_signal_one_time_password("fixture-user")`; expect lifecycle abort. |
| APP-AUTH-G31-D | MISSING | On D receiver, call `request_login_signal_one_time_password("fixture-user")`; expect lifecycle abort. |
| APP-AUTH-G32-U | MISSING | On U receiver, call `authenticate_login_signal_one_time_password` with fixture username/code and `FT_FALSE` output; expect abort before changing output. |
| APP-AUTH-G32-D | MISSING | On D receiver, call `authenticate_login_signal_one_time_password` with fixture username/code and `FT_FALSE` output; expect abort before changing output. |
| APP-AUTH-G33-U | MISSING | On a fresh U receiver, call `is_initialised()` and assert `FT_FALSE` without abort. |
| APP-AUTH-G33-D | MISSING | On a D receiver, call `is_initialised()` and assert `FT_FALSE` without abort. |

## Initialization, destruction, and transfer modes

| ID | Status | One-test behavior |
|---|---|---|
| APP-AUTH-L01 | MISSING | Call `destroy()` on a fresh U service; assert success and `is_initialised() == FT_FALSE`. |
| APP-AUTH-L02 | MISSING | Call `initialize(const application_settings&)` using an uninitialized settings source; assert lifecycle abort and no initialized service. |
| APP-AUTH-L03 | MISSING | Call `initialize(const application_settings&)` using a destroyed settings source; assert the destroyed-state lifecycle diagnostic and abort. The current call reports the uninitialized state for both invalid sources. |
| APP-AUTH-L04 | MISSING | Call `initialize(settings)` on a successfully initialized service; assert lifecycle abort and that its existing user/configuration remains usable after the death fixture. |
| APP-AUTH-L05 | MISSING | Call the path overload `initialize(root, relative)` on an initialized service. Assert lifecycle abort before building the temporary settings. |
| APP-AUTH-L06 | MISSING | Destroy the service, then initialize the same object from valid settings for a different private database. Verify the new settings and data are used and the old registry is absent. This resolves provisional APP-L8b. |
| APP-AUTH-L07 | MISSING | Copy-initialize a distinct service from a live source into a U receiver; assert copied configuration/data and unchanged source. |
| APP-AUTH-L08 | MISSING | Copy-initialize from a live source into a D receiver; assert copied configuration/data and unchanged source. |
| APP-AUTH-L09 | MISSING | Copy-initialize from a live source into an I receiver; assert replacement with copied state and unchanged source. |
| APP-AUTH-L10 | MISSING | Copy-initialize from an uninitialized source into an initialized destination; assert source-state abort occurs before the destination is destroyed. |
| APP-AUTH-L11 | MISSING | Self-copy-initialize an initialized service; assert success and continued access to its existing data. |
| APP-AUTH-L12 | MISSING | Copy-initialize a D destination from a destroyed source; assert destination remains D. |
| APP-AUTH-L13 | MISSING | Copy-initialize a U destination from a destroyed source; assert destroyed destination and unchanged destroyed source. Current `initialize_from_copy` calls no-op `destroy()` and leaves the destination uninitialized. |
| APP-AUTH-L14 | MISSING | Copy-initialize an I destination from a destroyed source; assert successful propagation to D. |
| APP-AUTH-L15 | MISSING | Move-initialize a distinct service from an uninitialized source into an initialized destination; assert source-state abort before destination destruction. |
| APP-AUTH-L16 | MISSING | Call explicit `move(source)` with an uninitialized source and initialized destination; assert the same source-state abort and destination preservation. |
| APP-AUTH-L17 | MISSING | Move-initialize a distinct live source into a D destination; assert service state/data transfer, source D state, and successful source reinitialization. |
| APP-AUTH-L18 | MISSING | Move-initialize a distinct live source into an I destination; assert old destination replacement, transferred data, and source D state. |
| APP-AUTH-L19 | MISSING | Call explicit `move(source)` from a live source into a D destination; assert state/data transfer and source D state. |
| APP-AUTH-L20 | MISSING | Call explicit `move(source)` from a live source into an I destination; assert old destination replacement, transferred data, and source D state. |
| APP-AUTH-L21 | MISSING | Move-initialize a distinct service from a destroyed source into a U destination; assert destination D and source remains D. |
| APP-AUTH-L22 | MISSING | Move-initialize a distinct service from a destroyed source into a D destination; assert destination D and source remains D. |
| APP-AUTH-L23 | MISSING | Move-initialize a distinct service from a destroyed source into an I destination; assert destination D and source remains D. |
| APP-AUTH-L24 | MISSING | Self move-initialize an initialized service via `initialize(std::move(service))`; assert no-op success and continued usability. |
| APP-AUTH-L25 | MISSING | Call explicit `move` with a destroyed source and fresh destination. Assert successful destroyed-state propagation. |
| APP-AUTH-L26 | MISSING | Call explicit `move` with a destroyed source and destroyed destination. Assert successful stable destroyed state. |
| APP-AUTH-L27 | MISSING | Call explicit `move` with a destroyed source and live destination. Assert release of the destination's prior owners and destroyed state. |
| APP-AUTH-L28 | MISSING | Call the rvalue initializer on a fresh destination with a live source. Assert successful ownership transfer and destroyed source. The existing successful move test calls the separately public explicit move. |
| APP-AUTH-L29 | MISSING | After destroying a service, reinitialize it through the public path overload with a different fixture database. Verify usable new data and cleanup of the prior state. |

## Reconciliation and counts

The public guard sweep found 32 guarded operational methods in the implementation. Each is paired with U and D receiver states above; the additional two G33 rows cover the public state query, which must be safe and false in either non-initialized state. The file-wide tests provide many successful initialized operations but no systematic U/D guard matrix. Internal helpers such as key builders, hashing/record formatting, and private storage helpers are deliberately excluded; existing ownership tests call some of these on a default service, and they are not public lifecycle entry points.

The settings source-state cases are distinct from the service receiver state. The root/relative empty-string cases remain APP-SET-O01/O02 in the existing ledger, and path escape/absolute cases are covered already. APP-L8a retains the repeat-destroy case. The provisional APP-L8b is resolved by APP-AUTH-L06.

**Count.** 95 additional lifecycle cases, comprising 66 receiver/state-query cases and 29 initialization or transfer cases. Existing-body corrections and nested resource failure cases are tracked separately.
