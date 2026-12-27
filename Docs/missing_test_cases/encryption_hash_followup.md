# Encryption hash and HMAC follow-up

[Encryption hash draft registrations](encryption_hash_drafts.md) are awaiting compilation and execution. The original audit follows.

Existing [hash vectors](../../Test/Test/test_encryption_vectors.cpp), [hash and streaming cases](../../Test/Test/test_encryption_hash_algorithms.cpp), and [provider setup cases](../../Test/Test/test_encryption_provider_setup.cpp) contain independent known-answer and normal-operation assertions. The root [test graph](../../mk/global_test_graph.mk) discovers provider setup through its source wildcard; the legacy per-module group does not name that file. OpenSSL-dependent bodies remain conditional. The cases below preserve the existing provider and use fixed local data.

| ID | Independent case | Exact assertion |
|---|---|---|
| ENC-H01 | SHA-1 null nonempty input | Prefill a 20-byte digest with a sentinel, call with null data and length one, then verify all digest bytes are cleared. |
| ENC-H02 | SHA-256 null nonempty input | Use the Encryption SHA-256 entry point, with a seeded 32-byte digest. Verify fail-closed output for null data with positive length. The other Crypto module's invalid-input tests do not cover this wrapper. |
| ENC-H03 | SHA-1 null output | Use a normal valid input and a null digest. Verify the call safely declines output work. |
| ENC-H04 | SHA-256 null output | Use a normal valid input and a null digest. Verify the call safely declines output work. |
| ENC-H05 | SHA3-256 null digest | Pass valid data with only the digest null. Require FT_ERR_INVALID_POINTER. |
| ENC-H06 | SHA3-256 null nonempty input | Use null data with positive length and a seeded writable digest. Require FT_ERR_INVALID_POINTER and unchanged digest. |
| ENC-H07 | SHA3-512 null digest | Pass valid data with only the digest null. Require FT_ERR_INVALID_POINTER. |
| ENC-H08 | SHA3-512 null nonempty input | Use null data with positive length and a seeded writable digest. Require FT_ERR_INVALID_POINTER and unchanged digest. |
| ENC-H09 | BLAKE2b null digest | Pass valid data with only the digest null. Require FT_ERR_INVALID_POINTER. |
| ENC-H10 | BLAKE2b null nonempty input | Use null data with positive length and a seeded writable digest. Require FT_ERR_INVALID_POINTER and unchanged digest. |
| ENC-H11 | BLAKE2s null digest | Pass valid data with only the digest null. Require FT_ERR_INVALID_POINTER. |
| ENC-H12 | BLAKE2s null nonempty input | Use null data with positive length and a seeded writable digest. Require FT_ERR_INVALID_POINTER and unchanged digest. |
| ENC-H13 | SHA3-256 known answer at 135 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H14 | SHA3-256 known answer at 136 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H15 | SHA3-256 known answer at 137 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H16 | SHA3-512 known answer at 71 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H17 | SHA3-512 known answer at 72 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H18 | SHA3-512 known answer at 73 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H19 | BLAKE2b known answer at 127 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H20 | BLAKE2b known answer at 128 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H21 | BLAKE2b known answer at 129 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H22 | BLAKE2s known answer at 63 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H23 | BLAKE2s known answer at 64 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H24 | BLAKE2s known answer at 65 bytes | Use a fixed bounded input and compare the entire required digest with independently recorded constants. |
| ENC-H25 | BLAKE2b zero digest length | Use writable seeded storage with requested output length zero. Require FT_ERR_INVALID_ARGUMENT and unchanged bytes. |
| ENC-H26 | BLAKE2b overlong digest | Use writable seeded storage of 65 bytes and request that length. Require FT_ERR_INVALID_ARGUMENT and unchanged bytes. |
| ENC-H27 | BLAKE2s zero digest length | Use writable seeded storage with requested output length zero. Require FT_ERR_INVALID_ARGUMENT and unchanged bytes. |
| ENC-H28 | BLAKE2s overlong digest | Use writable seeded storage of 33 bytes and request that length. Require FT_ERR_INVALID_ARGUMENT and unchanged bytes. |
| ENC-H29 | HMAC single-shot null key with nonzero length | With valid data and seeded digest output, require a safe no-op preserving output. |
| ENC-H30 | HMAC single-shot null output | Use valid key and data with a null output. Verify the call safely declines provider output work. |

The provider setup body already checks the single-shot HMAC no-op for null nonempty input and a writable digest. Keep that existing assertion. The [stream lifecycle follow-up](encryption_hmac_stream_followup.md) owns the formerly grouped stream states. Native digest and MAC provider errors are in the [provider failure checklist](encryption_digest_provider_followup.md).

**Count.** 30 ordinary cases. Native Windows execution is pending.
