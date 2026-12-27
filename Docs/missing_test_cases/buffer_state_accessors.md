# Buffer state and diagnostic accessor audit

[Verified Buffer results and case index](buffer_implementation_batch.md) cover the 219 planned cases and BUF-OP-22a/b. The review labels below record the original audit.

Native Windows static audit of the `ft_byte_buffer` query/accessor slice in `byte_buffer.hpp`: data/size/capacity/cursor/fixed-mode/initialization/thread-safety and error queries. The accepted [Buffer checklist](buffer.md) already contains the lifecycle guards and operation inventory; this supplement maps each accessor to exact assertions and distinguishes constructed objects from raw storage fixtures. No code, tests, or builds changed or run.

## Public accessor map

| Public method | Source outcome | Exact FT_TEST evidence | Fixture form and status |
|---|---|---|---|
| `data()` | Returns the buffer's owned data pointer after the lifecycle guard; success sets last error to success. | `test_buffer_byte_buffer_lifecycle_move_transfers_ownership_and_resets_source` asserts the destination receives the exact pointer saved from the source; ordinary byte tests compare contents through `data()`. | **Constructed objects** (`ft_byte_buffer source/destination/buffer;`, then initialize). COVERED for owned pointer/data and move ownership. No separate empty-buffer pointer contract was found, so no null-on-empty case is assigned. |
| `size()` | Returns stored byte count. | `test_buffer_byte_buffer_append_and_read_bytes` checks size after append; `test_buffer_byte_buffer_lifecycle_destroy_is_idempotent_and_reinitializes` checks zero after default initialization; copy/prepend/self-append cases check resulting sizes. | **Constructed objects**. COVERED for empty and populated states. |
| `capacity()` | Returns storage capacity. | `test_buffer_byte_buffer_sized_append_commits_only_complete_writes` checks retained capacity after failed and successful sized appends; `test_buffer_byte_buffer_shrink_to_fit_reduces_capacity` checks pre/post values; lifecycle tests check initialized capacity. | **Constructed objects**. COVERED for initialized, failed-write preservation, growth/shrink. |
| `read_position()` | Returns cursor offset. | `test_buffer_byte_buffer_consume_advances_read_position` checks cursor after consume; append/read and prepend/self-append cases assert preservation/alignment. | **Constructed objects**. COVERED for advancement and retained position. |
| `remaining()` | Returns `size - read_position` when the cursor is valid, otherwise zero. | `test_buffer_byte_buffer_append_and_read_bytes` asserts full remaining then zero after read; `..._consume_advances_read_position` checks one remaining byte; prepend integration body checks cursor-aligned remainder. | **Constructed objects**. COVERED for full, empty, and partially consumed states. No API permits an invalid cursor through valid calls; corrupted-private-state handling is not counted. |
| `is_fixed_capacity()` | Returns fixed/growable mode. | `test_buffer_byte_buffer_fixed_capacity_rejects_growth` asserts fixed mode; lifecycle default reinitialize asserts growable mode; copy/move and reader bodies verify mode transfer/initialization. | **Constructed objects**. COVERED. |
| `is_initialised()` | Returns true only for initialized state; intentionally has no abort guard. | `test_buffer_byte_buffer_lifecycle_destroy_is_idempotent_and_reinitializes` asserts false on a default object, true after initialization, false after destroy, and true after reinitialize. `..._move_from_destroyed_source_destroys_destination` covers a destroyed receiver. | **Constructed objects**. COVERED across default/initialized/destroyed states. |
| `is_thread_safe()` | Reports whether the optional per-buffer recursive mutex is present; valid only for initialized objects. | `test_buffer_byte_buffer_thread_safety_toggle` asserts false → true → false through public toggles; lifecycle move body checks mutex transfer and destination cleanup. | **Constructed objects**. COVERED for both states and ownership transfer. Separate U/D abort gaps remain the existing BUF-G24-U/D aliases. |
| `get_error()` | Returns the class thread-local last error; allowed after destroy, aborts only while uninitialized. | `test_buffer_byte_buffer_search_peek_skip_and_slice_helpers` reads `FT_ERR_SUCCESS` then `FT_ERR_NOT_FOUND` after missing search. Lifecycle destroy test queries success after destroy; destroyed-source copy checks destination success. | **Constructed objects**. COVERED for success, a non-success status, and destroyed state. U-state abort remains existing BUF-G26-U. |
| `get_error_str()` | Returns `ft_strerror` for the class thread-local last error; allowed after destroy, aborts only while uninitialized. | Lifecycle destroy test compares the destroyed object's string to `ft_strerror(FT_ERR_SUCCESS)`. No inspected body calls it after a failing operation. | **Constructed object**. **MISSING BUF-QE-01**: trigger `FT_ERR_NOT_FOUND` with `find`, then assert `get_error_str()` equals `ft_strerror(FT_ERR_NOT_FOUND)`. This is distinct from the covered success-string and from the existing uninitialized abort gap BUF-G27-U. |

## Fixture and dedup notes

- Every cited test body declares a real automatic `ft_byte_buffer` object and uses its constructor before invoking valid accessors. This slice contains no raw backing-storage fixture and no placement-new or reinterpret-cast setup. The separate raw-storage audit should own any broader fixture corrections; this ledger only records the evidence form.
- `get_error()` and `get_error_str()` do not update `_last_error` by contract. Other query methods call `set_error(FT_ERR_SUCCESS)` in source. No additional missing case is counted for every query's success-channel write; a cross-method all-getters error-reset sweep would bundle separate API entries and is not needed to establish the return values here.
- The error string case is counted separately because the API returns a distinct public result (`const char *`) and the existing assertion only exercises success text. Keep BUF-QE-01 independent from `get_error()`'s already covered numeric error.
- This audit found no allocation/native resource seams, raw memory spans, or security findings in these accessors. It does not duplicate BUF-G17–G24 guard cases or other `buffer.md` operation cases.

- Error ownership wording is inconsistent: `Libft/AGENTS.md` requires static thread-local state shared per thread, and `byte_buffer.hpp` declares `static thread_local int32_t _last_error`; `Buffer/README.md` calls it object-local. The source matches AGENTS, but the README should be reconciled before any test asserts cross-instance isolation. Treat per-object independence as a documentation/contract question, not a counted case.

## Count

**1 new missing registration:** BUF-QE-01 (`get_error_str()` after a non-success operation). The remaining query outcomes are covered by exact body assertions, with the noted existing U/D lifecycle-guard aliases preserved.


