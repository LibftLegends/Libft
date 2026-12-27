# Buffer transfer and cursor follow-up

[Verified Buffer results and case index](buffer_implementation_batch.md) cover the 219 planned cases and BUF-OP-22a/b. The review labels below record the original audit.

Windows static source/test-body audit, 2026-12-07. Scope: direct byte-buffer read/write, transfer, cursor/position, view/search, shrink, and overwrite operations. Lifecycle setup, typed serialization, and thread-safety enable/disable are excluded. Existing cases in `buffer.md` and `foundation_baseline.md` remain authoritative for argument validation, allocation failure, and already-listed transfer lock scenarios. No source, tests, builds, or WSL commands were run.

## Lock failure cases absent from the existing inventories

Each row is one independently runnable `FT_TEST` setup. Initialize the receiver and enable thread safety before setting `pt_recursive_mutex_lock_override_error_code` to a non-success error. Invoke exactly one operation, reset the override before cleanup or accessor calls, and assert the returned/error result plus the held state. Existing tests do not set the recursive-mutex lock override in the direct Buffer test bodies.

| ID | Operation / setup | Expected assertions | Production evidence |
|---|---|---|---|
| BUF-XF-01 | `reserve` on an initialized, mutex-enabled buffer | Returns injected lock error; bytes, capacity, and cursor unchanged. | `reserve`: lock precedes `reserve_internal`; no unlock after failed lock. |
| BUF-XF-02 | `append` requiring growth on an initialized, mutex-enabled buffer | Returns injected lock error; bytes, size, capacity, and cursor unchanged. | `append`: lock precedes `append_internal`, so neither allocation nor mutation begins. |
| BUF-XF-03 | `read` with valid destination and sufficient bytes | Returns injected lock error; destination sentinel and cursor unchanged. | `read`: lock precedes `read_internal`. |
| BUF-XF-04 | `consume` with in-range length | Returns injected lock error; cursor unchanged. | `consume`: lock precedes range check and cursor update. |
| BUF-XF-05 | `set_read_position` with in-range position | Returns injected lock error; cursor unchanged. | `set_read_position`: lock precedes range check and assignment. |
| BUF-XF-06 | `overwrite_u32_le` with in-range offset | Returns injected lock error; bytes and cursor unchanged. | `overwrite_u32_le`: lock precedes bounds check and store. |
| BUF-XF-07 | `find` with a present nonempty needle | Returns `static_cast<ft_size_t>(-1)` and sets error to injected lock error; cursor/data unchanged. | `find`: lock failure has sentinel return plus `_last_error` update. |
| BUF-XF-08 | `peek` with nonnull destination and valid range | Returns injected lock error; destination sentinel and cursor unchanged. | `peek`: lock precedes range checks and copy. |
| BUF-XF-09 | `skip` with in-range length | Returns injected lock error; cursor unchanged. | `skip`: lock precedes range check and cursor update. |
| BUF-XF-10 | `view` with nonnull output pointer and valid range | Returns injected lock error and leaves output pointer null (the method nulls it before locking); bytes/cursor unchanged. | `view`: output reset precedes lock attempt. |
| BUF-XF-11 | `shrink_to_fit` on nonempty buffer with spare capacity | Returns injected lock error; bytes, capacity, and cursor unchanged; no realloc occurs. | `shrink_to_fit`: lock precedes both empty-free and realloc branches. |
| BUF-XF-12 | `slice` from a source with valid range into initialized output | Returns injected source-lock error; output bytes/size/capacity remain unchanged. | `slice`: source lock precedes range check, temporary allocation, and output move. |
| BUF-XF-13 | `append_buffer` self-transfer on mutex-enabled buffer | Returns injected lock error; bytes, size, capacity, cursor unchanged. | Self branch acquires the single buffer lock before `append_internal`; existing BUF-OP-P1a/b concern two distinct buffers. |
| BUF-XF-15 | `prepend_buffer` self-transfer on mutex-enabled buffer | Returns injected lock error; bytes, size, capacity, cursor unchanged. | Self branch acquires the single buffer lock before append and cursor adjustment; distinct-buffer cases are BUF-OP-P2a/b. |
| BUF-XF-16 | `clear` with existing bytes and a nonzero cursor | Returns injected lock error and preserves bytes, size, capacity and cursor. | The lock precedes reset of size and cursor. |
| BUF-XF-17 | `reset_read_position` with a nonzero cursor | Returns injected lock error and preserves the cursor. | The public wrapper delegates to `set_read_position(0)`. This tests error propagation through the reset entrypoint. |

### Held contract and limits

The public methods update `_last_error` to the lock error and return before touching operation data when their initial lock fails. Two-buffer transfers return immediately on first-lock failure. If the second lock fails after the first real lock succeeds, both transfer implementations explicitly unlock the first operand before returning; the current global sticky lock override cannot target that second real lock while allowing the first real lock, as already recorded provisionally in `buffer.md` as BUF-OP-P1c/P2c. Do not duplicate those provisional cases here.

This follow-up adds **16 missing lock-failure cases**. The previously accepted allocation and argument-validation cases retain their IDs.

