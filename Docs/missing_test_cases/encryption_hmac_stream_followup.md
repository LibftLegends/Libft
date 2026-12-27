# Streaming HMAC owner and provider failure cases

[Encryption hmac stream draft registrations](encryption_hmac_stream_drafts.md) are awaiting compilation and execution. The original audit follows.

The [public stream type](../../Modules/Encryption/encryption.hpp) owns two OpenSSL handles. The [implementation](../../Modules/Encryption/Encryption_hmac_sha256.cpp) currently releases them through a free cleanup helper and permits implicit shallow copying of the owner fields. Apply explicit lifecycle and noncopyable ownership under [AGENTS.md](../../AGENTS.md). Keep the [documented replace-on-success stream initializer](../../Modules/Encryption/README.md) usable by existing callers. The [provider setup body](../../Test/Test/test_encryption_provider_setup.cpp) proves successful replacement with an empty key, and the [streaming hash body](../../Test/Test/test_encryption_hash_algorithms.cpp) proves incremental known-answer agreement.

Use the [native lifecycle child fixture](errno_diagnostic_cases.md) for all abort assertions. U denotes a default uninitialized stream and D denotes a finalized or explicitly cleaned-up stream whose object remains alive. For provider failures scope the injected return to one actual provider call and record allocations and real free calls before judging cleanup.

| ID | Independent case and expected result |
|---|---|
| ENC-HS-01 | Default construct the owner. Verify U, both provider handles empty and no provider allocation. |
| ENC-HS-02 | Leave scope while U. Require no provider call, abort or cleanup of another owner. |
| ENC-HS-03 | Leave scope after explicit initialization and a valid MAC update. Require the context and provider handle each released once without manual cleanup. |
| ENC-HS-04 | Leave scope after explicit cleanup. Require no repeated release of either native handle. |
| ENC-HS-05 | Call cleanup on U. Verify it preserves U and performs no provider calls. |
| ENC-HS-06 | Call cleanup again on D. Verify it preserves D and performs no provider calls. |
| ENC-HS-07 | Explicitly clean up an initialized stream. Observe both native releases exactly once and D state. |
| ENC-HS-08 | Finalize a valid active stream. Verify the digest and exact provider releases and D state. This lifecycle check extends the existing known-answer outcome. |
| ENC-HS-09 | Initialize a D stream after explicit cleanup. Verify a new known-answer operation succeeds with independent message input. |
| ENC-HS-10 | Reuse the same stream after successful finalization without calling cleanup again. Verify its next digest comes from new input only. |
| ENC-HS-11 | Pass a U stream to update with valid nonempty data. Require argument lifecycle abort. |
| ENC-HS-12 | Pass a U stream to final with valid seeded digest storage. Require argument lifecycle abort before any output write. |
| ENC-HS-13 | Pass an explicitly cleaned-up D stream to update. Require argument lifecycle abort. |
| ENC-HS-14 | Pass an explicitly cleaned-up D stream to final. Require argument lifecycle abort before writing the digest. |
| ENC-HS-15 | Update a D stream immediately after successful finalization. Require argument lifecycle abort. |
| ENC-HS-16 | Finalize a D stream again immediately after successful finalization. Require argument lifecycle abort and preserved caller output before abort. |
| ENC-HS-17 | Reject a null key with nonzero length during initial U setup. Require FT_ERR_INVALID_ARGUMENT and no provider acquisition. |
| ENC-HS-18 | Reject a null key with nonzero length during replacement of a valid active stream. Require FT_ERR_INVALID_ARGUMENT and the old accumulated MAC message remains usable. |
| ENC-HS-19 | For an I stream, pass null data with positive length to update. Require FT_ERR_INVALID_ARGUMENT and successful continuation with known ordinary data. |
| ENC-HS-20 | For an I stream, pass null data with zero length. Require success and unchanged digest for the ongoing message. |
| ENC-HS-21 | For an I stream, request finalization with null digest. Require FT_ERR_INVALID_ARGUMENT before provider finalization and a successful retry. |
| ENC-HS-22 | For an I stream, pass real writable short output storage and length 31. Require FT_ERR_INVALID_ARGUMENT and unchanged sentinel, then finalize normally. |
| ENC-HS-23 | Finalize into a writable digest range larger than 32 bytes. Verify all 32 digest bytes and unchanged suffix. |
| ENC-HS-24 | During first setup, fail only EVP_MAC_fetch. Require FT_ERR_INTERNAL, D state, and no context allocation or release. |
| ENC-HS-25 | Permit fetch, then fail EVP_MAC_CTX_new. Require FT_ERR_NO_MEMORY and release of the fetched provider before return. |
| ENC-HS-26 | Permit fetch and context allocation, then fail EVP_MAC_init. Require FT_ERR_INITIALIZATION_FAILED and one release of each resource. |
| ENC-HS-27 | With a real active stream, fail provider fetch during attempted replacement. Require FT_ERR_INTERNAL and old message and handles still usable. |
| ENC-HS-28 | With a real active stream, fail context allocation during attempted replacement. Require FT_ERR_NO_MEMORY, staged provider freed once and old stream unchanged. |
| ENC-HS-29 | With a real active stream, fail provider initialization during attempted replacement. Require old stream ownership intact and both new staged handles released. |
| ENC-HS-30 | Fail the actual provider update on a bounded active message. Require FT_ERR_INTERNAL, no successful digest from the failed operation and a clean new operation after reconfiguration. |
| ENC-HS-31 | Fail the provider final call using writable seeded digest storage. Require FT_ERR_INTERNAL and no published partially computed digest. Verify cleanup and a successful new stream operation. |
| ENC-HS-32 | With a valid active stream, report a wrong digest size after bounded provider finalization. Require FT_ERR_INTERNAL and untouched caller output. Verify the temporary digest cannot be mistaken for a successful output. |

Use compile-time checks for deleted owner copy construction and assignment. They are separate from runtime FT_TEST totals. Native Windows compilation and the OpenSSL fault selectors are pending.

**Count.** 32 independent cases (22 lifecycle or ownership and 10 ordinary). Lifecycle or ownership cases are ENC-HS-01–16 and ENC-HS-24–29. Existing reference vectors remain evidence only.
