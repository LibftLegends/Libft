# CardGame engine snapshot and publication failures

**Implementation status**  14 of 14 cases implemented. Existing test corrections completed 1/1. See [snapshot](cardgame_snapshot_implementation_batch.md) and the [CardGame tracker](cardgame_module_review.md). The original audit describes the code before these changes.

The existing engine tests already cover initialization allocation rollback, command callback rollback, and unchanged snapshots/deltas after early allocation failure. Existing leaf-ledger capture and clone tests do not exercise rollback of the complete engine-owned snapshot. Each case below fails one selected allocation after observing that earlier work succeeded. Use ordinary local engine fixtures and the existing CMA failure controller or a named test seam when equal-size allocations make ordinal evidence ambiguous.

| ID | Boundary and selected stage | Required assertion | Status |
|---|---|---|---|
| CSF-01 | `get_snapshot`, host-intent copy allocation | Permit the candidate and a nonempty event copy, then deny copying valid queued host-intent records. Keep all existing output owners and sequences unchanged. | IMPLEMENTED |
| CSF-02 | `get_snapshot`, zone entries copy | Use populated zones and fail the exact entry allocation after capturing the earlier host-intent data. Preserve existing snapshot and release candidate owners. | IMPLEMENTED |
| CSF-03 | `get_snapshot`, resource pool records copy | Include a valid nonempty pool and other earlier candidate owners. Fail the pool copy. Assert original snapshot, exact cleanup and retry. | IMPLEMENTED |
| CSF-04 | `get_snapshot`, resource unit records copy | Allow the candidate's resource pools to allocate, then fail unit copy. Verify the pools are released with the candidate. | IMPLEMENTED |
| CSF-05 | `get_snapshot`, allowance record copy | Give the live engine a valid allowance, fail exactly allowance capture and check release of earlier staged resources. | IMPLEMENTED |
| CSF-06 | `get_snapshot`, choice record copy | Use an ordinary pending choice, allow earlier snapshots, and deny the choice-record allocation. Keep old output owners intact. | IMPLEMENTED |
| CSF-07 | `get_snapshot`, usage-limit record copy | Use an ordinary registered limit and deny the final leaf allocation. Verify all staged resources are released without changing the existing output. | IMPLEMENTED |
| CSF-08 | `serialize_snapshot`, output vector growth | Permit full engine snapshot capture, then deny finalized wire staging. Require exact allocation error and unchanged caller bytes. | IMPLEMENTED |
| CSF-09 | `apply_snapshot`, before-state capture | With a valid target snapshot ready, fail before-state capture first. Verify target engine hash stays the same and it can apply on retry. | IMPLEMENTED |
| CSF-10 | `apply_delta`, before-state capture | Use a valid changed-player delta against its matching baseline and deny the fallback snapshot creation. Verify engine hash and sequence remain unchanged. | IMPLEMENTED |
| CSF-11 | `create_delta`, nested capture failure | Compare against a valid populated baseline, let the current snapshot start and fail its populated zone copy. Preserve the old delta's ownership and identity, then retry. | IMPLEMENTED |
| CSF-12 | `restore_snapshot`, candidate host-intent storage | Produce valid local snapshot bytes containing one pending host intent. Fail only candidate host-intent allocation after the header and earlier state are decoded. Require unchanged destination and no leak. | IMPLEMENTED |
| CSF-13 | `get_snapshot`, null output | Use an active engine, require invalid argument and no capture allocation. | IMPLEMENTED |
| CSF-14 | `create_delta`, null output | Use a valid baseline and active engine. Require invalid argument before allocating the candidate. | IMPLEMENTED |

The current engine snapshot ordinal-two test builds a nonempty event source but checks only the status and old output. Strengthen `test_card_game_engine_snapshot_failure_preserves_destination` to verify the candidate allocation succeeded and the event-copy allocation was the one denied, then verify both failed and repeated capture leave the expected ownership state. This is one existing registration with a fixture correction.

**Original audit count.** 14 missing cases, including 12 resource ownership cases and two ordinary argument cases. One existing-body correction.
