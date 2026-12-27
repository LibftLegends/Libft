# SHA-256 lifecycle and output cases

[Crypto sha256 draft registrations](crypto_sha256_drafts.md) are awaiting compilation and execution. The original audit follows.

The [incremental SHA-256 owner](../../Modules/Crypto/crypto_primitives.hpp) stores hash words, a partial block and length fields. Its [six direct registered cases](../../Test/Test/test_crypto_sha256.cpp) cover known answers, padding, chunked input, length rejection and wiping after finalization. The [boundary suite](../../Test/Test/test_crypto_boundaries.cpp) exercises additional split patterns. The [prior ledger](crypto_lifecycle_backend.md) records reinitialization after explicit destroy and successful move to a fresh destination as CRY-L06/07.

Use the [native lifecycle fixture](errno_diagnostic_cases.md) for all abort assertions. U denotes a default uninitialized context and D denotes a context explicitly destroyed or finalized while its C++ lifetime remains active. A narrowly scoped test-build observer can distinguish exact states without exposing hash material through a production API. Use ordinary public known-answer fixtures and bounded input.

| ID | Independent case and expected result |
|---|---|
| CRY-L01 | Update a U context with a valid byte. Require lifecycle abort before processing data. The existing lifecycle body currently expects a return code. |
| CRY-L05 | Default construct a context. Verify U and cleared storage using a test-only state observer and the existing wipe predicate. |
| CRY-L08 | With distinct U source and U destination, call explicit move. Require a source lifecycle abort. |
| CRY-L09 | Finalize a U context using a seeded valid digest destination. Require lifecycle abort before touching the destination. |
| CRY-L10 | Finalize a second time after successful finalization. Require lifecycle abort before touching the digest destination. |
| CRY-L11 | Update after successful finalization with a valid byte. Require lifecycle abort. |
| CRY-SH-01 | Initialize a previously initialized context containing a partial block. Require the duplicate-initialize abort before the prior hash state can be reset. |
| CRY-SH-02 | Finalize a D context that was explicitly destroyed without finalization. Require abort before writing the caller's digest. |
| CRY-SH-03 | Update an explicitly destroyed context with valid ordinary data. Require abort. |
| CRY-SH-04 | Destroy a U context. Require success, retention of U and cleared storage. |
| CRY-SH-05 | Destroy an explicitly D context. Require success without a second wipe or state change. |
| CRY-SH-06 | Initialize and update a context, then explicitly destroy it before finalization. Verify D and complete wipe of hash words, partial buffer and both length fields. |
| CRY-SH-07 | End the scope of an initialized context holding a partial block. Observe the wipe from inside the destructor while object storage is still valid. Require complete cleanup. |
| CRY-SH-08 | Initialize a successfully finalized context without an intervening explicit destroy, then compute an unrelated known digest. This checks successful reuse directly after finalization. |
| CRY-SH-09 | Use an initialized destination holding unrelated data and a distinct initialized source holding an incomplete block. Move over the destination, continue the source's message there and verify the independent digest. The source must be D and wiped. |
| CRY-SH-10 | Move an initialized source into a D destination. Require successful reuse and preservation of the source's buffered message. |
| CRY-SH-11 | Self-move an initialized context with buffered data. Require success and unchanged digest for the ongoing message. |
| CRY-SH-12 | Move from U into an initialized destination with buffered data. Require source abort before disposing of the receiver's hash state. |
| CRY-SH-13 | Move from U into a D destination. Require source abort. |
| CRY-SH-14 | Self-move a U context. Require source abort before the same-object shortcut. |
| CRY-SH-15 | Move a D source into U. Require success with D in both and wiped storage. |
| CRY-SH-16 | Move a D source into an initialized receiver. Require the receiver's old state wiped and D propagated. |
| CRY-SH-17 | Move a D source into a distinct D receiver. Require success with both states remaining D and wiped. |
| CRY-SH-18 | Self-move a D context. Require success and unchanged wiped D state. |
| CRY-SH-19 | Finalize a valid context with a null output. Require FT_ERR_INVALID_ARGUMENT and successful retry with the known digest of all previously staged data. |
| CRY-SH-20 | Reject a null input with positive length after recording a valid prefix. Follow with valid data and verify the digest reflects exactly the two valid updates. |
| CRY-SH-21 | Call the one-shot hash with valid input and a null digest. Require FT_ERR_INVALID_ARGUMENT. |

Move-source cases apply the explicit destroyed-source propagation rule in [AGENTS.md](../../AGENTS.md). Record the real state via the test-only observer rather than inferring that all wiped objects share a state. Before converting runtime guards, split the four inactive calls out of the existing mixed lifecycle body. Keep its valid and invalid-argument assertions. The boundary body's post-final check likewise needs to move to the dedicated CRY-L10 death case.

**Count.** 27 added cases, 24 lifecycle and three ordinary. Six rows promote IDs held by the previous ledger. Two existing bodies need outcome corrections. Native Windows execution is pending.
