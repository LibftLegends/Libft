# CardGame operation queue and host-intent snapshot owners

**Implementation status**  53 of 53 cases implemented. Existing test corrections completed 2/2. See [buffer](cardgame_buffer_implementation_batch.md) and the [CardGame tracker](cardgame_module_review.md). The original audit describes the code before these changes.

One row is one independently runnable native test. U, D and I indicate default-constructed, destroyed and initialized live objects. Use real successful initialization/destruction during setup. Inactive receivers and uninitialized sources abort under the lifecycle contract. Destroyed source propagation for explicit moves and copy initialization is a separate successful operation. Check diagnostic context and when the guard ran through the native Windows child fixture.

The engine snapshot and delta records are intentionally prepared by engine operations with nested owner members. The present matrix covers the two standalone lifecycle owners. Direct engine lifecycle and snapshot/delta glue are audited separately.

| ID | Owner and operation | Exact fixture | Required result | Status |
|---|---|---|---|---|
| CGHO-01 | `card_game_host_intent_snapshot::get_count` | receiver U | Assert lifecycle abort with a valid writable output sentinel. | IMPLEMENTED |
| CGHO-02 | `card_game_host_intent_snapshot::get_count` | receiver D | Assert lifecycle abort with a valid writable output sentinel. | IMPLEMENTED |
| CGHO-03 | `card_game_host_intent_snapshot::get_record` | receiver U | Assert lifecycle abort with a valid writable output sentinel. | IMPLEMENTED |
| CGHO-04 | `card_game_host_intent_snapshot::get_record` | receiver D | Assert lifecycle abort with a valid writable output sentinel. | IMPLEMENTED |
| CGHO-05 | `card_game_operation_buffer::clear` | receiver U | Require lifecycle abort before reading or mutating the buffer or writing an output. | IMPLEMENTED |
| CGHO-06 | `card_game_operation_buffer::clear` | receiver D | Require lifecycle abort before reading or mutating the buffer or writing an output. | IMPLEMENTED |
| CGHO-07 | `card_game_operation_buffer::append_host_intent` | receiver U | Require lifecycle abort before reading or mutating the buffer or writing an output. | IMPLEMENTED |
| CGHO-08 | `card_game_operation_buffer::append_host_intent` | receiver D | Require lifecycle abort before reading or mutating the buffer or writing an output. | IMPLEMENTED |
| CGHO-09 | `card_game_operation_buffer::size` | receiver U | Require lifecycle abort before reading or mutating the buffer or writing an output. | IMPLEMENTED |
| CGHO-10 | `card_game_operation_buffer::size` | receiver D | Require lifecycle abort before reading or mutating the buffer or writing an output. | IMPLEMENTED |
| CGHO-11 | `card_game_operation_buffer::get` | receiver U | Require lifecycle abort before reading or mutating the buffer or writing an output. | IMPLEMENTED |
| CGHO-12 | `card_game_operation_buffer::get` | receiver D | Require lifecycle abort before reading or mutating the buffer or writing an output. | IMPLEMENTED |
| CGHO-13 | `card_game_operation_buffer::append` | receiver U | Pass a valid ordinary operation. Require abort at the owner guard before checking the operation. | IMPLEMENTED |
| CGHO-14 | `card_game_operation_buffer::append` | receiver D | Pass a valid ordinary operation. Require abort at the owner guard before checking the operation. | IMPLEMENTED |
| CGHO-15 | `card_game_host_intent_snapshot::initialize` | active receiver | Require duplicate-initialize abort before the prior allocation changes. For the snapshot use its raw-record initializer. | IMPLEMENTED |
| CGHO-16 | `card_game_host_intent_snapshot::initialize` | receiver D | Require successful reinitialization after real destruction, with clean expected storage. | IMPLEMENTED |
| CGHO-17 | `card_game_host_intent_snapshot::destroy` | receiver U | Assert success and no state change. Use a lifecycle observation seam to distinguish U from D. | IMPLEMENTED |
| CGHO-18 | `card_game_host_intent_snapshot::destroy` | receiver D | Assert success and no state change. Use a lifecycle observation seam to distinguish U from D. | IMPLEMENTED |
| CGHO-19 | `card_game_host_intent_snapshot::move` | uninitialized source, active destination | Require abort before freeing the destination. | IMPLEMENTED |
| CGHO-20 | `card_game_host_intent_snapshot::move` | source D, destination U | Require D propagation and correct cleanup of any prior destination ownership. | IMPLEMENTED |
| CGHO-21 | `card_game_host_intent_snapshot::move` | source D, destination D | Require D propagation and correct cleanup of any prior destination ownership. | IMPLEMENTED |
| CGHO-22 | `card_game_host_intent_snapshot::move` | source D, destination I | Require D propagation and correct cleanup of any prior destination ownership. | IMPLEMENTED |
| CGHO-23 | `card_game_host_intent_snapshot::move` | source I, destination U | Transfer the actual allocation identity and contents, source ends D, and release exactly once. | IMPLEMENTED |
| CGHO-24 | `card_game_host_intent_snapshot::move` | source I, destination D | Transfer the actual allocation identity and contents, source ends D, and release exactly once. | IMPLEMENTED |
| CGHO-25 | `card_game_host_intent_snapshot::move` | source I, destination I | Transfer the actual allocation identity and contents, source ends D, and release exactly once. | IMPLEMENTED |
| CGHO-26 | `card_game_host_intent_snapshot::move` | active self | Require success and unchanged live storage. | IMPLEMENTED |
| CGHO-27 | `card_game_operation_buffer::initialize` | active receiver | Require duplicate-initialize abort before the prior allocation changes. For the snapshot use its raw-record initializer. | IMPLEMENTED |
| CGHO-28 | `card_game_operation_buffer::initialize` | receiver D | Require successful reinitialization after real destruction, with clean expected storage. | IMPLEMENTED |
| CGHO-29 | `card_game_operation_buffer::destroy` | receiver U | Assert success and no state change. Use a lifecycle observation seam to distinguish U from D. | IMPLEMENTED |
| CGHO-30 | `card_game_operation_buffer::destroy` | receiver D | Assert success and no state change. Use a lifecycle observation seam to distinguish U from D. | IMPLEMENTED |
| CGHO-31 | `card_game_operation_buffer::move` | uninitialized source, active destination | Require abort before freeing the destination. | IMPLEMENTED |
| CGHO-32 | `card_game_operation_buffer::move` | source D, destination U | Require D propagation and correct cleanup of any prior destination ownership. | IMPLEMENTED |
| CGHO-33 | `card_game_operation_buffer::move` | source D, destination D | Require D propagation and correct cleanup of any prior destination ownership. | IMPLEMENTED |
| CGHO-34 | `card_game_operation_buffer::move` | source D, destination I | Require D propagation and correct cleanup of any prior destination ownership. | IMPLEMENTED |
| CGHO-35 | `card_game_operation_buffer::move` | source I, destination U | Transfer the actual allocation identity and contents, source ends D, and release exactly once. | IMPLEMENTED |
| CGHO-36 | `card_game_operation_buffer::move` | source I, destination D | Transfer the actual allocation identity and contents, source ends D, and release exactly once. | IMPLEMENTED |
| CGHO-37 | `card_game_operation_buffer::move` | source I, destination I | Transfer the actual allocation identity and contents, source ends D, and release exactly once. | IMPLEMENTED |
| CGHO-38 | `card_game_operation_buffer::move` | active self | Require success and unchanged live storage. | IMPLEMENTED |
| CGHO-39 | `card_game_host_intent_snapshot::initialize(copy)` | source U, active destination | Require lifecycle abort before overwriting live records. | IMPLEMENTED |
| CGHO-40 | `card_game_host_intent_snapshot::initialize(copy)` | source D, destination U | Require D source propagation, releasing prior destination storage when present. | IMPLEMENTED |
| CGHO-41 | `card_game_host_intent_snapshot::initialize(copy)` | source D, destination D | Require D source propagation, releasing prior destination storage when present. | IMPLEMENTED |
| CGHO-42 | `card_game_host_intent_snapshot::initialize(copy)` | source D, destination I | Require D source propagation, releasing prior destination storage when present. | IMPLEMENTED |
| CGHO-43 | `card_game_host_intent_snapshot::initialize(copy)` | source I, destination U | Verify independent live records, including cleanup of prior destination ownership for I. | IMPLEMENTED |
| CGHO-44 | `card_game_host_intent_snapshot::initialize(copy)` | source I, destination D | Verify independent live records, including cleanup of prior destination ownership for I. | IMPLEMENTED |
| CGHO-45 | `card_game_host_intent_snapshot::initialize(copy)` | source I, destination I | Verify independent live records, including cleanup of prior destination ownership for I. | IMPLEMENTED |
| CGHO-46 | `card_game_host_intent_snapshot::initialize(copy)` | active self | Require successful no-op and unchanged record storage. | IMPLEMENTED |
| CGHO-47 | `card_game_host_intent_snapshot::initialize` | nonempty record allocation fails | Fail exact snapshot record allocation. Require no-memory, D, no leaked allocation, then retry with same owner. | IMPLEMENTED |
| CGHO-48 | `card_game_host_intent_snapshot::initialize(copy)` | copy record allocation fails | Fail the copy allocation, preserve source data and require destination D. Use an active destination to verify prior resources are cleaned. | IMPLEMENTED |
| CGHO-49 | `card_game_operation_buffer::initialize` | operations allocation fails | Fail exactly the initial operations allocation. Require D and retry success. | IMPLEMENTED |
| CGHO-50 | `card_game_host_intent_snapshot::initialize` | null records with count one | Require invalid argument and no publication. | IMPLEMENTED |
| CGHO-51 | `card_game_host_intent_snapshot::get_count` | null output, active receiver | Require the documented invalid-state result; valid follow-up query still works. | IMPLEMENTED |
| CGHO-52 | `card_game_host_intent_snapshot::get_record` | null output, active receiver | Require the documented invalid-state result for an existing index. | IMPLEMENTED |
| CGHO-53 | `card_game_host_intent_snapshot::get_record` | index equal to count, active receiver | Require out-of-range and unchanged output. | IMPLEMENTED |

The existing buffer growth and invalid-intent registrations each append while the buffer is uninitialized and expect a return status before continuing. Remove those setup-time calls when adding the guard. Move the valid inactive-receiver probe into its own child registration. Keep normal capacity crossing, ordinary invalid-intent validation and its separate exact growth failure in the existing evidence after splitting independent outcomes.

Source issues include an ordinary return on double buffer initialization, conversion of U to D by buffer destroy, and copy initialization of host-intent snapshots that delegates to the ordinary initializer even when the destination is already active. The new cases assert the lifecycle contract for those entry points.

**Original audit count.** 53 missing cases, including 49 lifecycle or ownership cases and 4 ordinary regression cases. Two existing registrations need corrections. These cases account for the two-owner scope of historical CARDGAME-L17.
