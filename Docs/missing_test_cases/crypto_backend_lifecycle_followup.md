# Crypto backend lifecycle and forwarding

[Crypto backend draft registrations](crypto_backend_drafts.md) are awaiting compilation and execution. The original audit follows.

The [backend owner](../../Modules/Crypto/crypto_network_backend.hpp) stores a fixed-size key for seal and open. Its [two registered tests](../../Test/Test/test_crypto_network_backend.cpp) call the wipe helper only. The [existing audit](crypto_lifecycle_backend.md) covers the missing normal forwarding, repeated destroy and output allocation cases. This follow-up compares the [backend implementation](../../Modules/Crypto/crypto_network_backend.cpp) with its [lifecycle contract](../../AGENTS.md) and actual callers.

The random, wipe, hash, HMAC, public-key and key-derivation wrappers take their complete inputs directly and never read the instance's key or state. [The handshake](../../Modules/Networking/networking_handshake.cpp) uses those operations before key setup and during teardown. Preserve those calls by making the state-independent forwarding surface explicit. Seal and open require a keyed initialized owner. A successful seal or open can initialize the caller's output vector, as the normal standalone AEAD calls already do.

For ordinary `swap`, use one active receiver and vary only the other owner's state in argument cases. [Secure-channel rotation and move](../../Modules/Networking/networking_secure_channel.cpp) already exchange mixed states as part of staging and restoring keyed owners. Keep that transition available through an explicit lifecycle transfer path when ordinary swap is guarded. Do not initialize a dummy key just to pass the guard. Use the existing rotation and move tests to verify the migrated callers. No Networking transport behavior is added to the Crypto rollup.

Use the [native lifecycle fixture](errno_diagnostic_cases.md) for all abort assertions. U and D fixtures retain a live C++ object. Use disjoint bounded buffers and published ordinary known-answer fixtures for crypto operations.

| ID | Independent case and expected result |
|---|---|
| CRY-BL03 | Initialize twice with valid key inputs. Require abort at the owner lifecycle boundary before replacing the first key. |
| CRY-BL08 | Move from a distinct U backend into a U destination. Require source lifecycle abort. |
| CRY-BL10 | Call seal on D with valid buffers. Require lifecycle abort before updating output or tag. |
| CRY-BL11 | Call open on D with valid bounded ciphertext and output. Require lifecycle abort before decryption or output writes. |
| CRY-BO11 | Call seal on U with valid buffers. Require lifecycle abort before processing data. |
| CRY-BO14 | Call open on U with valid buffers. Require lifecycle abort before processing ciphertext. |
| CRY-BF-01 | Default construct the backend. Observe U and erased key storage through a test-only state observer. |
| CRY-BF-02 | End scope while an initialized backend owns its fixed-size key. Observe key erasure from inside destruction before object storage ceases to be valid. |
| CRY-BF-03 | Initialize a D backend with a valid non-null key pointer and an ordinary too-long length backed by a real byte array. Require FT_ERR_INVALID_ARGUMENT, retained D and erased key storage. |
| CRY-BF-04 | Initialize a D backend with null key and exact key length. Require FT_ERR_INVALID_ARGUMENT, retained D and erased key storage. |
| CRY-BF-05 | Move a live initialized backend over a distinct keyed initialized destination. Verify the destination now uses the source key, the former destination association is gone and the source is wiped and D. |
| CRY-BF-06 | Move from I into D. Verify the destination can perform a known-answer operation and the source becomes wiped and D. |
| CRY-BF-07 | Self-move on I. Verify the original key remains usable through a known-answer operation. |
| CRY-BF-08 | Move from a distinct U source over a keyed I destination. Require source abort before any receiver key erasure. |
| CRY-BF-09 | Move from a distinct U source into D. Require source abort. |
| CRY-BF-10 | Self-move on U. Require source abort before the identity bypass. |
| CRY-BF-11 | Move D into a distinct U destination. Require successful D propagation with erased key storage in both. |
| CRY-BF-12 | Move D into an initialized destination. Require old destination key erased and D in both. |
| CRY-BF-13 | Move D into a distinct D destination. Require successful no-key transfer with both still in D. |
| CRY-BF-14 | Self-move on D. Require success and erased D state. |
| CRY-BF-15 | Call ordinary swap on a U receiver with a distinct I argument. Require receiver abort before any state exchange. |
| CRY-BF-16 | Call ordinary swap on a D receiver with a distinct I argument. Require receiver abort before any state exchange. |
| CRY-BF-17 | Call ordinary swap on a keyed I receiver with a distinct U argument. Require argument abort before exchanging keys. |
| CRY-BF-18 | Call ordinary swap on a keyed I receiver with a distinct D argument. Require argument abort before exchanging keys. |
| CRY-BF-19 | Self-swap on I. Require success and the same usable key. |
| CRY-BF-21 | Seal with a valid keyed owner and U output vector. Verify successful initialization of the output and known ciphertext and tag. |
| CRY-BF-22 | Seal with a valid keyed owner and D output vector. Verify successful reinitialization of the output and known ciphertext and tag. |
| CRY-BF-23 | Open with a valid keyed owner and U output vector. Verify successful initialization and exact known plaintext. |
| CRY-BF-24 | Open with a valid keyed owner and D output vector. Verify successful reinitialization and exact known plaintext. |
| CRY-BF-25 | Seal with a keyed owner, valid U output vector and a null nonce. Require false, preserved U output state and zero tag. |
| CRY-BF-26 | Open with a keyed owner, valid D output vector and a null nonce. Require false and preserved D output state. |
| CRY-BF-27 | Call state-independent random forwarding without key installation using the deterministic provider, and verify exact requested extent and provider use. The earlier adapter case covers provider failure. |
| CRY-BF-28 | Call the wipe forwarding helper with a zero-length valid buffer through its state-independent surface. Require success and unchanged bytes. |

Use a preinitialized output for CRY-BO10/15 so their ordinary known-answer assertions remain separate from output initialization. Keep the existing backend wipe tests on the state-independent surface. For the earlier CRY-BO12/13 allocation failures, verify the denied request reaches actual output storage after a valid setup. Output-state queries and wipe predicates must not mask that failure or alter the evidence.

Use the existing [combined rotation and move cases](../../Test/Test/test_networking_secure_channel_rotation.cpp) to verify mixed-state staging through its normal entry points. The existing combined-rotation test already promotes the previous receive key, so it remains integration evidence rather than an extra Crypto case.

**Count.** 33 additional cases, 31 lifecycle or ownership and two ordinary. Six rows promote held prior IDs. Native Windows execution and the caller migration are pending.
