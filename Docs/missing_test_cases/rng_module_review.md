# RNG module review

All 397 checklist entries have test registrations. The [earlier lifecycle batch](lifecycle_implementation_batch_2000.md) covers 86. The following drafts cover the remaining 311 and await compilation and execution. Historical review counts below are preserved.

[RNG engine and wrappers draft registrations](rng_provider_drafts.md) are awaiting compilation and execution. The original audit follows.

[RNG core draft registrations](rng_core_drafts.md) are awaiting compilation and execution. The original audit follows.

[RNG deck and loot draft registrations](rng_owner_drafts.md) are awaiting compilation and execution. The original audit follows.

[RNG stream lifecycle draft registrations](rng_stream_drafts.md) are awaiting compilation and execution. The original audit follows.

[RNG samplers draft registrations](rng_sampler_drafts.md) are awaiting compilation and execution. The original audit follows.

[RNG distributions and split seeds draft registrations](rng_numeric_drafts.md) are awaiting compilation and execution. The original audit follows.

The broader review covers all 21 source files and five headers in the [RNG build manifest](../../mk/modules/RNG.mk). The current inventory specifies 397 individual missing registrations, including 213 lifecycle cases and 184 ordinary cases. Regression implementation and native Windows verification remain pending.

| Manifest entries | Files and test evidence reviewed |
|---|---|
| `RNG_engine.cpp`, `RNG_random_seed.cpp`, `RNG_seed_value.cpp`, `rng_internal.hpp` | [Engine and entropy](rng_engine_entropy_followup.md), [core scalar](rng_core_followup.md) and [initial inventory](rng.md). Seed tests check hashing, ordinary entropy setup and the lock-held seeded recheck. |
| `RNG_random_int.cpp`, `RNG_random_float.cpp`, `RNG_random_vector.cpp` | [Core scalar](rng_core_followup.md) and [initial inventory](rng.md). Existing bodies compare repeatable scalar sequences, bounded draws and vector output guards. |
| `RNG_dice_roll.cpp`, `RNG_random_normal.cpp`, `RNG_random_exponential.cpp`, `RNG_random_poisson.cpp`, `RNG_random_binomial.cpp`, `RNG_random_geometric.cpp` | [Global samplers](rng_global_sampler_followup.md). Current tests cover dice overflow, seeded mixed results and representative counting loops. |
| `RNG_random_gamma.cpp`, `RNG_random_beta.cpp`, `RNG_random_chi_squared.cpp`, `RNG_distribution_functions.cpp` | [Global samplers](rng_global_sampler_followup.md) and [density and CDF](rng_distribution_followup.md). Seeded gamma-family comparisons, interior reference values, singular densities and distribution means give existing evidence. |
| `RNG_secure_bytes.cpp`, `RNG_secure_wrappers.cpp`, `RNG_uuid.cpp` | [Engine and entropy](rng_engine_entropy_followup.md), [initial inventory](rng.md) and [compatibility entropy](compat_entropy.md). Native failures belong to the compatibility layer. Wrapper tests assert publication and rollback separately from native provider status. |
| `RNG_stream.cpp`, `rng_stream.hpp` | [Stream lifecycle](rng_stream_lifecycle.md) and [individual stream operations](rng_stream_operation_followup.md). Existing bodies cover seeded parity, move and copy behavior, and selected failure paths. |
| `RNG_stream_split.cpp` | [Seed splitting](rng_seed_split_followup.md) and [initial inventory](rng.md), including test-body verification of fixed word order, guard bytes and derivation. |
| `deck.hpp`, `loot_table.hpp` | [Owner lifecycle](rng_deck_loot_lifecycle.md) and [guard reconciliation](rng_owner_reconciliation.md). Compare actual inherited behavior with `ft_vector` and preserve operation guards and allocation rollback as independent cases. |
| `rng.hpp` | Public declaration inventory and case links above. |

## Fixes and fixture work

- Correct the nonfinite parameter checks and numerical publication cases before using the sampler and distribution regressions. Use seeded reference engines or direct closed forms as indicated by each case.
- Implement the 24 reconciled deck/table/entry lifecycle cases. Eighteen require missing abort guards and two of the six cleanup-policy cases require a status correction. Check callers of the guarded operations and teardown paths when making the fixes.
- Use exact wrapper and native allocator hooks for ownership failures. Provider seams must show the precise source and the expected rollback or publication. Preserve the existing wrapper-versus-native test distinction.
- Keep unresolved sampler fallbacks, seed-provider and raw-byte failure policies open as recorded in their ledgers. Global mutex busy teardown and unlock-error handling need a stated recovery policy. Do not run real locked-mutex teardown for regression setup.

## Count reconciliation

- Previous broader-review slices accepted 289 cases, including 185 lifecycle and 104 ordinary.
- This pass adds 108 cases. There are 21 global sampler, 47 stream operation, 24 reconciled owner lifecycle and 16 global ownership/entropy cases. Four of the global ownership/entropy cases are lifecycle cases.
- The pass adds four existing-body corrections. Of the 108 added cases, 28 are lifecycle and 80 are ordinary. These totals exclude unresolved contract and fixture candidates identified as held in their specific ledgers.
