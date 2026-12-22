# Game snapshot and persistence failure stages

These are independent cases for the character checkpoint producer, equipment and quest restoration, and inventory loading. The existing inventory revision checklist tracks revision parsing. The runtime checklist tracks separate world-level argument guards. Use a valid local checkpoint or an ordinary in-memory JSON group with one selected field omitted. No remote service or external save is needed.

| ID | Owner and state or site | Required assertion |
|---|---|---|
| GSNP-01 | `game_character_save_snapshot`, output U | Use an active character and inventory. Abort before capturing inventory or allocating scratch storage. This producer assigns into a caller-prepared string. |
| GSNP-02 | `game_character_save_snapshot`, output D | Use the same valid inputs with a live destroyed string. Abort before scratch work. |
| GSNP-03 | `game_character_save_snapshot`, character U | Use a separate active inventory and prepared output. Abort before inventory capture or scratch work. |
| GSNP-04 | `game_character_save_snapshot`, character D | Explicitly destroy the character. Keep the separately owned inventory active and require the same early abort. |
| GSNP-05 | `game_character_save_snapshot`, inventory U | Use an active character and output with a separate fresh inventory. Abort at the inventory argument guard. |
| GSNP-06 | `game_character_save_snapshot`, inventory D | Use a separate explicitly destroyed inventory and keep the character active. Require the early abort. |
| GSNP-07 | Checkpoint inventory lock failure | Enable thread safety only on the supplied inventory. Observe the error at the inventory lock and require the old output to survive. |
| GSNP-08 | Checkpoint character lock failure | Keep inventory unguarded. Enable only the character mutex, fail its initial capture lock and require the exact error with unchanged output. |
| GSNP-09 | Checkpoint skill capture lock failure | Enable thread safety only on one stored skill. Verify the callback reached that skill, returns its lock error and preserves the output. |
| GSNP-10 | Checkpoint equipment item lock failure | Enable only an equipped item's mutex. Verify the top-level producer propagates the capture error and retains the old output. The private capture helper already has direct coverage. |
| GSNP-11 | Initial checkpoint byte-buffer reserve | Allow inventory capture, then deny the initial encoder reserve. Require `FT_ERR_NO_MEMORY`, unchanged output and no retained scratch owner. |
| GSNP-12 | Skill record staging allocation | Add one active skill. Permit encoder reserve and deny the skill record collection's growth. Require cleanup and unchanged output. |
| GSNP-13 | Encoder reserve after successfully capturing skills | Target the later reserve using an active skill. Verify earlier allocations and collection completed before denying this allocation. Preserve output. |
| GSNP-14 | Assigning encoded checkpoint into output | Make the previous output too small for the finished checkpoint. Deny only its final assignment growth and verify the exact error, unchanged previous bytes, and successful retry. |
| GSNP-15 | `deserialize_inventory`, item object allocation | Deserialize a valid single-item inventory, allow inventory setup and the item's scalar initialization, then deny object allocation before wrapping it. Require a returned `FT_ERR_NO_MEMORY` and no item publication. Throwing `new` currently crosses this boundary. |
| GSNP-16 | `deserialize_inventory`, shared item control block allocation | Allow object allocation, then deny ownership bookkeeping. Require no item publication, no leaked object, and an exact error. |
| GSNP-17 | `deserialize_equipment`, item object allocation | Use one valid populated slot and deny its object allocation after constructing the staged scalar item. Require a returned error and no live equipment replacement. |
| GSNP-18 | `deserialize_equipment`, shared item control block allocation | Allow the staged slot object, deny ownership bookkeeping and require its release with unchanged live equipment. |
| GSNP-19 | `deserialize_quest`, reward item object allocation | Use one valid reward and deny allocation of the owner object. Require `FT_ERR_NO_MEMORY`, no leaked reward and no incomplete entry publication. |
| GSNP-20 | `deserialize_quest`, reward item control block allocation | Allow object allocation, deny ownership bookkeeping, and require cleanup and exact failure. |
| GSNP-21 | `deserialize_quest`, reward list growth | Permit object and control block creation. Fill to the vector's actual inline capacity before the target push and deny the growth allocation. Require an error rather than returning success with a missing reward. |
| GSNP-22 | `deserialize_inventory`, missing capacity | Begin with writer-produced fields and omit only capacity. Verify the required-field error and no item publication. |
| GSNP-23 | `deserialize_inventory`, missing weight limit | Omit only the weight limit. Verify required-field error and no item publication. |
| GSNP-24 | `deserialize_inventory`, missing current weight | Omit only current weight. Verify required-field error and no serialized items installed. |
| GSNP-25 | `deserialize_inventory`, missing used slots | Omit only used slots. Verify required-field error and no serialized items installed. |
| GSNP-26 | `deserialize_inventory`, missing item count | Omit only item count. Verify required-field error, rather than a successful empty restore. |
| GSNP-27 | `deserialize_quest`, description allocation failure | Deny the exact temporary string initialization with all other fixture data ready. Require no success result or partial description replacement. |
| GSNP-28 | `deserialize_quest`, objective allocation failure | Allow successful description processing first and deny the later objective initialization. Preserve the prior objective and propagate its error. |
| GSNP-29 | `game_world::save_to_buffer`, output D | An intentional owned-buffer producer can reinitialize a destroyed output. Save a valid local game and verify exact checkpoint bytes with a separate active sibling output. The fresh output state already has coverage. |

Use the native child abort fixture for GSNP-01–06. Capture exact allocation or lock-site evidence before checking the return status, and restore selectors before cleanup and assertions. Where the std and CMA allocation requests have an identical size, select the call site or observe the allocation sequence. A generic small cap may stop serialization before it reaches the named stage. On the equipment path, check the old equipment before retrying.

Existing bodies cover ordinary checkpoint equality with the world codec, successful restore, the private equipped-item capture lock failure, and inventory partial-load behavior when an item cannot fit. The standalone checkpoint currently captures character scalar attributes separately from the lock covering skills. The exact consistency contract for concurrent mutation still needs review. No atomic rollback is assumed for legacy quest or inventory restoration.

**Count.** 29 missing cases, including 18 lifecycle or resource ownership cases (GSNP-01–06, GSNP-11–21 and GSNP-29). Zero additional existing-body corrections.
