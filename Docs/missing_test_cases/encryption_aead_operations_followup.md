# AEAD context operations and argument boundaries

[Encryption aead operations draft registrations](encryption_aead_operations_drafts.md) are awaiting compilation and execution. The original audit follows.

The [implementation](../../Modules/Encryption/Encryption_aead.cpp) tracks object lifetime separately from cipher configuration. The [registered direct tests](../../Test/Test/test_encryption_aead_copy_move.cpp) cover ordinary round trips, default-IV AES-128, nondefault IV configuration, oversized input and a null encrypt tag at finalization. Each row below targets a different operation or state. Use valid fixed local inputs apart from the one varied argument.

| ID | Independent case | Exact expected outcome |
|---|---|---|
| ENC-AO-01 | Reject unsupported key size | Use a 17-byte key in an otherwise valid encrypt configuration. Require FT_ERR_UNSUPPORTED_TYPE before changing any prior active mode. |
| ENC-AO-02 | Reject missing key | Use a null key with supported size and valid IV. Require FT_ERR_INVALID_ARGUMENT and preserve the previously configured context. |
| ENC-AO-03 | Reject missing IV | Use a valid supported key and null IV with positive length. Require FT_ERR_INVALID_ARGUMENT before resetting an existing mode. |
| ENC-AO-04 | Reject empty IV | Use non-null IV storage and a zero requested count. Require FT_ERR_INVALID_ARGUMENT. |
| ENC-AO-05 | Unconfigured AAD update | Initialize the context owner and pass valid nonempty AAD before any cipher configuration. Require FT_ERR_INVALID_STATE. |
| ENC-AO-06 | Unconfigured data update | Initialize the owner and pass a valid input/output pair before installing a cipher. Require FT_ERR_INVALID_STATE, output untouched and a zero reported length. |
| ENC-AO-07 | Unconfigured finalize | Initialize the owner and supply valid tag storage before configuring a cipher. Require FT_ERR_INVALID_STATE and unchanged tag. |
| ENC-AO-08 | Unconfigured tag set | Initialize the owner and supply a valid tag before cipher configuration. Require FT_ERR_INVALID_STATE. |
| ENC-AO-09 | AAD null with nonzero length | Configure encryption, pass null AAD with positive length, and require FT_ERR_INVALID_ARGUMENT. A subsequent valid update must succeed within the same mode. |
| ENC-AO-10 | Data null with nonzero length | Use configured encryption and writable output with null input and nonzero count. Require FT_ERR_INVALID_ARGUMENT, zero reported length and unchanged output. |
| ENC-AO-11 | Zero-length data update with null buffers | Configure a valid stream. Require success and zero reported length, then verify the tag for the unchanged message. |
| ENC-AO-12 | Encrypting context does not accept a decrypt tag | Call set_tag with a correctly sized valid buffer on an encrypting context. Require FT_ERR_INVALID_OPERATION without disturbing a later encrypt finalization. |
| ENC-AO-13 | Reject missing tag on a configured decrypt context | Call set_tag with a null pointer and valid positive length. Require FT_ERR_INVALID_ARGUMENT followed by successful installation of a valid tag. |
| ENC-AO-14 | Reject zero tag length on configured decrypt context | Pass a writable tag with zero length. Require FT_ERR_INVALID_ARGUMENT and a valid tag can still be set afterward. |
| ENC-AO-15 | Reject tag length greater than 16 on configured decrypt context | Pass actual 17-byte storage and require FT_ERR_INVALID_ARGUMENT. |
| ENC-AO-16 | Reject zero tag length on configured encrypt finalization | Pass valid tag storage and zero count. Require FT_ERR_INVALID_ARGUMENT and subsequent valid finalization. |
| ENC-AO-17 | Reject oversized tag on configured encrypt finalization | Pass valid 17-byte storage and count 17. Require FT_ERR_INVALID_ARGUMENT before provider finalization. |
| ENC-AO-18 | Do not finalize the same operation twice | Finish one configured encryption correctly, then call finalize again with valid seeded tag bytes. Require FT_ERR_INVALID_STATE with those bytes unchanged. |
| ENC-AO-19 | Do not update after finalization | Finish a configured encryption, then submit an ordinary valid input to update without reconfiguring. Require FT_ERR_INVALID_STATE and zero reported length. |
| ENC-AO-20 | AES-192 GCM independent known answer | Use a published fixed key, IV and block. Verify exact ciphertext and tag under the supported 24-byte key path. |
| ENC-AO-21 | AES-256 GCM independent known answer | Use a published fixed key, IV and block. Verify exact ciphertext and tag under the supported 32-byte key path. |
| ENC-AO-22 | One-shot encrypt with empty payload | Use empty input/output spans and bounded nonempty AAD. Require success and compare the tag with a fixed local reference. |
| ENC-AO-23 | One-shot decrypt with empty ciphertext | Supply valid tag and nonempty AAD for an empty ciphertext. Pass null zero-length ciphertext and plaintext pointers and require success. |
| ENC-AO-24 | One-shot encryption rejects null tag output | Use valid key, IV, plaintext and ciphertext and positive tag length. Require false and unchanged ciphertext. |
| ENC-AO-25 | One-shot decrypt rejects null tag input | Use an otherwise valid known local decrypt fixture. Require false and leave seeded output unchanged before any decryption. |
| ENC-AO-26 | One-shot encryption rejects null nonempty plaintext | Use valid key, IV, output and tag. Require false and unchanged writable arrays. |
| ENC-AO-27 | One-shot encryption rejects null output for nonempty plaintext | Use valid plaintext and tag buffers. Require false without writing tag bytes. |
| ENC-AO-28 | One-shot decryption rejects null nonempty ciphertext | Use valid key, IV, tag and writable output. Require false with no output mutation before the operation starts. |
| ENC-AO-29 | One-shot decryption rejects null output for nonempty ciphertext | Use valid ciphertext and tag. Require false before starting native decryption. |
| ENC-AO-30 | Context payload lock failure | Enable thread safety after setup and inject one selected context mutex lock error. Require its exact status, zero reported length, unchanged buffer and clean retry after resetting the hook. |
| ENC-AO-31 | Context AAD lock failure | Enable thread safety and inject one selected mutex lock error. Require the exact status, then authenticate a valid fixture after clearing the hook. |
| ENC-AO-32 | Context reset lock failure | With a configured synchronized context, fail only the initial reset lock. Verify no provider reset attempt and the existing operation can still finish. |
| ENC-AO-33 | Context finalize lock failure | Fail only the initial finalize lock after valid setup. Require exact status, untouched tag and successful later finalize after clearing the hook. |
| ENC-AO-34 | Context tag-install lock failure | Fail only the initial lock for set_tag on a configured decrypting context. Verify no provider tag call, exact error and successful retry. |

Check output extents with sentinels. Match the precise mutex instance before treating a forced lock error as evidence. Ordinary no-configuration states are valid initialized C++ owner objects and have independent status contracts. U/D receiver abort tests remain in the earlier [lifecycle ledger](encryption.md).

**Count.** 34 ordinary cases. Native Windows execution is pending.
