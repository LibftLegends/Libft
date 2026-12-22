# Encryption module review

The [source manifest](../../mk/modules/Encryption.mk), [public header](../../Modules/Encryption/encryption.hpp), and [module README](../../Modules/Encryption/README.md) define the audited surface. The root [test graph](../../mk/global_test_graph.mk) discovers provider-setup tests through a wildcard, and separately filters several provider-dependent sources when OpenSSL is unavailable. The [legacy test group](../../mk/test/test_groups.mk) omits the provider-setup file. Actual registration in a native executable remains a build check.

| Area | Checklist | Missing cases | Lifecycle |
|---|---|---:|---:|
| Earlier AEAD lifecycle review | [Original owner and guard cases](encryption.md) | 41 | 41 |
| AEAD receiver, source and destination matrix | [Lifecycle follow-up](encryption_aead_lifecycle_followup.md) | 31 | 31 |
| AEAD native provider and cleanup stages | [Provider follow-up](encryption_aead_provider_followup.md) | 23 | 10 |
| AEAD context operations and one-shot arguments | [Operations follow-up](encryption_aead_operations_followup.md) | 34 | 0 |
| Hash and HMAC argument boundaries | [Hash follow-up](encryption_hash_followup.md) | 30 | 0 |
| Streaming HMAC lifecycle and provider | [Stream follow-up](encryption_hmac_stream_followup.md) | 32 | 22 |
| Digest provider failure and cleanup | [Provider digest follow-up](encryption_digest_provider_followup.md) | 14 | 4 |
| Software AES and dispatch | [Dispatch follow-up](encryption_dispatch_followup.md) | 22 | 3 |
| Save operations, key generation and wipe | [File and key follow-up](encryption_file_and_key_followup.md) | 18 | 7 |
| Demonstration RSA | [RSA follow-up](encryption_rsa_followup.md) | 5 | 0 |
| **Total** | **209 additional cases** | **250** | **118** |

- Streaming HMAC owns provider handles but currently permits shallow copying of its owner fields. The lifecycle follow-up covers inactive arguments and cleanup while preserving the documented replace-on-success behavior. [Streaming HMAC](encryption_hmac_stream_followup.md)
- The block cipher name getter currently initializes inactive strings despite its documented initialized-output requirement. Both caller-visible inactive states have separate abort cases. [Dispatch arguments](encryption_dispatch_followup.md)
- Save currently returns success after an ignored close status. The file cases distinguish short writes already handled by System_utils, an incomplete higher-level write, and a close error after the bytes were written. A sized decrypt path is specified for the existing format's binary payloads. [File and key follow-up](encryption_file_and_key_followup.md)
- AEAD context allocation, copy, setup and finalization have separately targeted provider failure cases. Tests must observe the exact requested provider stage, real cleanup and absence of false success. [AEAD provider follow-up](encryption_aead_provider_followup.md)

ENC-L28 is promoted into the source-state matrix, and the grouped ENC-O04 provider hold is replaced by precise provider stages. The earlier ENC-O05 RSA allocation hold is inapplicable because the reviewed RSA key generation uses fixed-width stack values. The public-exponent fallback remains provisional. Four existing bodies need additional assertions in this pass. The OpenSSL and existing dependency configuration remain in place. Native Windows verification is pending.
