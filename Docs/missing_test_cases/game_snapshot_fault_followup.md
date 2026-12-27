# Game snapshot and persistence failure stages

**Implemented 29/29**  Character save and restore failures, invalid operands and retries are covered. [Evidence](game_spatial_inventory_regression_batch.md)

These are independent cases for the character checkpoint producer, equipment and quest restoration, and inventory loading. The existing inventory revision checklist tracks revision parsing. The runtime checklist tracks separate world-level argument guards. Use a valid local checkpoint or an ordinary in-memory JSON group with one selected field omitted. No remote service or external save is needed.

| ID | Owner and state or site | Required assertion | Status |
|---|---|---|---|
| GSNP-01 | `game_character_save_snapshot`, output U | Use an active character and inventory. Abort before capturing inventory or allocating scratch storage. This producer assigns into a caller-prepared string. | IMPLEMENTED |
| GSNP-02 | `game_character_save_snapshot`, output D | Use the same valid inputs with a live destroyed string. Abort before scratch work. | IMPLEMENTED |
| GSNP-03 | `game_character_save_snapshot`, character U | Use a separate active inventory and prepared output. Abort before inventory capture or scratch work. | IMPLEMENTED |
| GSNP-04 | `game_character_save_snapshot`, character D | Explicitly destroy the character. Keep the separately owned inventory active and require the same early abort. | IMPLEMENTED |
| GSNP-05 | `game_character_save_snapshot`, inventory U | Use an active character and output with a separate fresh inventory. Abort at the inventory argument guard. | IMPLEMENTED |
| GSNP-06 | `game_character_save_snapshot`, inventory D | Use a separate explicitly destroyed inventory and keep the character active. Require the early abort. | IMPLEMENTED |
| GSNP-07 | Checkpoint inventory lock failure | Enable thread safety only on the supplied inventory. Observe the error at the inventory lock and require the old output to survive. | IMPLEMENTED |
| GSNP-08 | Checkpoint character lock failure | Keep inventory unguarded. Enable only the character mutex, fail its initial capture lock and require the exact error with unchanged output. | IMPLEMENTED |
| GSNP-09 | Checkpoint skill capture lock failure | Enable thread safety only on one stored skill. Verify the callback reached that skill, returns its lock error and preserves the output. | IMPLEMENTED |
| GSNP-10 | Checkpoint equipment item lock failure | Enable only an equipped item's mutex. Verify the top-level producer propagates the capture error and retains the old output. The private capture helper already has direct coverage. | IMPLEMENTED |
| GSNP-11 | Initial checkpoint byte-buffer reserve | Allow inventory capture, then deny the initial encoder reserve. Require `FT_ERR_NO_MEMORY`, unchanged output and no retained scratch owner. | IMPLEMENTED |
| GSNP-12 | Skill record staging allocation | Add one active skill. Permit encoder reserve and deny the skill record collection's growth. Require cleanup and unchanged output. | IMPLEMENTED |
| GSNP-13 | Encoder reserve after successfully capturing skills | Target the later reserve using an active skill. Verify earlier allocations and collection completed before denying this allocation. Preserve output. | IMPLEMENTED |
| GSNP-14 | Assigning encoded checkpoint into output | Make the previous output too small for the finished checkpoint. Deny only its final assignment growth and verify the exact error, unchanged previous bytes, and successful retry. | IMPLEMENTED |
| GSNP-15 | `deserialize_inventory`, item object allocation | Deserialize a valid single-item inventory, allow inventory setup and the item's scalar initialization, then deny object allocation before wrapping it. Require a returned `FT_ERR_NO_MEMORY` and no item publication. Throwing `new` currently crosses this boundary. | IMPLEMENTED |
| GSNP-16 | `deserialize_inventory`, shared item control block allocation | Allow object allocation, then deny ownership bookkeeping. Require no item publication, no leaked object, and an exact error. | IMPLEMENTED |
| GSNP-17 | `deserialize_equipment`, item object allocation | Use one valid populated slot and deny its object allocation after constructing the staged scalar item. Require a returned error and no live equipment replacement. | IMPLEMENTED |
| GSNP-18 | `deserialize_equipment`, shared item control block allocation | Allow the staged slot object, deny ownership bookkeeping and require its release with unchanged live equipment. | IMPLEMENTED |
| GSNP-19 | `deserialize_quest`, reward item object allocation | Use one valid reward and deny allocation of the owner object. Require `FT_ERR_NO_MEMORY`, no leaked reward and no incomplete entry publication. | IMPLEMENTED |
| GSNP-20 | `deserialize_quest`, reward item control block allocation | Allow object allocation, deny ownership bookkeeping, and require cleanup and exact failure. | IMPLEMENTED |
| GSNP-21 | `deserialize_quest`, reward list growth | Permit object and control block creation. Fill to the vector's actual inline capacity before the target push and deny the growth allocation. Require an error rather than returning success with a missing reward. | IMPLEMENTED |
| GSNP-22 | `deserialize_inventory`, missing capacity | Begin with writer-produced fields and omit only capacity. Verify the required-field error and no item publication. | IMPLEMENTED |
| GSNP-23 | `deserialize_inventory`, missing weight limit | Omit only the weight limit. Verify required-field error and no item publication. | IMPLEMENTED |
| GSNP-24 | `deserialize_inventory`, missing current weight | Omit only current weight. Verify required-field error and no serialized items installed. | IMPLEMENTED |
| GSNP-25 | `deserialize_inventory`, missing used slots | Omit only used slots. Verify required-field error and no serialized items installed. | IMPLEMENTED |
| GSNP-26 | `deserialize_inventory`, missing item count | Omit only item count. Verify required-field error, rather than a successful empty restore. | IMPLEMENTED |
| GSNP-27 | `deserialize_quest`, description allocation failure | Deny the exact temporary string initialization with all other fixture data ready. Require no success result or partial description replacement. | IMPLEMENTED |
| GSNP-28 | `deserialize_quest`, objective allocation failure | Allow successful description processing first and deny the later objective initialization. Preserve the prior objective and propagate its error. | IMPLEMENTED |
| GSNP-29 | `game_world::save_to_buffer`, output D | An intentional owned-buffer producer can reinitialize a destroyed output. Save a valid local game and verify exact checkpoint bytes with a separate active sibling output. The fresh output state already has coverage. | IMPLEMENTED |

GSNP-01 through GSNP-06 use the guard fixture with live supporting objects. The production guards run before local checkpoint storage is constructed. The Windows run checks the abort signal. Test-only allocation selectors cover three standard-library staging sites. Final output growth uses the allocator failure controller.

Existing bodies cover ordinary checkpoint equality with the world codec, successful restore, the private equipped-item capture lock failure, and inventory partial-load behavior when an item cannot fit. The standalone checkpoint currently captures character scalar attributes separately from the lock covering skills. The exact consistency contract for concurrent mutation still needs review. No atomic rollback is assumed for legacy quest or inventory restoration.

**Count.** All 29 implemented, including 18 lifecycle or resource ownership cases (GSNP-01 through 06, 11 through 21 and 29).
