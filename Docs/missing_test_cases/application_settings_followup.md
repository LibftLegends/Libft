# Application settings follow-up

[Application settings transitions draft registrations](application_settings_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source and exact FT_TEST body inventory for `application_settings` arguments, setter/getter behavior, and allocation rollback. Reconciled against `application_lifecycle.md`, the Application README, `application_settings.hpp/.cpp`, `test_application_settings.cpp`, and `test_application_settings_lifecycle.cpp`. The existing operation-state matrix (APP-SET-G01–G17, each with uninitialized/destroyed receiver cases) and lifecycle IDs in `application_lifecycle.md` are referenced, not duplicated. No source, tests, builds, or rollups were changed or run.

## Independent missing cases

| ID | Status | One independent test case and assertion | Evidence / boundary |
|---|---|---|---|
| ASF-01 | MISSING | Initialize default settings and assert empty root, relative path, and key; default algorithm `aes-128-ecb-base64`; encryption and manual approval false; descriptor 1; token timeout 300; session timeout 28800. | Existing integration sets the path/key/flags/token timeout and does not check all initialized defaults. No direct default getter matrix exists. |
| ASF-02 | MISSING | Set a custom encryption algorithm name, read it back, and assert exact value. | No current test calls either algorithm-name getter or setter. |
| ASF-03 | MISSING | Set algorithm name to null; assert the getter reports the implementation's documented fallback name. | The source explicitly maps null to `aes-128-ecb-base64`; no body covers these setter inputs. |
| ASF-04 | MISSING | Set encryption key to null and assert the getter returns an empty key. | README describes an empty key as valid when encryption is disabled; source normalizes null to empty. No current body exercises the null setter argument. |
| ASF-05 | MISSING | Set session timeout to a positive non-default value and assert its getter returns that exact value. | Existing settings integration covers the token timeout setter/getter, but not the session timeout pair. |
| ASF-06 | MISSING | Set token timeout to zero; assert `FT_ERR_INVALID_ARGUMENT`, and a previously stored positive timeout remains unchanged. | Explicit `<= 0` guard; no current settings body tests invalid timeout input or its no-mutation result. |
| ASF-07 | MISSING | Set session timeout to zero; assert `FT_ERR_INVALID_ARGUMENT`, preserving a previously stored positive timeout. | Distinct public setter with the same guard; no current body exercises it. |
| ASF-08 | MISSING | `set_database_location` rejects null root, preserving both prior paths. | Source requires a non-null, non-empty root before staging. Existing body covers allocation rollback only (`APP-O1` is already covered), not root validation. |
| ASF-09 | MISSING | `set_database_location` rejects null relative path, preserving both prior paths. | Distinct relative-path guard; no body covers it. |
| ASF-10 | MISSING | Parameterized `initialize(root, relative, ...)` rejects null root and leaves the parent object destroyed after cleanup. | Wrapper first initializes, then delegates to `set_database_location`; on failure it calls `destroy()`. Assert `FT_ERR_INVALID_ARGUMENT` and destroyed state per the failed-initialization contract. Auth-service path tests do not exercise this settings overload. |
| ASF-11 | MISSING | Parameterized `initialize(root, relative, ...)` rejects null relative path and leaves the parent object destroyed after cleanup. | Same public overload, distinct input field and same explicit cleanup path. |
| ASF-12 | MISSING | Copy-initialize from a populated source and fail exactly while copying `_database_root_path`; assert `FT_ERR_NO_MEMORY`, destination destroyed/clean, source unchanged, and retry succeeds. | `initialize_from_copy` has a distinct allocation stage then invokes `destroy_partial_copy_state`; no settings copy-allocation body exists. Observe the selected call by field and preceding successful stages. A numeric allocation ceiling alone is insufficient if an earlier stage requests a larger buffer. |
| ASF-13 | MISSING | Copy-initialize and fail exactly while copying `_database_relative_path`; assert destroyed/clean destination, unchanged source, then successful retry. | Second string-copy stage; independent rollback branch in `initialize_from_copy`. |
| ASF-14 | MISSING | Copy-initialize and fail exactly while copying `_encryption_key`; assert destroyed/clean destination, unchanged source, then successful retry. | Third string-copy stage; independent rollback branch. |
| ASF-15 | MISSING | Copy-initialize and fail exactly while copying `_encryption_algorithm_name`; assert destroyed/clean destination, unchanged source, then successful retry. | Fourth string-copy stage; independent rollback branch. |
| ASF-16 | MISSING | Parameterized initialize fails during relative-path staging after root staging; assert `FT_ERR_NO_MEMORY`, destroyed/clean parent and successful retry. | Covers wrapper cleanup after the two-path setter's later allocation failure, distinct from `set_database_location` rollback on a live object. |
| ASF-17 | MISSING | Parameterized initialize fails while allocating a nonempty encryption key; assert `FT_ERR_NO_MEMORY`, destroyed/clean parent and successful retry. | Later wrapper failure stage after paths were committed to the temporary settings object; cleanup goes through `destroy()`. |
| ASF-18 | MISSING | Parameterized initialize fails while allocating a custom algorithm name; assert `FT_ERR_NO_MEMORY`, destroyed/clean parent and successful retry. | Later wrapper failure stage after paths and key have been set; distinct cleanup position. |
| ASF-19 | MISSING | Copy-initialize a fresh destination from a destroyed source and assert destination becomes destroyed. | `application_lifecycle.md` APP-SET-C04 covers only a preinitialized destination. On a fresh destination, current `destroy()` is a no-op and source branch leaves it uninitialized, conflicting with AGENTS destroyed-source propagation. Contract takes precedence; this row records the missing behavior/mismatch. |
| ASF-20 | MISSING | Copy-initialize an already initialized destination from a different live source; assert destination replaces all fields while source remains unchanged. | APP-SET-C01 covers copy into a fresh destination only; move into an initialized destination is covered by the existing move body. |
| ASF-21 | MISSING | Move a live settings source into a destroyed destination; assert destination receives values and source becomes destroyed. | Existing `test_application_settings_move_transfers_storage_without_allocating` uses an initialized destination. This separately covers the destroyed-destination state. |
| ASF-22 | MISSING | Set a nondefault algorithm name, then set the name to an empty string. Assert restoration of the default label. | Distinct non-null fallback input. |
| ASF-23 | MISSING | Set a negative login signal timeout. Assert invalid argument and preserve the positive prior value. | Separate from zero. |
| ASF-24 | MISSING | Set a negative session timeout. Assert invalid argument and preserve the positive prior value. | Separate from zero. |
| ASF-25 | MISSING | Pass an empty root to the live settings path setter. Verify both original paths survive. | Distinct from null root and service initialization. |
| ASF-26 | MISSING | Pass an empty relative path to the live settings path setter. Verify both original paths survive. | Distinct from null relative path and service initialization. |
| ASF-27 | MISSING | Initialize settings with an empty root and valid relative path. Assert invalid argument and destroyed state before retry. | Explicit settings overload. |
| ASF-28 | MISSING | Initialize settings with a valid root and empty relative path. Assert invalid argument and destroyed state before retry. | Explicit settings overload. |
| ASF-29 | MISSING | Fail replacement allocation in set_encryption_key. Verify exact error, unchanged prior key and subsequent successful replacement. | The current setter destroys its owned string before replacement is allocated. |
| ASF-30 | MISSING | Fail replacement allocation in set_encryption_algorithm_name. Verify exact error, unchanged prior name and successful retry. | A live receiver must retain usable configuration after allocation fails. |
| ASF-31 | MISSING | Read the configured root into a destroyed output string. Assert successful reinitialization and exact content. | The getter intentionally initializes output. Fresh output is used by existing callers. |
| ASF-32 | MISSING | Read the configured relative path into a destroyed output string. Assert successful reinitialization and exact content. | Separate intentional output initialization. |
| ASF-33 | MISSING | Read the configured key into a destroyed output string. Assert successful reinitialization and exact content with a fixture-only key. | Separate intentional output initialization. |
| ASF-34 | MISSING | Read the configured algorithm name into a destroyed output string. Assert successful reinitialization and the expected label. | Separate intentional output initialization. |
| ASF-35 | MISSING | Fail allocation while initializing the root getter's fresh output. Assert no memory, destroyed output and unchanged source before retry. | Exact getter output copy. |
| ASF-36 | MISSING | Fail allocation while initializing the relative path getter's fresh output. Assert no memory, destroyed output and unchanged source before retry. | Exact getter output copy. |
| ASF-37 | MISSING | Fail allocation while initializing the key getter's fresh output. Assert no memory, destroyed output and unchanged source before retry. | Use a fixture-only key. |
| ASF-38 | MISSING | Fail allocation while initializing the algorithm getter's fresh output. Assert no memory, destroyed output and unchanged source before retry. | Exact getter output copy. |
| ASF-39 | MISSING | Call default initialize on live settings. Assert lifecycle abort before replacing configuration. | Use the native child fixture. |
| ASF-40 | MISSING | Call parameterized initialize on live settings with valid arguments. Assert lifecycle abort through the delegated guard. | Use the native child fixture. |
| ASF-41 | MISSING | Move-initialize from a distinct fresh settings source and require lifecycle abort. | APP-SET-M02 tracks explicit move; this row checks the rvalue initializer independently. |
| ASF-42 | MISSING | Move-initialize from a distinct destroyed settings source into live destination. Require destroyed-state propagation and release of old destination data. | APP-SET-M01 tracks explicit move. |
| ASF-43 | MISSING | Move-initialize a fresh destination from a live source. Assert storage identity transfers and source is destroyed. | Separate rvalue entry point. |
| ASF-44 | MISSING | Move-initialize a destroyed destination from a live source. Assert successful reuse and source destruction. | Separate destination state. |
| ASF-45 | MISSING | Move-initialize a live destination from a different live source. Assert old destination release and ownership transfer. | Existing direct move test calls move, not the rvalue initializer. |
| ASF-46 | MISSING | Call explicit move with a fresh destination and a live source. Assert transferred values, source destruction and reinitialization. | Existing explicit move body starts with a live destination. |
| ASF-47 | MISSING | Self move-initialize live settings. Assert success and preservation of paths, flags and owned key. | Existing self-move uses the direct move helper. |

## Existing baseline cases and contract reconciliation

| Existing ID / behavior | Reconciled status | Evidence or decision |
|---|---|---|
| APP-SET-G01–G17, uninitialized/destroyed receiver guards | Retained MISSING, no duplicate rows here | `application_lifecycle.md` already lists all 34 setter/getter lifecycle-abort cases with valid ordinary arguments and sentinel outputs. |
| APP-O1 / path setter allocation rollback | COVERED | `test_application_settings_location_preserves_both_paths_when_allocation_fails` asserts both old paths survive. ASF-08/09 add only validation inputs. |
| APP-SET-C01 copy from live source into fresh destination; C02 self-copy; C03 uninitialized source; C04 destroyed source into initialized destination | Retained MISSING, no duplicates | These existing lifecycle rows are not repeated. ASF-19 and ASF-20 distinguish fresh destination after destroyed source and live-source replacement of an initialized destination. |
| APP-SET-M01/M02 destroyed/uninitialized source move | Retained MISSING, no duplicates | Existing source-state rows remain open; ASF-21 adds destination-state coverage only. |
| APP-SET-I01 default initializer allocation failure | Reclassify PROVISIONAL to MISSING under contract | Fail the default algorithm-name allocation; assert `FT_ERR_NO_MEMORY`, destroyed state, then retry and read the default algorithm. AGENTS requires partial initialization failure to end destroyed. Source currently cleans member strings but leaves parent state uninitialized. This is an existing baseline row, not a new count. |
| APP-L5a/L6a/L7a fresh/repeated destroy and destroy/reinitialize | Retained MISSING, no duplicates | Existing `application_lifecycle.md` rows cover these; settings tests do not directly destroy fresh/repeatedly or destroy then initialize a new configuration. |
| APP-SET-I01 and parameterized init failure cleanup | Distinct stages | ASF-16–18 fail after successful default initialization at path/key/custom-algorithm allocation. APP-SET-I01 is failure during the default initializer's own default algorithm allocation. |

## Replacement error and output contracts

The key and algorithm setters currently destroy their backing strings before a fallible replacement. The cases above require staged replacement so getters can still read a valid existing configuration after failure. The four settings string getters intentionally initialize their outputs. Tests for destroyed output require successful initialization and the corresponding allocation-failure cases require cleanup under the string lifecycle contract.

## Counts

| ID | Status | Test correction |
|---|---|---|
| ASF-48 | STRENGTHEN | In `test_application_settings_location_preserves_both_paths_when_allocation_fails`, observe the successful root copy and exact relative-path failure before checking rollback. |

**Count.** 47 new cases, including 31 lifecycle or ownership cases, and one existing-body correction. APP-SET-I01 moves from provisional to accepted separately, for 48 additional cases including 32 lifecycle or ownership.
