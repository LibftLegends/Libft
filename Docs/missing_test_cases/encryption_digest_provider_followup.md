# Digest provider selection, errors and cleanup

[Encryption digest provider draft registrations](encryption_digest_provider_drafts.md) are awaiting compilation and execution. The original audit follows.

The [SHA-3](../../Modules/Encryption/Encryption_sha3.cpp) and [BLAKE2](../../Modules/Encryption/Encryption_blake2.cpp) implementations use separate stack-to-provider paths, each allocating and freeing a provider digest context. Their existing [registered vectors](../../Test/Test/test_encryption_hash_algorithms.cpp) use successful provider operations. The two variant wrappers in each family share their provider pipeline. These cases cover each stage once per pipeline rather than repeating identical failure code across variants. Use concrete independently scoped test-build selectors and bounded known inputs. Keep the existing provider and dependency configuration.

| ID | Independent case and expected result |
|---|---|
| ENC-DP-01 | For valid SHA3-256 input, report unavailable selected algorithm before native allocation. Require FT_ERR_INVALID_OPERATION, unchanged output and no context allocation. |
| ENC-DP-02 | For valid SHA3-256 input, deny the exact EVP_MD_CTX_new call. Require FT_ERR_NO_MEMORY and unchanged output. |
| ENC-DP-03 | Let SHA3-256 provider allocation succeed and deny EVP_DigestInit_ex. Require FT_ERR_INITIALIZATION_FAILED and one native context free. |
| ENC-DP-04 | Let SHA3-256 provider setup succeed and deny the nonempty data update. Require FT_ERR_INTERNAL, unchanged digest and one native context free. |
| ENC-DP-05 | Deny SHA3-256 provider finalization after bounded staged digest bytes. Require FT_ERR_INTERNAL, caller buffer preserved and one native context free. |
| ENC-DP-06 | Report a provider success with a wrong SHA3-256 output count using a bounded staging buffer. Require FT_ERR_INTERNAL, caller buffer preserved and one native context free. |
| ENC-DP-07 | For valid BLAKE2b input and length, report unavailable selected algorithm. Require FT_ERR_INVALID_OPERATION before native allocation. |
| ENC-DP-08 | For valid BLAKE2b input and length, deny the exact native context allocation. Require FT_ERR_NO_MEMORY and unchanged output. |
| ENC-DP-09 | Permit BLAKE2b provider allocation, then deny initialization. Require FT_ERR_INITIALIZATION_FAILED and one native context free. |
| ENC-DP-10 | Permit BLAKE2b provider setup, then deny the data update for nonempty input. Require FT_ERR_INTERNAL, unchanged digest and native context freed once. |
| ENC-DP-11 | Deny BLAKE2b finalization after bounded staged output. Require FT_ERR_INTERNAL, caller buffer preserved and one native context free. |
| ENC-DP-12 | Report successful BLAKE2b provider finalization with a wrong bounded output count. Require FT_ERR_INTERNAL, caller buffer preserved and one native context free. |
| ENC-DP-13 | Return provider failure from the single-shot HMAC operation after writing a bounded scratch prefix. Verify caller output remains unchanged and scratch containing the failed result is erased. |
| ENC-DP-14 | Report provider success in the one-shot HMAC operation with a wrong output count. Verify caller output remains unchanged and the temporary digest is erased. |

Use the local seam to verify output bytes are staged until the provider reports the expected length. The direct SHA-3/BLAKE2 functions currently pass the caller's output directly to finalization, so validating successful size happens after that output may have changed. The single-shot HMAC stages output already, but its scratch needs an explicit cleanup assertion. Verify one actual free for every successfully allocated context.

**Count.** 14 independent cases (four lifecycle or ownership, ENC-DP-02/03/08/09, and 10 ordinary). Native execution and the narrow provider seams are pending.
