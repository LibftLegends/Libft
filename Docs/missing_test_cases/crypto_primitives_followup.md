# Crypto stateless primitives follow-up

[Crypto primitives draft registrations](crypto_primitives_drafts.md) are awaiting compilation and execution. The original audit follows.

Source-only inventory of `crypto_primitives.hpp` stateless hashing, HMAC, HKDF, and wipe APIs. Checked the public declarations and implementations against registered `FT_TEST` bodies in `Libft/Test/Test/test_crypto_*.cpp` and reconciled with `crypto_lifecycle_backend.md`. The lifecycle document already records SHA-256 reinitialization and successful move as missing rows (CRY-L06 and CRY-L07); they are not duplicated here. Existing SHA-256, RFC HMAC/HKDF, output-size, and null-input coverage is credited only where a registered assertion exists. No code/tests/build/rollup edits or test runs.

| ID | Status | Method/site | Exact FT_TEST specification |
|---|---|---|---|
| CRY-P01 | MISSING | `crypto_secure_wipe` zero-length buffer | Add `FT_TEST(test_crypto_secure_wipe_zero_length_is_noop)`: initialize a small byte array to a sentinel, call `crypto_secure_wipe(buffer, 0U)`, assert `FT_ERR_SUCCESS`, and assert every byte remains the sentinel. This covers the zero-iteration successful path distinct from the existing complete-buffer and null-positive-length cases. |
| CRY-P02 | MISSING | `crypto_hmac_sha256` null data with positive length | Add `FT_TEST(test_crypto_hmac_sha256_rejects_null_data_and_clears_digest)`: use a valid fixed key, set a 32-byte digest to `0xa5`, call `crypto_hmac_sha256(key, sizeof(key), ft_nullptr, 1U, digest)`, assert `FT_ERR_INVALID_ARGUMENT`, then assert all 32 digest bytes are zero. Existing failure coverage checks a null key with positive length and digest clearing, not this independent data argument guard. |
| CRY-P03 | PROVISIONAL | `crypto_hkdf_sha256_extract` invalid input and PRK output state | A deterministic test can pass `salt == ft_nullptr` with nonzero length and a sentinel PRK, assert `FT_ERR_INVALID_ARGUMENT`, and check whether the PRK remains unchanged. The implementation returns before writing output on argument rejection, but no public contract or existing test establishes whether invalid-input outputs must be preserved or wiped; settle that contract before counting this as a required case. |

No native fallback/provider case applies to these stateless primitives: the inspected hash, HMAC, HKDF, and wipe implementations have no runtime native backend dispatch. The existing deterministic vectors and validation cases use fixed local inputs and require no external dependency.

## Counts

This focused follow-up has 3 rows: 2 MISSING, 1 PROVISIONAL. The two already-listed SHA-256 lifecycle gaps are referenced above and are not included in these counts.
