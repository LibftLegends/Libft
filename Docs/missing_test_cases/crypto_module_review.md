# Crypto module review

The [source and header manifest](../../mk/modules/Crypto.mk) defines the built module. The [module README](../../Modules/Crypto/README.md) defines the standalone primitives and keyed backend scope. The audit matched source paths to registered bodies, including the Crypto calls in [the RNG secure-bytes suite](../../Test/Test/test_rng_secure_bytes.cpp). The conditional OpenSSL and libsodium differential cases remain useful when their dependencies are present. The missing cases below use independent local known answers or deterministic fault fixtures.

| Area | Checklist | Change to accepted count | Lifecycle change |
|---|---|---:|---:|
| Earlier primitive and backend baseline | [Focused lifecycle and backend census](crypto_lifecycle_backend.md) and [stateless primitives](crypto_primitives_followup.md) | 24 | 10 |
| SHA-256 receiver and move states | [SHA-256 follow-up](crypto_sha256_lifecycle_followup.md) | +27 | +24 |
| Keyed backend lifecycle and forwarding | [Backend follow-up](crypto_backend_lifecycle_followup.md) | +33 | +31 |
| Cipher, MAC, AEAD and public-key argument cases | [Cipher follow-up](crypto_cipher_followup.md) | +27 | +3 |
| Internal HKDF labels and public extract | [HKDF follow-up](crypto_hkdf_labels_followup.md) | +12 | 0 |
| Session keys and key updates | [Session follow-up](crypto_session_followup.md) | +30 | 0 |
| Previously counted session invalid-role gap | [Existing failure-path assertion](../../Test/Test/test_crypto_failure_paths.cpp) | -1 | 0 |
| Entropy wrapper | [Random follow-up](crypto_random_followup.md) | +1 | 0 |
| **Current accepted total** | **129 net additional cases in this pass** | **153** | **68** |

- SHA-256 currently returns a status for inactive calls, and finalization clears the caller's digest before checking the receiver. The lifecycle cases require guarding the context before touching the destination. Destroyed-source propagation and ordinary successful moves have separate assertions. [SHA-256 follow-up](crypto_sha256_lifecycle_followup.md)
- The adapter's stateless forwarding is used during handshake setup and teardown. Keyed seal and open require an initialized receiver. Ordinary swap has a receiver and an argument contract, and secure-channel staging requires an explicit mixed-state transfer path to preserve behavior. [Backend follow-up](crypto_backend_lifecycle_followup.md)
- The optional native entropy failure checks reached through Crypto already verify error mapping and output wipe. Keep new native provider-call tests in their lower-level Compatibility ledger. Five new deterministic provider-hook tests are tracked separately as test support. [Random follow-up](crypto_random_followup.md)
- Five registered bodies need strengthening or correction. Two SHA-256 bodies currently expect inactive-call status returns. The low-order X25519 body checks rejection without asserting the seeded result is erased. The session and key-update bodies need assertions for their IV and other writable outputs. [SHA-256](crypto_sha256_lifecycle_followup.md), [cipher](crypto_cipher_followup.md), [session](crypto_session_followup.md)

CRY-P03 remains provisional for extract's invalid-input output policy. CRY-O05 is resolved by the individually listed rejection pairs. The SHA and backend lifecycle holds promoted here use the authoritative lifecycle contract. No production code, tests, build configuration or dependencies changed. Native Windows verification is pending.
