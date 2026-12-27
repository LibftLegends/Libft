# Encryption file, key, and wipe follow-up

[Encryption file and key draft registrations](encryption_file_and_key_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: `Encryption_basic_encryption.cpp`, `Encryption_key.cpp`, `Encryption_key_management.cpp`, and `Encryption_secure_wipe.cpp`, matched to actual `FT_TEST` bodies in `test_encryption_basic.cpp`, `test_encryption_key.cpp`, `test_encryption_key_management.cpp`, and `test_encryption_secure_wipe.cpp`. This inventory excludes AES/AEAD, RSA, provider internals, and dependency work. It proposes bounded public behavior tests only; no code or tests were run.

## Reconciled cases

| ID | Status | Exact independent case | Existing evidence / assertion to add |
|---|---|---|---|
| EFK-01 | COVERED | `be_get_encryption_key` allocates a 32-character uppercase key and terminates it | `test_encryption_key_random` checks format, length, two distinct outputs, then wipes/frees both. |
| EFK-02 | COVERED | `be_get_encryption_key` entropy failure returns null | `test_encryption_key_returns_null_when_operating_system_entropy_fails` forces OS RNG failure and checks null. |
| EFK-03 | COVERED | Key-string allocation failure returns null | `test_be_get_encryption_key_allocation_failure_sets_errno` uses the CMA allocation limit. |
| EFK-04 | COVERED | `be_save_game` encrypted bytes round-trip through the legacy transform | `test_be_save_game_preserves_the_legacy_bytes_across_word_boundaries` checks saved bytes and in-place decrypt, including a non-word tail. |
| EFK-05 | COVERED | `be_save_game` allocation failure | `test_be_save_game_allocation_failure_sets_errno` checks `FT_ERR_NO_MEMORY`. |
| EFK-06 | COVERED | `be_save_game` open failure | `test_be_save_game_open_failure_sets_errno` injects open failure and checks `FT_ERR_FILE_OPEN_FAILED`. |
| EFK-07 | COVERED | `be_save_game` hard write failure | `test_be_save_game_write_failure_sets_errno` injects a negative write and checks `FT_ERR_IO`. |
| EFK-08 | MISSING | `be_save_game` short positive write fails | Add one body with a write hook returning a value strictly between zero and the requested byte count; assert `FT_ERR_IO`, reset hooks, and remove any created file. This exercises the exact-length check separately from the already-tested negative write. |
| EFK-09 | COVERED | `be_decrypt_data` null outer pointer and null pointee rejection | `test_be_decrypt_data_null_input_sets_errno` checks both and expects null. |
| EFK-10 | COVERED | `encryption_fill_secure_buffer` rejects null buffer and zero length | `test_encryption_fill_secure_buffer_null_buffer_sets_errno` and `...zero_length_sets_errno` exercise both guards. |
| EFK-11 | COVERED | Secure-buffer fill populates random bytes; generated symmetric key and IV provide allocated random buffers | `test_encryption_fill_secure_buffer_populates_random_data`, `test_encryption_generate_symmetric_key_allocates_random_bytes`, and `test_encryption_generate_initialization_vector_delegates_to_key_generator` check these success paths and free/wipe allocations. |
| EFK-12 | COVERED | Generated symmetric key maps RNG failure to null | On non-Windows, `test_encryption_generate_symmetric_key_propagates_rng_failures` injects RNG read failure and expects null. `test_encryption_key_returns_null_when_operating_system_entropy_fails` separately exercises the key-string RNG path. |
| EFK-13 | MISSING | Generated symmetric key allocation failure returns null | Force the first CMA allocation to fail for a positive key length; assert null and restore the allocation limit. This is the allocation stage before any RNG call. |
| EFK-14 | MISSING | Zero-length symmetric-key request returns null without allocation | Call `encryption_generate_symmetric_key(0U)` and assert null with no allocator/RNG state change. Source has an explicit zero-length guard; current management tests only use positive lengths. |
| EFK-15 | MISSING | Zero-length IV request returns null through the public IV wrapper | Call `encryption_generate_initialization_vector(0U)` and assert null. This proves the wrapper's public result for its own invalid length; it is separate from the direct symmetric-key zero-length check. |
| EFK-16 | MISSING | IV allocation failure returns null | Force CMA allocation failure for a positive IV length; assert null and restore the allocator limit. The wrapper delegates to the symmetric-key allocator, but no current body asserts this public method's failure result. |
| EFK-17 | COVERED | `encryption_secure_wipe` rejects null, accepts zero-length non-null buffer, and clears all bytes | `test_encryption_secure_wipe_null_buffer_sets_errno`, `...zero_size_clears_errno`, and `...overwrites_bytes` cover each outcome. |
| EFK-18 | COVERED | `encryption_secure_wipe_string` rejects null and clears contents including terminator | `test_encryption_secure_wipe_string_null_buffer_sets_errno` and `...string_clears_contents` assert these outcomes. |

## Additional exact wrapper cases

| ID | Status | Independent case and expected result |
|---|---|---|
| EFK-19 | MISSING | Return a positive partial native write through the existing System_utils syscall hook, then complete the remainder. Require the exact legacy file bytes, correct advancing range and success. EFK-08 controls the higher-level save write hook instead. |
| EFK-20 | MISSING | Complete a normal save write, then report a close error using a narrow local seam after the real descriptor has closed. Require FT_ERR_IO and immediate buffer cleanup. The implementation currently ignores close status. |
| EFK-21 | STRENGTHEN | Use a real private file in the existing hard-write failure body. Verify the descriptor closes once and temporary buffer allocation is released before returning. |
| EFK-22 | MISSING | Save an empty non-null data string to a private file. Require success and zero file bytes without an ambiguous failed zero-size allocation. |
| EFK-23 | MISSING | Supply a null filename with otherwise valid save inputs. Require FT_ERR_INVALID_ARGUMENT before allocating, opening or writing. |
| EFK-24 | MISSING | Supply null data with a valid private destination and valid key. Require FT_ERR_INVALID_ARGUMENT before any file operation. |
| EFK-25 | MISSING | Supply a null key with valid data and private destination. Require FT_ERR_INVALID_ARGUMENT before any write or truncation. |
| EFK-26 | MISSING | Pass an ordinary live decrypt buffer and a null key. Require a null result and unchanged bytes. |
| EFK-27 | MISSING | Round-trip an existing-format fixture whose encrypted payload contains an interior zero byte. Use an explicit bounded byte count through the decryption helper's migrated entry point. Require exact recovery through the final byte. The current text-length helper cannot determine a binary payload's extent. |
| EFK-28 | MISSING | Script one successful entropy refill that includes values outside the accepted rejection-sampling range, then a second successful refill of ordinary values. Verify the returned uppercase key discards the rejected values, consumes the required ordinary bytes and has exactly its specified length and terminator. |
| EFK-29 | MISSING | Script one partly accepted key refill, then fail the next entropy request. Use a scoped key-scratch wipe and allocator observer to verify erasure of the temporary source bytes and the partially populated allocated key before releasing the allocation. |
| EFK-30 | MISSING | Force Windows entropy failure after a symmetric-key buffer was allocated and its contents were written. Require a null result, observed wipe before free, and no outstanding allocation. This is separate from the existing non-Windows failure-status body. |
| EFK-31 | MISSING | Force the same ordinary entropy failure through the public IV generator. Require null and observe exact wipe and release of its allocation. |
| EFK-32 | MISSING | Supply a writable buffer to `encryption_fill_secure_buffer` and fail its selected native entropy call. Require FT_ERR_INTERNAL. Observe this public wrapper rather than inferring its status from the allocating key helper's null result. |

Use the real private save stream and preserve the existing legacy format. The existing public save-write hook can report a partial result without entering System_utils. The System_utils hook instead observes actual retry and advancement. For EFK-27, preserve ordinary callers of the legacy text API and specify or use a sized entry point for reading save file bytes.

**Count.** 18 missing cases, including seven ownership or cleanup cases (EFK-13, EFK-16, EFK-20, EFK-27 and EFK-29–31). EFK-21 strengthens the existing hard-write failure registration and is excluded from that count. Native Windows execution is pending.
