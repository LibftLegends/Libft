# RSA bounded correctness follow-up

[Encryption rsa draft registrations](encryption_rsa_drafts.md) are awaiting compilation and execution. The original audit follows.

Source-only inventory of `Modules/Encryption/Encryption_rsa.cpp`, `encryption.hpp`, `README.md`, and the actual `FT_TEST` bodies in `Test/Test/test_encryption_rsa.cpp`. Scope is the documented small demonstration RSA API and deterministic ordinary argument/error behavior. No tests or builds were run; no source, test, or build files were changed.

## Accepted follow-up cases

Each row describes one test body. There are five missing cases, three existing bodies to strengthen and one provisional candidate.

| ID | Status | One test body / exact assertions | Existing coverage and source basis |
|---|---|---|---|
| RSA-F01a | MISSING | Assert `rsa_encrypt(modulus + k, 1, modulus) == k` for a fixed small modulus greater than one and a fixed in-range k. | Existing full-width modular-power KAT uses a base less than its modulus. |
| RSA-F01b | MISSING | Assert `rsa_decrypt(modulus + k, 1, modulus) == k` for a fixed small modulus greater than one and a fixed in-range k. | Existing round-trip coverage uses a value already reduced modulo the modulus. |
| RSA-F02 | MISSING | `test_rsa_minimum_supported_key_round_trip`: seed the established deterministic RNG, generate a 6-bit key pair, choose a message strictly below the generated modulus, and assert decrypt(encrypt(message)) returns that message. | `test_rsa_key_size_boundaries_and_large_key_round_trip` checks a limited set of valid minimum-size moduli, then performs a round trip only for size 64. `rsa_generate_key_pair` documents 6 as the minimum accepted size; this pins the usable-key result at that boundary. |
| RSA-F03 | STRENGTHEN existing null-output test | Before the existing null public-key call, seed both other outputs. Check their sentinels after FT_ERR_INVALID_ARGUMENT. | The existing body asserts only the error. |
| RSA-F03b | MISSING | Null private-output pointer while valid public and modulus outputs hold sentinels. Require FT_ERR_INVALID_ARGUMENT and both writable outputs unchanged. | Independent public argument position. |
| RSA-F03c | MISSING | Null modulus-output pointer while valid public and private outputs hold sentinels. Require FT_ERR_INVALID_ARGUMENT and both writable outputs unchanged. | Independent public argument position. |
| RSA-F04 | STRENGTHEN existing boundary test | Extend `test_rsa_key_size_boundaries_and_large_key_round_trip`: before the size-5 and size-65 calls, set all outputs to nonzero distinct sentinels; after each rejection assert all three are unchanged. | That body already checks both invalid bit-size edges but its outputs start at zero and it checks only the status. The source validates bit size before key generation or output assignment. |
| RSA-F05 | STRENGTHEN existing forced-failure test | Extend `test_rsa_generate_key_pair_mod_inverse_failure_sets_errno`: initialize all three output slots to distinct nonzero sentinels before enabling the one-shot inverse-failure hook; after `FT_ERR_INVALID_STATE`, assert the outputs retain those sentinels. | The exact failure seam is `rsa_set_force_mod_inverse_failure`. The current test starts outputs at zero and verifies they remain zero, so it does not demonstrate that failure leaves caller values untouched. The implementation commits modulus/exponents only after successful inversion. | 

## Provisional source candidate

| ID | Status | Candidate | Why it is not counted |
|---|---|---|---|
| RSA-P01 | PROVISIONAL | Exercise the public-exponent fallback (`65537` is not coprime to `phi`, then a smaller odd exponent is selected) with a deterministic generated pair and verify round-trip behavior. | `ft_seed_random_engine` makes the RNG input deterministic, but no bounded seed/fixture establishing this branch was found in the current test body or docs. The prime sampler retries until it finds primes; do not add a test that depends on a long rejection run or high-volume seed search. Promote only after a short deterministic fixture is established from the existing RNG stream or a narrow test seam is already available. No source change is proposed here. |

## Coverage reconciliation

`test_encryption_rsa.cpp` currently contains five RSA tests:

- `test_rsa_generate_key_pair_null_output_sets_errno`: one null-output status check (public pointer only).
- `test_rsa_generate_key_pair_mod_inverse_failure_sets_errno`: inverse failure status and zero-valued outputs; exact failure hook exists, but sentinels are needed to prove non-mutation.
- `test_rsa_generate_key_pair_success_clears_errno`: seeded size-32 generation and nonzero output checks.
- `test_rsa_key_size_boundaries_and_large_key_round_trip`: rejects sizes 5 and 65, checks valid size-6 modulus possibilities, generates at 64 bits, and round-trips `modulus - 2`.
- `test_rsa_modular_power_with_full_width_modulus`: full-width fixed modular-power expected values and zero results for modulus 0 and 1.

The existing tests already establish valid key generation at sizes 6, 32, and 64; invalid size boundaries; null rejection; the forced modular-inverse error path; generated-key operation at size 64; full-width modular arithmetic; and the `modulus <= 1` result. No missing allocation-failure seam or RSA ownership/resource cleanup path is visible: the implementation uses fixed-width stack values and RNG draws, with no dynamic allocation. Accordingly, no RSA allocation/cleanup case is proposed. No prime-generation stress, cryptanalysis, malformed-key exploit, timing, or vulnerability reproduction case is included.

**Count.** Five ordinary missing cases, three existing bodies to strengthen and one provisional case.
