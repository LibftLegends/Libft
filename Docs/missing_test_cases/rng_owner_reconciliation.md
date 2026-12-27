# RNG owner lifecycle hold reconciliation

[RNG deck and loot draft registrations](rng_owner_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: reconcile the 24 U/D cells in `rng_deck_loot_lifecycle.md` (RLO-X01–X12) against the current owner implementations and the vector lifecycle policy. U means default/uninitialized; D means explicitly destroyed. This is an inventory and disposition document; it does not change production or test code.

## Evidence

- `Modules/RNG/deck.hpp`: deck safety enable delegates to `ft_vector::enable_thread_safety()` before allocating the deck mutex. Deck disable destroys its own mutex, then delegates to vector disable.
- `Modules/Template/vector.hpp`: enable calls `errno_abort_if_uninitialised_or_destroyed`; disable returns `FT_ERR_INVALID_STATE` in U, succeeds without a mutex in D, and otherwise tears down the mutex. This is the existing lifecycle-aware cleanup policy for safety toggles.
- `Modules/RNG/loot_table.hpp`: table and entry enable/disable currently have no lifecycle-state guard. Their field setters/getters lock if a mutex exists but also have no lifecycle-state guard. Table `add_element`, draws, and `size` already use the common abort helper.
- `Modules/RNG/README.md` documents deck/table/entry public operations but does not state any exception allowing use before initialization or after destruction. `Modules/Template/README.md` documents vector lifecycle and optional safety but no contrary policy.
- Existing bodies in `Test/Test/test_rng_deck_shuffle.cpp` cover seeded shuffle, some move/reuse paths, but no safety toggle invalid-state path. `Test/Test/test_loot_table.cpp` covers table sampling/copy/move/overflow, but has no direct `ft_loot_entry` test and no lifecycle-invalid access tests. No existing body subsumes these 24 state-specific checks.
- The recursive native-allocation test hook is a `LIBFT_TEST_BUILD` thread-local flag consumed in `pthread_recursive_mutex.cpp` before `std::malloc(sizeof(std::mutex))`; this path is platform-independent, including Windows. It tests native backing storage only; it does not inject failure of the outer `new (std::nothrow) pt_recursive_mutex()` allocation. These X rows do not depend on that hook.

## Independent test dispositions

| ID | Owner / call / receiver state | Current behavior and expected assertion | Disposition |
|---|---|---|---|
| RLO-X01-U | Deck `disable_thread_safety`, U | Delegates to vector; expected `FT_ERR_INVALID_STATE`, no abort. | Accepted missing test |
| RLO-X01-D | Deck `disable_thread_safety`, D | Delegates to vector; expected success and remain D. | Accepted missing test |
| RLO-X02-U | Table `enable_thread_safety`, U | Currently may allocate. Add lifecycle abort guard to match vector; test abort. | Source correction required |
| RLO-X02-D | Table `enable_thread_safety`, D | Currently may allocate. Add lifecycle abort guard to match vector; test abort. | Source correction required |
| RLO-X03-U | Table `disable_thread_safety`, U | Current no-mutex path returns success; align vector cleanup policy: `FT_ERR_INVALID_STATE`, no abort. | Accepted missing test; source correction required |
| RLO-X03-D | Table `disable_thread_safety`, D | Current no-mutex path returns success; preserve D and succeed, matching vector cleanup policy. | Accepted missing test |
| RLO-X04-U | Entry `enable_thread_safety`, U | Currently may allocate. Add lifecycle abort guard to match vector; test abort. | Source correction required |
| RLO-X04-D | Entry `enable_thread_safety`, D | Currently may allocate. Add lifecycle abort guard to match vector; test abort. | Source correction required |
| RLO-X05-U | Entry `disable_thread_safety`, U | Current no-mutex path returns success; align vector cleanup policy: `FT_ERR_INVALID_STATE`, no abort. | Accepted missing test; source correction required |
| RLO-X05-D | Entry `disable_thread_safety`, D | Current no-mutex path returns success; preserve D and succeed, matching vector cleanup policy. | Accepted missing test |
| RLO-X06-U | Entry `set_item`, U | Currently mutates. Lifecycle contract requires initialized owner for field mutation; guard and test abort. | Source correction required |
| RLO-X06-D | Entry `set_item`, D | Currently mutates. Add guard; test abort. | Source correction required |
| RLO-X07-U | Entry `get_item`, U | Currently reads. Lifecycle contract requires initialized owner for field access; guard and test abort. | Source correction required |
| RLO-X07-D | Entry `get_item`, D | Currently reads. Add guard; test abort. | Source correction required |
| RLO-X08-U | Entry `set_weight(positive)`, U | Currently mutates. Add lifecycle guard before mutation; test abort. | Source correction required |
| RLO-X08-D | Entry `set_weight(positive)`, D | Currently mutates. Add guard; test abort. | Source correction required |
| RLO-X09-U | Entry `get_weight`, U | Currently reads. Add lifecycle guard; test abort. | Source correction required |
| RLO-X09-D | Entry `get_weight`, D | Currently reads. Add guard; test abort. | Source correction required |
| RLO-X10-U | Entry `set_rarity`, U | Currently mutates. Add lifecycle guard; test abort. | Source correction required |
| RLO-X10-D | Entry `set_rarity`, D | Currently mutates. Add guard; test abort. | Source correction required |
| RLO-X11-U | Entry `get_rarity`, U | Currently reads. Add lifecycle guard; test abort. | Source correction required |
| RLO-X11-D | Entry `get_rarity`, D | Currently reads. Add guard; test abort. | Source correction required |
| RLO-X12-U | Entry `get_effective_weight`, U | Currently computes/reads. Add lifecycle guard; test abort. | Source correction required |
| RLO-X12-D | Entry `get_effective_weight`, D | Currently computes/reads. Add guard; test abort. | Source correction required |

## Rollup

- Holds reconciled: **24** independent tests, one per U/D cell.
- Accepted as independently specified missing-test registrations: **24**. Six cover cleanup status and 18 cover abort behavior after the source corrections.
- Rows requiring an implementation correction before their abort assertion is a valid test: **18** (X02 U/D, X04 U/D, X06–X12 U/D).
- Unresolved policy conditions: **0**. Vector behavior resolves toggle cleanup: U disable is invalid state; D disable is successful no-op. The authoritative lifecycle contract resolves owner field access to initialized-only use.
- Existing test bodies subsuming these cases: **0**.
- Source corrections additionally needed among accepted-behavior rows: **2** (table and entry disable in U should return `FT_ERR_INVALID_STATE`, following vector policy); these are included in the 24 accepted test specifications.
- Resulting stable registration total, if the original 157 accepted registrations are retained and X01–X05 behavior tests plus X06–X12 after fixes are added: **181** (157 + 24). The 18 correction-gated rows are accepted specifications for regressions and remain linked to the required source fixes.

No Windows-native mutex failure or fixture defect changes this rollup. The lifecycle gate tests need the existing abort harness and distinct U/D objects. For X03-U/X05-U, expected invalid-state status is checked directly; those calls do not require a mutex or native allocation fixture.
