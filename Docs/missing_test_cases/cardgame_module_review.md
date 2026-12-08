# CardGame broader review

The prior five cases cover engine default destruction, self-move, and repeated destruction for resolution stack, replay and collection. Their existing IDs remain canonical.

| Checklist | New cases | Lifecycle or ownership cases | Existing bodies to correct |
|---|---:|---:|---:|
| [Engine receiver and move states](cardgame_engine_guard_followup.md) | 247 | 247 | 0 |
| [Operation buffer and host-intent snapshot](cardgame_engine_buffer_followup.md) | 53 | 49 | 2 |
| [Format, collection, deck codec and RNG](cardgame_format_collection_followup.md) | 104 | 45 | 1 |
| [Zones, usage, resources and allowances](cardgame_zones_resources_followup.md) | 225 | 216 | 1 |
| [Replay, choices, resolution and scripting](cardgame_replay_resolution_followup.md) | 342 | 133 | 2 |
| [Engine snapshot allocation and publication](cardgame_snapshot_fault_followup.md) | 14 | 12 | 1 |
| **Additional cases** | **985** | **702** | **7** |

CardGame has 990 accepted missing cases, including 707 lifecycle or ownership cases and 283 ordinary cases. The new exact destroyed-receiver guards resolve the prior grouped resolution, replay, and collection scope (CARDGAME-L12/L13/L14). Retire those three historical MISSING groups in the net count. Historical provisional rows for the other owners have direct cases but did not contribute to historical MISSING counts.

Ordinary gameplay methods require live owners. Snapshot/delta records and replay loaders have explicit output preparation paths. Preserve teardown of a script bridge after an explicitly destroyed, still-live engine and validate separately supplied engine arguments. Run every abort and allocation case on native Windows after implementation.
