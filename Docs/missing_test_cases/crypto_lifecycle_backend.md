# Crypto lifecycle and backend method census

[Crypto backend draft registrations](crypto_backend_drafts.md) are awaiting compilation and execution. The original audit follows.

[Crypto sha256 draft registrations](crypto_sha256_drafts.md) are awaiting compilation and execution. The original audit follows.

The [broader Crypto review](crypto_module_review.md) gives the current module totals. Its SHA and backend follow-ups replace the listed lifecycle holds with exact guard or state regressions. The [session follow-up](crypto_session_followup.md) credits CRY-O04 as covered and splits CRY-O05 into specific output-range checks.

Source-only defensive audit of the two Crypto lifecycle classes and the public `crypto_network_backend` adapter. I compared the prior grouped CRY rows in `tmp/libft_perf_review/missing-tests-count-codec.md` with registered `FT_TEST` bodies across `Libft/Test/Test/test_crypto_*.cpp`; filenames alone are not coverage. `Libft/AGENTS.md` lifecycle rules apply. No code/tests/builds were changed or run. This records ordinary correctness and deterministic failure paths only; it does not propose exploit or vulnerability reproduction.

## `crypto_sha256` lifecycle reconciliation

| ID | Status | Method/state/site | Exact assertion / evidence |
|---|---|---|---|
| CRY-L01 | HOLD | `crypto_sha256.update` on fresh uninitialized instance | `test_crypto_sha256.cpp::test_crypto_sha256_lifecycle_and_invalid_calls` asserts `FT_ERR_NOT_INITIALISED`. AGENTS lifecycle rules require the guard to abort absent an exception; retain this body as source/contract mismatch evidence, not coverage. |
| CRY-L02 | COVERED | `initialize`, then update/final | Same body checks initialize success, null with positive length rejects, null with zero length succeeds, and final succeeds. |
| CRY-L03 | COVERED | `final` terminal state wipe | Same body asserts `test_state_is_wiped()` after final. This row covers the wipe observation only. |
| CRY-L04 | COVERED | `destroy` after final | Same body asserts success. |
| CRY-L05 | PROVISIONAL | Construction/init/destroy exact private state values | Header fields are private; existing body checks API behavior/wiped predicate but not numeric lifecycle-state transitions. The test-only method does not expose exact state. Hold until the supported Crypto test seam/contract for exact state assertions is established. |
| CRY-L06 | MISSING | `initialize` after successful `destroy` | Existing lifecycle body ends after destroy. Add one direct reinitialize, known digest, final and wiped-state assertion. Source `crypto_primitives.cpp::initialize` permits any non-initialized state. |
| CRY-L07 | MISSING | `move` from initialized SHA context | No registered Crypto FT_TEST calls `crypto_sha256::move`. Initialize/update source, move into destination, assert source wiped/non-initialized and destination final matches one-shot digest; assert source reinitializes. `crypto_primitives.cpp::move` validates initialized source and destroys it after transfer. |
| CRY-L08 | HOLD | `move` with uninitialized source | No direct move test. Source currently returns `FT_ERR_INVALID_STATE`; AGENTS requires lifecycle abort for uninitialized move sources. Do not prescribe return-code assertions until contract/source is resolved. |
| CRY-L09 | HOLD | `crypto_sha256.final` on fresh uninitialized instance | Same lifecycle test asserts `FT_ERR_NOT_INITIALISED`; no Crypto exception to the AGENTS abort rule was found. |
| CRY-L10 | HOLD | `crypto_sha256.final` after finalization | Existing lifecycle test asserts return code `FT_ERR_NOT_INITIALISED`; lifecycle destroyed-state use is not documented as a Crypto exception. |
| CRY-L11 | HOLD | `crypto_sha256.update` after finalization | Existing lifecycle test asserts return code `FT_ERR_NOT_INITIALISED`; lifecycle destroyed-state use is not documented as a Crypto exception. |

## `crypto_network_backend` lifecycle

`crypto_network_backend.hpp` declares initialize/destroy/move/swap and fixed-size key storage; its only current registered bodies are `test_crypto_network_backend_wipe_rejects_null` and `..._wipe_clears_buffer` (`test_crypto_network_backend.cpp`). Neither calls lifecycle or any other adapter method. `test_is_wiped()` is available in test builds.

| ID | Status | Method/state/site | Exact assertion / fixture |
|---|---|---|---|
| CRY-BL01 | MISSING | `initialize(nullptr, 32)` from uninitialized | Assert `FT_ERR_INVALID_ARGUMENT`; `crypto_network_backend.cpp::initialize` null guard. No backend body exists. |
| CRY-BL02 | MISSING | `initialize(valid_key, 31)` from uninitialized | Assert `FT_ERR_INVALID_ARGUMENT`; the wrong-size guard is distinct from null. |
| CRY-BL03 | HOLD | `initialize(valid_key, 32)` then second initialize | No body. Source returns `FT_ERR_ALREADY_INITIALISED`; AGENTS says initialize on initialized state aborts unless a documented exception applies. No Crypto exception was found. Hold the duplicate-initialize expectation as contract/source mismatch. |
| CRY-BL04-U | MISSING | `destroy` on uninitialized object | Assert success and `test_is_wiped()`; `crypto_network_backend.cpp::destroy` explicitly treats uninitialized as no-op success. No backend lifecycle body exists. |
| CRY-BL04-D | MISSING | `destroy` on already destroyed object | First initialize/destroy; second destroy returns success and key remains wiped. This is the independent destroyed-state no-op branch. |
| CRY-BL05 | MISSING | `destroy` on initialized object clears key | Initialize with key, destroy, assert success and `test_is_wiped()`. Inactive operation behavior is tracked separately below. |
| CRY-BL06 | MISSING | Reinitialize after destroy | Destroy initialized backend, initialize with a second key, then seal/open successfully; source permits reinitialization from destroyed state. |
| CRY-BL07 | MISSING | `move` initialized source into destination | Assert success, source wiped, destination seals/opens with original key, then source reinitializes. Source transfers key then calls destroy. |
| CRY-BL08 | HOLD | `move` with uninitialized source | Source returns `FT_ERR_INVALID_STATE`, but AGENTS requires lifecycle abort for an uninitialized move source. No Crypto exception was found; do not count a return-code test until contract/source is resolved. |
| CRY-BL09 | MISSING | `swap` exchanges initialized key material | Distinct initialized backend keys; swap and verify each by cross-opening corresponding known ciphertext/tag; assert return success. There is no direct swap test; `swap` unconditionally exchanges key bytes and wipes its stack temporary. |
| CRY-BL10 | HOLD | `seal` after destroy | Source returns false before touching caller outputs when backend is destroyed. No documented lifecycle exception specifies false as the expected destroyed-state guard; treat as source/contract mismatch pending resolution. |
| CRY-BL11 | HOLD | `open` after destroy | Same uncertainty for destroyed-state `open`; source returns false before AEAD dispatch. Keep separate from `seal`, because methods have independent public outputs. |

## Public backend operations

The following are distinct public adapter responsibilities. Existing primitive/session tests exercise the callees directly, not the backend methods. The current two backend FT_TEST bodies test only `wipe`; they do not prove forwarding or adapter lifecycle guards.

| ID | Status | Method/state/site | Exact assertion / available fixture |
|---|---|---|---|
| CRY-BO01 | MISSING | `derive_session_keys` valid CLIENT/SERVER roles | Call through two initialized backend objects or one object; assert client send equals server receive and vice versa. Existing `test_crypto_session_directional_keys_and_key_updates` proves the free function only. |
| CRY-BO02 | MISSING | `derive_session_keys` invalid enum role | Pass an out-of-range enum and sentinel all outputs; assert `FT_ERR_INVALID_ARGUMENT` and unchanged outputs. Adapter rejects invalid role before dispatch (`crypto_network_backend.cpp::derive_session_keys`). |
| CRY-BO03 | MISSING | `derive_key_update` forwarding | Assert known valid input returns success and same result as free function; existing session test exercises only `crypto_derive_key_update`. |
| CRY-BO04 | MISSING | `public_key` forwarding | Assert backend method produces the same public key as `crypto_x25519_public_key`; existing RFC and differential tests call free API only. |
| CRY-BO05 | MISSING | `sha256` forwarding | Assert backend method digest matches known SHA-256 vector; existing SHA tests call free API / class. |
| CRY-BO06 | MISSING | `hmac_sha256` forwarding | Assert backend method matches a known HMAC vector; existing HMAC tests call free API only. |
| CRY-BO07 | MISSING | `random_bytes` test-provider failure | Seed deterministic provider, set `crypto_test_random_fail_next()`, call backend method, assert `FT_ERR_IO` and zeroed requested output (the underlying random path wipes output). Existing random failure tests target `crypto_random_bytes` directly; clear provider before assertions/exit. |
| CRY-BO08 | COVERED | `wipe(nullptr, 1)` | `test_crypto_network_backend.cpp::test_crypto_network_backend_wipe_rejects_null` asserts invalid argument. |
| CRY-BO09 | COVERED | `wipe(buffer, sizeof(buffer))` | `...::test_crypto_network_backend_wipe_clears_buffer` checks each byte zero after success. |
| CRY-BO10 | MISSING | Initialized-backend `seal` known answer | Use the RFC 8439 AEAD key/nonce/plaintext fixture and assert adapter seal emits exact ciphertext and tag. Existing RFC test calls the free function only. |
| CRY-BO11 | HOLD | `seal` on uninitialized backend | Source returns false before AEAD dispatch; no documented Crypto exception or explicit false-return lifecycle policy found. Hold as source/contract mismatch. |
| CRY-BO12 | MISSING | `seal` allocation failure through adapter | Initialize backend and CMA failure controller; fail next allocation, assert false and empty ciphertext plus zeroed tag, then end controller and retry successfully. `test_crypto_primitives.cpp::test_crypto_aead_allocation_failure_clears_output` proves callee behavior only. |
| CRY-BO13 | MISSING | `open` allocation failure through adapter | Produce valid ciphertext, initialize output vector with sentinel, inject next CMA allocation failure, assert false and cleared plaintext while tag/ciphertext remain unchanged; existing `..._open_allocation_failure_releases_no_plaintext` tests the free function only. |
| CRY-BO14 | HOLD | `open` on uninitialized backend | Same unresolved inactive-state contract as seal, but distinct public method and output. |
| CRY-BO15 | MISSING | Initialized-backend `open` known answer | Feed the RFC 8439 ciphertext/tag to the adapter and assert the exact plaintext. Existing RFC test calls the free function only. |

## Standalone public primitive/session coverage

These are retained from grouped CRY-O rows so this supplement is self-contained. They do not duplicate the backend-wrapper rows above: the existing assertions call standalone Crypto primitives.

| ID | Status | Method/state/site | Exact assertion / evidence |
|---|---|---|---|
| CRY-O01 | COVERED | `crypto_sha256_hash` and incremental `crypto_sha256` across padding/block edges | `test_crypto_boundaries.cpp::test_crypto_sha256_length_boundaries_and_lifecycle` compares one-shot and incremental digests at lengths 1, 55, 56, 63, 64, 65, 127, 128, and 129. Its later post-final return-code assertion is recorded under the lifecycle source/contract hold above, not counted as coverage. |
| CRY-O02 | COVERED | `crypto_derive_session_keys` transcript, peer, and role binding | `test_crypto_session.cpp::test_crypto_session_binds_length_delimited_fields_peer_and_role` varies each input dimension and asserts send keys differ. Direction reversal is checked in `test_crypto_session_directional_keys_and_key_updates`. |
| CRY-O03 | COVERED | `crypto_derive_session_keys` output/output and input/output overlap rejection | `test_crypto_failure_paths.cpp::test_crypto_session_rejects_overlapping_buffers_without_mutation` checks two distinct overlap layouts return invalid argument and preserve output/input sentinels. This does not establish every pair in the implementation's overlap matrix. |
| CRY-O04 | MISSING | `crypto_derive_session_keys` rejects an invalid role and clears all four outputs | Pass valid nonoverlapping inputs/outputs and a cast out-of-range role; assert `FT_ERR_INVALID_ARGUMENT` and zeroed keys/IVs. `crypto_session.cpp::crypto_derive_session_keys` has an explicit enum guard and output cleanup. No FT_TEST body supplies an invalid role. |
| CRY-O05 | PROVISIONAL | Remaining `crypto_derive_session_keys` input/output alias pairs | Existing overlap body checks two layouts; source checks additional output/output and input/output pairs. Confirm intended distinct scenario granularity across the remaining alias matrix before counting a grouped gap. |

## Scope and counts

Prior grouped rows CRY-L01..L07 and CRY-O01..O04 are reconciled here against their actual bodies. CRY-O01..O03 have direct primitive/session assertions in the cited existing bodies; the invalid-role case is now a confirmed missing row (CRY-O04), while the remaining alias matrix is held provisional as CRY-O05. CRY-L05 remains provisional because exact private-state assertions lack an evidenced seam.

This focused ledger contains 43 IDs: Lifecycle 23 (10 MISSING, 3 COVERED, 1 PROVISIONAL, 9 HOLD); Other 20 (12 MISSING, 5 COVERED, 1 PROVISIONAL, 2 HOLD). The identifiers are CRY-L01..L11 (11), CRY-BL01..BL11 (12, with two CRY-BL04 subcases), CRY-BO01..BO15 (15), and CRY-O01..O05 (5). Totals: 22 MISSING, 8 COVERED, 2 PROVISIONAL, and 11 HOLD. Against the historical grouped Crypto census (11 rows: 2 MISSING, 7 COVERED, 2 PROVISIONAL), the exact accepted delta is **+20 MISSING**, +1 COVERED, and unchanged provisional count; held contract/source cases are not counted as accepted gaps. This ledger does not count Networking-owned transport behavior or Encryption module methods; the backend adapter is included because its class/API is declared and implemented by Crypto.

The supported ordinary deterministic failure seams are the test-only `crypto_test_random_*` provider (`crypto_test_hooks.hpp`) and the existing CMA failure controller used by AEAD allocation tests. No production/native provider failure is inferred. `crypto_network_backend` stores a fixed 32-byte key and has no allocator path during initialize/move/swap; do not propose allocator-failure cases for those methods.


