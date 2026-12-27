# Stateless cipher and public-key follow-up

[Crypto cipher draft registrations](crypto_cipher_drafts.md) are awaiting compilation and execution. The original audit follows.

This inventory is limited to the public stateless ChaCha20, Poly1305, ChaCha20-Poly1305 AEAD, and X25519 functions declared under `Modules/Crypto`. Counts below refer to independently asserted public behaviors, not individual vector iterations or bytes. The existing FT_TEST bodies were inspected directly; a name alone is not treated as evidence. No external provider, exploit workflow, new code, or test execution is in scope.

## Existing coverage and remaining cases

| ID | Status | Public behavior | Evidence or proposed assertion |
|---|---|---|---|
| CCF-01 | COVERED | ChaCha20 RFC block and multiblock output | `test_crypto_chacha20_rfc8439_quarter_round_and_block_vectors` checks quarter-round, block bytes; `test_crypto_chacha20_rfc8439_multiblock_vector` checks full RFC ciphertext and in-place recovery. |
| CCF-02 | COVERED | ChaCha20 block boundaries, counter edge, and wrap rejection | `test_crypto_chacha20_block_and_counter_boundaries` exercises lengths 1/63/64/65 and counter values including max; `test_crypto_chacha20_boundary_arguments_and_counter_wrap` checks null nonempty input, exact final block, overflow rejection, and cleared vector. |
| CCF-03 | COVERED | ChaCha20 zero-length null input and input/output alias safety | `test_crypto_chacha20_zero_length_input` accepts null with zero length. `test_crypto_chacha20_reuses_output_and_preserves_aliased_inputs` checks reuse without allocation and output storage overlapping key, nonce, and input. |
| CCF-04a | MISSING | ChaCha20 null key | With a valid nonce and nonempty ordinary message, supply null key. Require FT_ERR_INVALID_ARGUMENT and clear the seeded initialized output. |
| CCF-04b | MISSING | ChaCha20 null nonce | With a valid key and nonempty ordinary message, supply null nonce. Require FT_ERR_INVALID_ARGUMENT and clear the seeded initialized output. |
| CCF-05 | COVERED | Poly1305 RFC tag, message sensitivity, and effective key/pad sensitivity | `test_crypto_poly1305_rfc_vector_and_key_message_mutations` compares the RFC tag and changes each message byte and each effective pad byte. |
| CCF-06 | COVERED | Poly1305 empty, partial/full block lengths and clamping | `test_crypto_poly1305_boundary_lengths_and_clamping` and `test_crypto_poly1305_boundary_lengths_and_mutations` cover lengths around 16/32-byte boundaries, null empty message, clamped-key equivalence, and pad sensitivity. |
| CCF-07a | MISSING | Poly1305 null tag | Pass valid key and message with null tag. Require FT_ERR_INVALID_ARGUMENT. |
| CCF-07b | MISSING | Poly1305 null key | Pass valid tag and message, with null key. Require FT_ERR_INVALID_ARGUMENT and zero tag. |
| CCF-07c | MISSING | Poly1305 null nonempty message | Pass null message with positive length and valid key and seeded tag. Require FT_ERR_INVALID_ARGUMENT and zero tag. |
| CCF-08 | COVERED | AEAD RFC8439 exact seal/open vector | `test_crypto_chacha20_poly1305_rfc8439_aead_vector` checks exact ciphertext/tag and recovered plaintext. |
| CCF-09 | COVERED | AEAD empty and block-boundary roundtrips; short spans without heap | `test_crypto_aead_empty_and_block_boundary_roundtrips` exercises the 8x8 associated-data/plaintext length matrix; `test_crypto_aead_authenticates_short_spans_without_heap` checks successful short seal/open with allocation limited. |
| CCF-10 | COVERED | AEAD rejects changed tag, ciphertext, key, nonce, and associated data; no plaintext on rejection | `test_crypto_aead_authentication_mutation_matrix` covers bitwise tag changes, every ciphertext byte, and changes to key, nonce, and associated data; output vector is checked empty after each failure. The boundaries and failure-path tests also check tag mutations/truncation and rejection cleanup. |
| CCF-11 | COVERED | AEAD ordinary invalid message pointer and deterministic failure cleanup | `test_crypto_aead_clears_outputs_on_rejection` supplies null nonempty plaintext and asserts invalid argument, zero tag, and empty ciphertext; authentication failure starts with nonempty plaintext output and asserts it is cleared. CMA allocation-failure cases are in `test_crypto_primitives.cpp`. |
| CCF-12a | MISSING | AEAD seal null key | Set only key null in an otherwise valid fixed local fixture with a seeded initialized result vector. Require FT_ERR_INVALID_ARGUMENT and clear the vector. Require zero tag. |
| CCF-12b | MISSING | AEAD seal null nonce | Set only nonce null in an otherwise valid fixed local fixture with a seeded initialized result vector. Require FT_ERR_INVALID_ARGUMENT and clear the vector. Require zero tag. |
| CCF-12c | MISSING | AEAD seal null tag | Set only tag null in an otherwise valid fixed local fixture with a seeded initialized result vector. Require FT_ERR_INVALID_ARGUMENT and clear the vector. |
| CCF-12d | MISSING | AEAD seal null nonempty associated data | Set only nonempty associated data null in an otherwise valid fixed local fixture with a seeded initialized result vector. Require FT_ERR_INVALID_ARGUMENT and clear the vector. Require zero tag. |
| CCF-12e | MISSING | AEAD open null key | Set only key null in an otherwise valid fixed local fixture with a seeded initialized result vector. Require FT_ERR_INVALID_ARGUMENT and clear the vector. |
| CCF-12f | MISSING | AEAD open null nonce | Set only nonce null in an otherwise valid fixed local fixture with a seeded initialized result vector. Require FT_ERR_INVALID_ARGUMENT and clear the vector. |
| CCF-12g | MISSING | AEAD open null tag | Set only tag null in an otherwise valid fixed local fixture with a seeded initialized result vector. Require FT_ERR_INVALID_ARGUMENT and clear the vector. |
| CCF-12h | MISSING | AEAD open null nonempty associated data | Set only nonempty associated data null in an otherwise valid fixed local fixture with a seeded initialized result vector. Require FT_ERR_INVALID_ARGUMENT and clear the vector. |
| CCF-12i | MISSING | AEAD open null nonempty ciphertext | Set only nonempty ciphertext null in an otherwise valid fixed local fixture with a seeded initialized result vector. Require FT_ERR_INVALID_ARGUMENT and clear the vector. |
| CCF-13 | COVERED | X25519 RFC agreement and iterative vectors | `test_crypto_primitives.cpp::test_crypto_x25519_rfc7748_key_agreement`, `test_crypto_x25519_rfc7748_thousand_iterations`, and `test_crypto_x25519_rfc7748_iteration_vectors` provide known-answer evidence. |
| CCF-14 | COVERED | X25519 scalar clamping, top-bit masking, noncanonical point reduction, and input preservation | `test_crypto_x25519_clamping_high_bit_and_input_immutability`, `test_crypto_x25519_rfc7748_noncanonical_u_coordinates`, and `test_crypto_x25519_field_reduction_at_modulus_and_carry_bounds` assert these properties. |
| CCF-15 | COVERED | X25519 exact input/output aliasing | `test_crypto_x25519_exact_input_output_aliasing` checks public-key output aliasing private scalar, and shared-secret output aliasing either scalar or peer point. |
| CCF-16 | COVERED | X25519 low-order peer rejection | `test_crypto_x25519_low_order_inputs_are_rejected` checks seven low-order encodings; `test_crypto_x25519_rfc7748_noncanonical_u_coordinates` also confirms rejected low values. |
| CCF-17a | MISSING | X25519 public key null private key | Pass null private key and writable seeded output. Require FT_ERR_INVALID_ARGUMENT and all output bytes zero. |
| CCF-17b | MISSING | X25519 public key null output | Pass a valid fixed fixture private key and null output. Require FT_ERR_INVALID_ARGUMENT. |
| CCF-17c | MISSING | X25519 shared-secret null private key | Pass null private key with valid peer and seeded output. Require FT_ERR_INVALID_ARGUMENT and zero output. |
| CCF-17d | MISSING | X25519 shared-secret null peer | Pass a valid private key and null peer with seeded output. Require FT_ERR_INVALID_ARGUMENT and zero output. |
| CCF-17e | MISSING | X25519 shared-secret null output | Pass valid fixed private and peer public keys and null output. Require FT_ERR_INVALID_ARGUMENT. |
| CCF-18 | MISSING | Poly1305 AEAD-layout direct known answer | Use the published AEAD vector's fixed padded spans and one-time key. Compare the direct helper result with the published tag. |
| CCF-19 | MISSING | Poly1305 AEAD-layout null tag | Use valid key and both spans with null tag. Require FT_ERR_INVALID_ARGUMENT. |
| CCF-20 | MISSING | Poly1305 AEAD-layout null key | Use seeded tag and valid spans with null key. Require FT_ERR_INVALID_ARGUMENT and zero tag. |
| CCF-21 | MISSING | Poly1305 AEAD-layout null nonempty associated data | Use valid key, tag and ciphertext span. Require FT_ERR_INVALID_ARGUMENT and zero tag. |
| CCF-22 | MISSING | Poly1305 AEAD-layout null nonempty ciphertext | Use valid key, tag and associated-data span. Require FT_ERR_INVALID_ARGUMENT and zero tag. |
| CCF-23 | MISSING | ChaCha20 deliberately initializes a D output vector | Destroy the owned output vector explicitly, then run a valid bounded XOR and assert successful reuse with exact results. |
| CCF-24 | MISSING | AEAD seal deliberately initializes a D output vector | Destroy an output vector, seal a valid known-answer message and assert successful reused ownership and correct ciphertext and tag. |
| CCF-25 | MISSING | AEAD open deliberately initializes a D output vector | Destroy an output vector, open a valid known-answer message and assert successful reused ownership and exact plaintext. |

## Counts

**27 independently specified missing cases** (three output lifecycle transitions and 24 ordinary). Existing coverage includes 12 evidence rows and is not included in the missing count. Strengthen the existing low-order X25519 rejection case by seeding the writable result before its current rejected calls and verifying it is zero afterward. That is one additional assertion on an existing body.
