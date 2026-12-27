# Encryption AES and block-hook dispatch

[Encryption dispatch draft registrations](encryption_dispatch_drafts.md) are awaiting compilation and execution. The original audit follows.

The [dispatch source](../../Modules/Encryption/Encryption_hardware_acceleration.cpp) uses a shared mutex for coherent updates and atomic individual hooks for block calls. The [block hook suite](../../Test/Test/test_encryption_block_hooks.cpp) and [hardware alias suite](../../Test/Test/test_encryption_hardware_acceleration.cpp) exercise paired overrides, runtime swaps, concurrent pair queries, name assignment failure in an initialized string and ordinary software fallback. Use fixed local blocks, scoped hooks and an isolated registry for the cold-start case. Embed independent known-answer constants in the tests.

| ID | Independent case | Exact expected outcome |
|---|---|---|
| ENC-D01 | AES software encrypt known answer | Run the independent AES-128 published vector directly through aes_encrypt_software. Assert exact ciphertext. |
| ENC-D02 | AES software decrypt known answer | Run the published AES-128 ciphertext directly through aes_decrypt_software. Assert the exact original block. |
| ENC-D03 | Encrypt-only registry invokes encrypt hook | Register a deterministic encrypt hook with decrypt absent. Use the public aes_encrypt entry point and verify exactly one hook call and exact fixture bytes. |
| ENC-D04 | Encrypt-only registry falls back for decrypt | Register only an encrypt hook. Use aes_decrypt on the fixed published ciphertext and require the software known answer. |
| ENC-D05 | Decrypt-only registry invokes decrypt hook | Register a deterministic decrypt hook with encrypt absent. Use aes_decrypt and verify exactly one hook call and exact fixture bytes. |
| ENC-D06 | Decrypt-only registry falls back for encrypt | Register only a decrypt hook. Use aes_encrypt on the fixed published plaintext and require the software known answer. |
| ENC-D07 | block try-encrypt with no hook | Clear the registry first. Use a valid small block and require false and unchanged bytes. |
| ENC-D08 | block try-encrypt with hook installed | Install a deterministic function in the selected slot. Require true, one selected hook call and exact changed block. |
| ENC-D09 | block try-decrypt with no hook | Clear the registry first. Use a valid small block and require false and unchanged bytes. |
| ENC-D10 | block try-decrypt with hook installed | Install a deterministic function in the selected slot. Require true, one selected hook call and exact changed block. |
| ENC-D11 | hardware AES try-encrypt with no hook | Clear the registry first. Use a valid small block and require false and unchanged bytes. |
| ENC-D12 | hardware AES try-encrypt with hook installed | Install a deterministic function in the selected slot. Require true, one selected hook call and exact changed block. |
| ENC-D13 | hardware AES try-decrypt with no hook | Clear the registry first. Use a valid small block and require false and unchanged bytes. |
| ENC-D14 | hardware AES try-decrypt with hook installed | Install a deterministic function in the selected slot. Require true, one selected hook call and exact changed block. |
| ENC-D15 | Block name getter output in U | With valid registry state and a live uninitialized ft_string argument, require lifecycle abort before locking the registry. The README requires an initialized destination. |
| ENC-D16 | Block name getter output in D | With valid registry state and a live destroyed ft_string, require argument lifecycle abort before touching the destination. |
| ENC-D17 | Registry name allocation failure | Install a baseline paired registration and name. Fail only the next registry std::string growth for a longer name. Require FT_ERR_NO_MEMORY and the original pair and name still published. |
| ENC-D18 | Cold registry initialization error | In an isolated registry fixture, fail the mandatory registry mutex backing allocation. Require the exact returned error, state available for retry, and successful subsequent registration. |
| ENC-D19 | Register lock failure preserves current pair | With an initialized registry and known registered pair, fail its exact mutex acquisition during attempted replacement. Require the exact status and both original hooks preserved. |
| ENC-D20 | Name lookup lock failure preserves destination | Give an initialized output string a nonempty sentinel, fail the lookup's exact registry acquisition, and require the exact status with output unchanged. |
| ENC-D21 | Pair query lock failure writes absent hooks | Seed a result struct with real callbacks and deny the exact registry acquisition. Verify both slots are returned empty while the registered pair remains live after retry. |
| ENC-D22 | Clear lock failure leaves registration intact | Fail the exact registry lock when clearing. Restore the hook and verify the registered hooks and name remain unchanged. |

The name lookup currently initializes inactive string destinations despite its [documented argument contract](../../Modules/Encryption/README.md). Keep the existing initialized-output allocation-failure coverage and use the [native lifecycle fixture](errno_diagnostic_cases.md) for U and D. The compatibility wrapper calls are retained as independent public forwarding assertions.

**Count.** 22 cases, including three lifecycle or ownership cases (ENC-D15/16/18) and 19 ordinary. Native Windows execution is pending.
