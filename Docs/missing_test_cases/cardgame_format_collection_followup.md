# CardGame format, collection, deck-code, and RNG follow-up

**Implementation status**  104 of 104 cases implemented. Existing test corrections completed 1/1. See [format collection](cardgame_format_collection_implementation_batch.md) and the [CardGame tracker](cardgame_module_review.md). The original audit describes the code before these changes.

Inventory-only reconciliation against `Libft/AGENTS.md`, the four scoped API headers and implementations, and the complete matching `FT_TEST` bodies. No tests were run. The review covers `card_game_format.{hpp,cpp}`, `card_game_collection.{hpp,cpp}`, `card_game_deck_code.{hpp,cpp}`, and header-only `card_game_rng.hpp`. It does not cover engine deck operations or other CardGame subsystems.

Each original case row below is one independently runnable registration for one method, one receiver state, one argument failure, or one ordinary fault. Receiver U means default constructed; D means explicitly destroyed with the C++ object still alive. Use fixed, valid local records/config/deck fixtures and initialized `ft_string` outputs unless the row targets that argument.

## Format lifecycle and accessors

Existing bodies in `test_card_game_format.cpp` cover successful init/query/hash/legality/exception/deck validation, duplicate configuration rules, invalid policy, allocation failure, canonical ordering, same-card ban ordering, cross-zone count aggregation, malformed entry counts/duplicates/zero quantity, and nonlocal duplicate detection. No lifecycle or receiver-state tests were found for `card_game_format`.

| ID | Owner / method | Independent case and expected result | Status |
|---|---|---|---|
| CG-FMT-01 | `initialize(config)` | Initialize a populated live format a second time with ordinary configuration. Require lifecycle abort before replacing the original configuration. | IMPLEMENTED |
| CG-FMT-02 | `destroy()` | Initialize and destroy, then destroy again. Require success, D state and no duplicate releases. | IMPLEMENTED |
| CG-FMT-03 | `move(other)` | Self-move a live format; success, same hash/config, remains usable. | IMPLEMENTED |
| CG-FMT-04 | `move(other)` | Move from a default-constructed source into a distinct live destination. Require source lifecycle abort before destination cleanup. | IMPLEMENTED |
| CG-FMT-05 | `move(other)` | Move a destroyed source into a fresh destination. Require success and D propagation. | IMPLEMENTED |
| CG-FMT-06 | `move(other)` | Move a live source into a live destination; destination adopts source data and old destination storage is released; source becomes destroyed. | IMPLEMENTED |
| CG-FMT-07 | `move(other)` | Move a live source into a default destination; destination adopts source and source becomes destroyed. | IMPLEMENTED |
| CG-FMT-32 | `move(other)` | Move a live source into a destroyed destination; destination adopts source and source becomes destroyed. | IMPLEMENTED |
| CG-FMT-08 | `get_config(out)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-FMT-09 | `get_config(out)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-FMT-10 | `get_hash(out)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-FMT-11 | `get_hash(out)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-FMT-12 | `is_card_legal(id,out)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-FMT-13 | `is_card_legal(id,out)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-FMT-14 | `get_exception(card,rule,out)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-FMT-15 | `get_exception(card,rule,out)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-FMT-16 | `validate_deck(deck,diagnostic)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-FMT-17 | `validate_deck(deck,diagnostic)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-FMT-18 | `get_config(out)` | Null output returns `FT_ERR_INVALID_ARGUMENT` on live receiver. | IMPLEMENTED |
| CG-FMT-19 | `get_hash(out)` | Null output returns `FT_ERR_INVALID_ARGUMENT` on live receiver. | IMPLEMENTED |
| CG-FMT-20 | `is_card_legal(id,out)` | Null copy-limit output returns `FT_ERR_INVALID_ARGUMENT` on live receiver. | IMPLEMENTED |
| CG-FMT-21 | `get_exception(card,rule,out)` | Null exception output returns `FT_ERR_INVALID_ARGUMENT` on live receiver. | IMPLEMENTED |
| CG-FMT-22 | `validate_deck(deck,diagnostic)` | Null diagnostic returns `FT_ERR_INVALID_ARGUMENT` on live receiver. | IMPLEMENTED |
| CG-FMT-23 | `validate_deck(deck,diagnostic)` | Valid deck with mismatched profile ID returns `FT_ERR_PERMISSION_DENIED`; diagnostic records it. | IMPLEMENTED |
| CG-FMT-24 | `validate_deck(deck,diagnostic)` | Valid deck with mismatched corpus version returns `FT_ERR_PERMISSION_DENIED`; diagnostic records it. | IMPLEMENTED |
| CG-FMT-25 | `validate_deck(deck,diagnostic)` | A duplicate zone ID returns `FT_ERR_INVALID_ARGUMENT` and identifies the duplicate zone. | IMPLEMENTED |
| CG-FMT-26 | `validate_deck(deck,diagnostic)` | A duplicate card definition in one zone returns `FT_ERR_INVALID_ARGUMENT` and identifies the card/zone. | IMPLEMENTED |
| CG-FMT-27 | `validate_deck(deck,diagnostic)` | A known banned card returns `FT_ERR_PERMISSION_DENIED` and records the card/zone. | IMPLEMENTED |
| CG-FMT-28 | `validate_deck(deck,diagnostic)` | Main-zone total below minimum returns `FT_ERR_OUT_OF_RANGE`. | IMPLEMENTED |
| CG-FMT-29 | `validate_deck(deck,diagnostic)` | Main-zone total above maximum returns `FT_ERR_OUT_OF_RANGE`. | IMPLEMENTED |
| CG-FMT-30 | `validate_deck(deck,diagnostic)` | Extra-zone total outside its configured range returns `FT_ERR_OUT_OF_RANGE`. | IMPLEMENTED |
| CG-FMT-31 | `validate_deck(deck,diagnostic)` | Side-zone total outside its configured range returns `FT_ERR_OUT_OF_RANGE`. | IMPLEMENTED |
| CG-FMT-33 | `destroy()` | Fresh receiver stays U and releases nothing. | IMPLEMENTED |
| CG-FMT-34 | `move(other)` | Destroyed source replaces an active destination with D, cleaning prior resources. | IMPLEMENTED |
| CG-FMT-35 | `move(other)` | Destroyed source into D destination succeeds with unchanged D states. | IMPLEMENTED |
| CG-FMT-36 | `initialize(config)` | Reinitialize after explicitly destroying a live format and assert the resulting configuration. | IMPLEMENTED |

## Collection lifecycle and operations

Existing bodies in `test_card_game_collection.cpp` cover seeded weighted order, identical-seed repeatability, forced-rarity exclusion, unavailable/nonduplicate slot behavior, quantity overflow preserving quantities and result, and successful collection queries. Current bodies use initialized receivers for operational calls and do not test lifecycle receiver states, invalid pointer arguments, or registration boundaries.

| ID | Owner / method | Independent case and expected result | Status |
|---|---|---|---|
| CG-COL-01 | `initialize()` | Initialize a populated live collection a second time. Require duplicate-initialize abort. | IMPLEMENTED |
| CG-COL-02 | `destroy()` | Initialize again after successful destroy. Require a live empty collection with reset counts. Repeated destroy remains in CARDGAME-L14a. | IMPLEMENTED |
| CG-COL-03 | `register_set_entry(entry)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-04 | `register_set_entry(entry)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-05 | `register_product(product)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-06 | `register_product(product)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-07 | `get_set_entry(id,out)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-08 | `get_set_entry(id,out)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-09 | `get_product(id,out)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-10 | `get_product(id,out)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-11 | `open_product(id,state,out)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-12 | `open_product(id,state,out)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-13 | `get_collection(id,out)` | Receiver U with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-14 | `get_collection(id,out)` | Receiver D with otherwise valid input and output storage. Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| CG-COL-15 | `register_set_entry(entry)` | Zero printing ID is rejected; count stays unchanged. | IMPLEMENTED |
| CG-COL-16 | `register_set_entry(entry)` | Zero definition ID is rejected; count stays unchanged. | IMPLEMENTED |
| CG-COL-17 | `register_set_entry(entry)` | Zero set ID is rejected; count stays unchanged. | IMPLEMENTED |
| CG-COL-18 | `register_set_entry(entry)` | Zero rarity mask is rejected; count stays unchanged. | IMPLEMENTED |
| CG-COL-19 | `register_set_entry(entry)` | Zero selection weight is rejected; count stays unchanged. | IMPLEMENTED |
| CG-COL-20 | `register_set_entry(entry)` | Duplicate printing ID returns `FT_ERR_ALREADY_EXISTS` and preserves original entry. | IMPLEMENTED |
| CG-COL-21 | `register_product(product)` | Zero product ID is rejected; product count stays unchanged. | IMPLEMENTED |
| CG-COL-22 | `register_product(product)` | Zero slot count is rejected; product count stays unchanged. | IMPLEMENTED |
| CG-COL-23 | `register_product(product)` | Slot count above maximum is rejected; product count stays unchanged. | IMPLEMENTED |
| CG-COL-24 | `register_product(product)` | Zero slot set ID is rejected. | IMPLEMENTED |
| CG-COL-25 | `register_product(product)` | Zero slot rarity mask is rejected. | IMPLEMENTED |
| CG-COL-26 | `register_product(product)` | Zero slot card count is rejected. | IMPLEMENTED |
| CG-COL-27 | `register_product(product)` | Zero slot selection weight is rejected. | IMPLEMENTED |
| CG-COL-28 | `register_product(product)` | Duplicate product ID returns `FT_ERR_ALREADY_EXISTS` and preserves original. | IMPLEMENTED |
| CG-COL-29 | `get_set_entry(id,out)` | Null output returns `FT_ERR_INVALID_ARGUMENT` on live receiver. | IMPLEMENTED |
| CG-COL-30 | `get_product(id,out)` | Null output returns `FT_ERR_INVALID_ARGUMENT` on live receiver. | IMPLEMENTED |
| CG-COL-31 | `get_collection(id,out)` | Null output returns `FT_ERR_INVALID_ARGUMENT` on live receiver. | IMPLEMENTED |
| CG-COL-32 | `open_product(id,state,out)` | Null random-state pointer returns `FT_ERR_INVALID_ARGUMENT`; result remains untouched. | IMPLEMENTED |
| CG-COL-33 | `open_product(id,state,out)` | Null result pointer returns `FT_ERR_INVALID_ARGUMENT`; state remains untouched. | IMPLEMENTED |
| CG-COL-34 | `open_product(id,state,out)` | Zero random state returns `FT_ERR_INVALID_ARGUMENT`; result and quantities remain unchanged. | IMPLEMENTED |
| CG-COL-35 | `open_product(id,state,out)` | Unknown product ID returns `FT_ERR_NOT_FOUND`; state/result/quantities remain unchanged. | IMPLEMENTED |
| CG-COL-36 | `open_product(id,state,out)` | A slot requesting more than the pack-result capacity returns `FT_ERR_FULL` transactionally. | IMPLEMENTED |
| CG-COL-37 | `get_set_entry(id,out)` | Unknown printing ID returns `FT_ERR_NOT_FOUND` and leaves output unchanged. | IMPLEMENTED |
| CG-COL-38 | `get_product(id,out)` | Unknown product ID returns `FT_ERR_NOT_FOUND` and leaves output unchanged. | IMPLEMENTED |
| CG-COL-39 | `get_collection(id,out)` | Unknown printing ID returns `FT_ERR_NOT_FOUND` and leaves output unchanged. | IMPLEMENTED |
| CG-COL-40 | `set_entry_count()` | Receiver U. Require lifecycle abort before reading catalog counts. | IMPLEMENTED |
| CG-COL-41 | `set_entry_count()` | Receiver D. Require lifecycle abort before reading catalog counts. | IMPLEMENTED |
| CG-COL-42 | `product_count()` | Receiver U. Require lifecycle abort before reading catalog counts. | IMPLEMENTED |
| CG-COL-43 | `product_count()` | Receiver D. Require lifecycle abort before reading catalog counts. | IMPLEMENTED |
| CG-COL-44 | `destroy()` | Fresh receiver stays U and releases nothing. | IMPLEMENTED |

## Deck-code functions

Existing bodies in `test_card_game_deck_code.cpp` cover canonical encode/decode, entry and zone ordering normalization, checksum rejection, text truncation, canonical hash changes, and the 500-card limit. Each public function is stateless; output transactions and pointer/lifecycle arguments remain uncovered.

| ID | Function | Independent case and expected result | Status |
|---|---|---|---|
| CG-DECK-01 | `card_game_deck_encode(deck,out)` | Null output returns `FT_ERR_INVALID_ARGUMENT`. | IMPLEMENTED |
| CG-DECK-02 | `card_game_deck_encode(deck,out)` | Valid deck with default-constructed `ft_string` output succeeds; `ft_string::move` initializes the destination and adopts the encoded string. | IMPLEMENTED |
| CG-DECK-03 | `card_game_deck_encode(deck,out)` | Zone count above the maximum is rejected; output is unchanged. | IMPLEMENTED |
| CG-DECK-04 | `card_game_deck_encode(deck,out)` | Duplicate zone ID is rejected; output is unchanged. | IMPLEMENTED |
| CG-DECK-05 | `card_game_deck_encode(deck,out)` | Zone entry count above the maximum is rejected; output is unchanged. | IMPLEMENTED |
| CG-DECK-06 | `card_game_deck_encode(deck,out)` | Zero definition ID is rejected; output is unchanged. | IMPLEMENTED |
| CG-DECK-07 | `card_game_deck_encode(deck,out)` | Zero quantity is rejected; output is unchanged. | IMPLEMENTED |
| CG-DECK-08 | `card_game_deck_encode(deck,out)` | Unrecognized flag bits are rejected; output is unchanged. | IMPLEMENTED |
| CG-DECK-09 | `card_game_deck_encode(deck,out)` | Existing 501-card rejection already verifies the error. Add a check that the prior output stayed byte-for-byte unchanged. | CORRECTED |
| CG-DECK-10 | `card_game_deck_encode(deck,out)` | Duplicate `(definition_id, printing_id)` in printing mode is rejected; output is unchanged. | IMPLEMENTED |
| CG-DECK-11 | `card_game_deck_encode(deck,out)` | Duplicate definition ID in non-printing mode is rejected; output is unchanged. | IMPLEMENTED |
| CG-DECK-12 | `card_game_deck_decode(input,out)` | Null deck output returns `FT_ERR_INVALID_ARGUMENT`. | IMPLEMENTED |
| CG-DECK-13 | `card_game_deck_decode(input,out)` | Use a fresh input string and valid output address. Require lifecycle abort before inspecting or writing the decoded output. | IMPLEMENTED |
| CG-DECK-14 | `card_game_deck_decode(input,out)` | Text longer than the documented maximum is rejected without changing output. | IMPLEMENTED |
| CG-DECK-15 | `card_game_deck_decode(input,out)` | Invalid Base64URL alphabet is rejected without changing output. | IMPLEMENTED |
| CG-DECK-16 | `card_game_deck_decode(input,out)` | An ordinary local fixture for an unsupported format revision is rejected without changing output. | IMPLEMENTED |
| CG-DECK-17 | `card_game_deck_decode(input,out)` | A local codec fixture containing duplicate zone IDs is rejected without changing output. | IMPLEMENTED |
| CG-DECK-18 | `card_game_deck_decode(input,out)` | A local codec fixture containing unsorted entries is rejected without changing output. | IMPLEMENTED |
| CG-DECK-19 | `card_game_deck_decode(input,out)` | A local codec fixture containing duplicate entries is rejected without changing output. | IMPLEMENTED |
| CG-DECK-20 | `card_game_deck_hash(deck,out)` | Null hash output returns `FT_ERR_INVALID_ARGUMENT`. | IMPLEMENTED |
| CG-DECK-21 | `card_game_deck_hash(deck,out)` | Invalid deck fields are rejected and prefilled hash output remains unchanged. | IMPLEMENTED |
| CG-DECK-22 | `card_game_deck_decode(input,out)` | Use a live destroyed input string and writable output. Require lifecycle abort before decoding. | IMPLEMENTED |
| CG-DECK-23 | `card_game_deck_encode(deck,out)` | Produce output into a destroyed string via explicit move. Verify final bytes against an ordinary initialized sibling. | IMPLEMENTED |

## RNG helper

`card_game_rng.hpp` provides the header-only `card_game_random_next(uint64_t *state)` xorshift64* step. Collection tests assert a seeded pack sequence and final seed, but no test directly identifies this helper's fixed input/output transition. Null state is excluded: the helper dereferences its pointer and has no null contract.

| ID | Function | Independent case and expected result | Status |
|---|---|---|---|
| CG-RNG-01 | `card_game_random_next(&state)` | For seed `0x123456789abcdef1`, assert returned word `0x7016343d3c81661c` and advanced state `0x69cf1fdabcd68fcc`. | IMPLEMENTED |
| CG-RNG-02 | `card_game_random_next(&state)` | Zero state returns zero and remains zero, documenting the absorbing state without dereferencing invalid memory. | IMPLEMENTED |

## Transfer expectations and count

The format move implementation currently returns FT_ERR_INVALID_STATE for both U and D sources. Use the authoritative lifecycle contract for these cases. U requires abort and D requires propagation. Collection has no copy/move API. Deck records are ordinary values. The deck encoder intentionally produces a string into the destination; the decoder's input string must be initialized.

**Original audit count.** 104 missing cases, including 45 lifecycle or ownership cases and 59 ordinary regression cases. One existing-body correction, CG-DECK-09 in test_card_game_deck_code_supports_five_hundred_cards. CARDGAME-L14a stays canonical for repeated collection destruction.
