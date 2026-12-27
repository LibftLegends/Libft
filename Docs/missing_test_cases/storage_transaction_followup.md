# Storage transaction fault and rollback cases

[Storage transaction staging draft registrations](storage_staging_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage replication and counter transactions draft registrations](storage_listeners_drafts.md) are awaiting compilation and execution. The original audit follows.

Every missing row is a separate registration. Start with an initialized store and otherwise valid arguments. Observe the targeted failure before checking return status, data, expiration schedule, logical mutation metrics, and callback delivery. Check rollback before a successful retry. Expected expiration pruning should have its own fixture so it cannot hide transaction side effects.

| ID | Status | Test case |
|---|---|---|
| STO-X01 | MISSING | Fail the operation vector's `size()` lock in ordinary `kv_apply` with a nonempty thread-safe vector and an unsynchronized store. Assert the vector error is reported and no store work is attempted. The current early return treats the failed read as an empty batch. |
| STO-X02 | MISSING | Fail the store lock in `kv_apply`, using a thread-safe store and an ordinary initialized vector with one valid SET. Assert `FT_ERR_INVALID_OPERATION` and no mutation or notification, then retry. |
| STO-X03 | MISSING | Fail the clock read during pruning at the start of `kv_apply`. Seed an entry with future expiration, switch to a negative clock result only for the call, and assert the stored values and expiration schedule remain unchanged and no listener runs. |
| STO-X04 | MISSING | Fail reserve of the staged-update vector with nine operations whose first operation updates an existing entry. Verify the reserve fails before copying any update buffers, then verify every original value and the successful retry. |
| STO-X05 | MISSING | Fail growth of the staged-addition vector on the ninth distinct insertion. Confirm the ninth key and value were staged before growth failed and that staging releases their buffers and the earlier staged copies. Verify the store still contains only its original values. |
| STO-X06 | MISSING | Fail final map allocation after all additions have staged successfully. Fill the existing map to its capacity, use short valid records, and arm a site-specific fault at `reserve_relocated_unlocked`. Require the backing storage and original entries to survive and later commit to succeed. |
| STO-X07 | MISSING | Fail copying an addition's value after copying its key. Verify both the key and previous staged entries are released before return and the original map is unchanged. |
| STO-X08 | MISSING | Fail scratch replacement allocation in `kv_compare_and_swap` after a successful expected-value match. Use an ordinary permanent value, assert the original value and mutation count are unchanged, then retry successfully. |
| STO-X09 | MISSING | Call `kv_apply_incrementing` with zero counters and a valid nonempty batch. Assert ordinary SET and DELETE semantics, including dispatch of the original values and the absence of counter rewriting. |
| STO-X10 | MISSING | Attempt to increment a stored empty string. Assert `FT_ERR_INVALID_ARGUMENT` and rollback of the entire batch, with no trailing mutation or notification. |
| STO-X11 | MISSING | Attempt to increment a decimal stored value just below the signed 64-bit minimum. Assert range rejection and unchanged store and listener state. The converter currently saturates to the minimum and the increment path accepts that result. |
| STO-X12 | MISSING | Fail the middle listener after a successful multi-operation `kv_apply`. Observe callbacks in registration order and inspect both committed values from the failing callback. Assert the normalized error, no later delivery, and preservation of the committed batch. This resolves provisional STO-T-P1 using the same dispatcher contract already demonstrated for a single set. |
| STO-X13 | STRENGTHEN | In `test_storage_kv_store_structural_batch_failure_preserves_original_entries`, observe the rejected allocation in the second call. The same operations fail semantically in the first call, so comparing identical statuses cannot establish that the second call reached allocation failure. |
| STO-X14 | STRENGTHEN | In `test_storage_kv_store_update_batch_commits_only_after_all_values_are_staged`, observe the first staged copy succeeding and the second staged copy failing. Also check that neither update's expiration metadata changes. |
| STO-X15 | MISSING | Register a sink with both callback pointers null. Assert `FT_ERR_INVALID_ARGUMENT` and no new listener entry. |
| STO-X16 | MISSING | Fail the replication mutex lock while registering a valid listener in a thread-safe store. Assert the exact error, unchanged listener count and successful registration after retry. |
| STO-X17 | MISSING | Fail registration's vector growth for a ninth distinct listener. Require the previous eight to remain registered in order, and confirm the candidate can be registered after clearing the fault. The existing dispatch fault covers a different vector. |
| STO-X18 | MISSING | Fail the replication mutex lock while unregistering an existing listener. Assert the exact error and outward delivery to that listener after the override is cleared, then remove it successfully. |
| STO-X19 | MISSING | Unregister a callback/context tuple that was never registered. Assert the documented operation error from the missing-entry branch and verify the actual listener still receives notifications. |
| STO-X20 | MISSING | Register a listener whose initial snapshot callback fails. Keep the fixture context alive, require a failure result, and verify the failed registration leaves no callback or context stored for later delivery. Prove a valid retry can register the same tuple. This isolates the ownership question from STO-T-P3. |

## Evidence and boundaries

- The vector-read error, pre-staging lock and clock failures, and staging/commit order are visible in [Storage operations](../../Modules/Storage/storage_kv_store_operations.cpp). The transaction contract is documented in [Storage's public README](../../Modules/Storage/README.md).
- `ft_strtol` consumes the rest of the digits and saturates at the signed bounds without a separate range result. `kv_apply_incrementing` special-cases the upper bound before adding one, so a lower-range overflow can look like a valid counter. [Basic conversion](../../Modules/Basic/basic_strtol.cpp)
- The existing batch tests cover early semantic rejection, duplicate deletes, deletion vector allocation, and isolated staging of a large second update. A 1-byte allocation ceiling aimed at the first key copy is separate from failure after all staging or reserve. [Existing batch bodies](../../Test/Test/test_storage_kv_store_batch.cpp)
- Existing replication tests prove notification after commit for single SET and DELETE operations, independent of observer failure. The new batch dispatch case asserts the ordered operation group and committed multi-key state. [Existing replication bodies](../../Test/Test/test_storage_kv_store_replication.cpp)
- The malformed lifecycle arguments and snapshot persistence paths are tracked separately. Counter working strings may be modified or moved into the store under the documented API. Holding their values stable across every failed transaction needs an explicit contract before adding further cases.

**Count.** 18 missing cases, including one callback ownership case and 17 ordinary cases, plus two existing-body corrections. Native execution is pending.
