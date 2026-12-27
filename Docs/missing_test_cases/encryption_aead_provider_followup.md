# AEAD provider stages and rollback

[Encryption aead provider draft registrations](encryption_aead_provider_drafts.md) are awaiting compilation and execution. The original audit follows.

The [AEAD implementation](../../Modules/Encryption/Encryption_aead.cpp) allocates, copies, configures and frees an OpenSSL context, and stages final results through separate provider calls. The [four direct registered tests](../../Test/Test/test_encryption_aead_copy_move.cpp) cover ordinary round trips, validation, thread-safety toggles and clearing output after rejected authentication. None controls the precise provider stages below. This inventory resolves the earlier grouped ENC-O04 proposal into distinct operations.

Use the native Windows test build with OpenSSL enabled. Use a scoped test-build seam at the actual named call for one registered owner and operation, then verify the consumed seam, exact propagated status and cleanup. All unspecified calls use real OpenSSL behavior. A CMA denial does not demonstrate failure inside OpenSSL. On cleanup-status cases, complete real cleanup before reporting a synthetic error and verify the owner did not free the same context twice.

| ID | Independent case and expected result |
|---|---|
| ENC-AP-01 | Deny the native context allocation during explicit initialize. Require FT_ERR_NO_MEMORY, destroyed owner, no context published and clean successful retry. |
| ENC-AP-02 | Deny context allocation for the temporary during explicit copy initialization while the valid source remains live. Require FT_ERR_NO_MEMORY, destroyed destination and unchanged usable source. |
| ENC-AP-03 | Let destination context allocation and source locking succeed, then deny EVP_CIPHER_CTX_copy. Require FT_ERR_INTERNAL, temporary context released once, destination D, released source lock and usable source. |
| ENC-AP-04 | Let provider allocation and copying succeed with a thread-safe source, then deny allocation of the copied context's outer mutex wrapper. Require FT_ERR_NO_MEMORY and immediate temporary native context cleanup. ENC-L41 separately denies the native storage inside that mutex wrapper. |
| ENC-AP-05 | Permit a normal initialized owner, then deny the provider reset before setting up a cipher. Require FT_ERR_INTERNAL, no configured mode published, and successful configuration retry. Keep the owner lock enabled to verify it was released. |
| ENC-AP-06 | Use the normal 12-byte IV path and deny the single provider initialization call. Require FT_ERR_INTERNAL, mode unconfigured and successful retry. |
| ENC-AP-07 | Use a valid nondefault IV and deny only the first provider call selecting cipher and mode. Require FT_ERR_INTERNAL and clean retry. |
| ENC-AP-08 | Use the nondefault IV path, permit mode selection and deny only the provider IV-length control. Require FT_ERR_INVALID_ARGUMENT, no active mode and successful retry. |
| ENC-AP-09 | Use the nondefault IV path, allow mode and IV length setup, then deny installation of key and IV. Require FT_ERR_INTERNAL, no active mode and successful retry. |
| ENC-AP-10 | With a configured ordinary stream, deny the provider AAD update. Require FT_ERR_INTERNAL, no success reported and released optional mutex. Reset and reconfigure successfully afterward. |
| ENC-AP-11 | With a configured stream, deny the provider payload update. Require FT_ERR_INTERNAL, zero reported bytes, and exact observation that the designated call was reached. Reset and retry the operation on a fresh mode. |
| ENC-AP-12 | Deny provider finalization on an encrypting stream. Require FT_ERR_INTERNAL, no tag retrieved, and the stream finalized as unusable until reset or reconfiguration. |
| ENC-AP-13 | Simulate a provider operational error at decrypt finalization after valid input. Require FT_ERR_INVALID_STATE, no successful authentication result, and no active operation left. Ordinary tag mismatch is already covered. |
| ENC-AP-14 | Let encrypt finalization succeed, then deny the provider tag retrieval. Require FT_ERR_INTERNAL and released owner lock. Verify a separate reconfiguration permits a later complete operation. |
| ENC-AP-15 | Deny the provider tag-installation control on a correctly configured decrypting stream. Require FT_ERR_INTERNAL, then install a known valid tag and finish successfully. |
| ENC-AP-16 | On the one-shot decrypt API, have the selected native update stage return failure after a bounded partial write into the actual requested output. Require false, a wiped entire requested span and untouched neighbors. The existing bad-tag case fails at finalization instead. |
| ENC-AP-17 | On the one-shot decrypt API, report a successful native update with a count lower than the supplied exact ciphertext length. Require false and a wiped bounded output span with neighboring bytes unchanged. |
| ENC-AP-18 | Explicitly reset a configured initialized owner with a test seam reporting reset failure. Require the previous configured operation to be dropped even when provider reset fails, then verify clean reconfiguration and destruction. The current public reset returns void; observe resulting state and ownership. |
| ENC-AP-19 | During destroy of a synchronized owner, perform real optional mutex release but report a distinct failure at that boundary. Require context free still runs exactly once, owner D and propagation of the first status. |
| ENC-AP-20 | During destruction of an initialized synchronized owner, observe optional safety teardown before native context free. Require both releases exactly once and no unhandled owner failure when used from its destructor. |
| ENC-AP-21 | Deny released destination setup during explicit copy into I. Run actual old destination cleanup with a synthetic error status, require that exact status and destroyed destination, and verify source remains usable. Current copy maps any prior cleanup error to FT_ERR_INTERNAL. |
| ENC-AP-22 | Use the same exact cleanup-stage fixture for rvalue initialization into I. Require the first destruction error, source ownership preserved and destination D. |
| ENC-AP-23 | Use the same exact destination cleanup stage for explicit move into I. Verify the destination error is returned and no source resources were transferred or released. |

Keep the internal provider seam outside live networking entry points. Test the documented fail-closed one-shot decrypt behavior through local buffers only. No fault test should attempt to destroy a locked native mutex. The [existing lifecycle checklist](encryption.md) already covers source-lock failure and nested mutex allocation during copying and moving.

**Count.** 23 independent cases, 10 lifecycle or ownership (ENC-AP-01–04 and ENC-AP-18–23) and 13 ordinary. Native execution and the narrow provider seams remain pending.
