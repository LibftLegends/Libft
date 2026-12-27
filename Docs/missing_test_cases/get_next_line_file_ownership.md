# GetNextLine FILE ownership focused ledger

[29 additional file and descriptor cases](get_next_line_file_batch.md) passed on Windows and Linux. The report includes the fix for GNL-FOWN-P01 and FND-09l5.

This count-only report audits the `gnl_stream` FILE ownership subset: `init_from_file(FILE*, close_on_reset)`, source replacement/aliasing, `reset()`, `destroy()`, and the initialized destructor. It focuses on direct object fixtures and current FT_TEST assertions. It supplements `get_next_line.md` and does not recount its broader FND-09 FILE rows. No tracker or code/test/build files were edited or run in the original slice. The [module review](get_next_line_module_review.md#stream-state-and-read-inputs) accepts the destroy branch of GNL-FOWN-P01 under the cleanup contract.

## Count and overlap

| Status | Unique cases in this focused ledger |
|---|---:|
| MISSING, additional to the 36-case stream ledger | 11 |
| PROVISIONAL | 1 |
| COVERED by an existing body (evidence only) | 3 |
| UNDECIDABLE / unestimated | 1 |

Do not add the companion ledger's FILE cases to these totals. Existing IDs `FND-09m1` (owned FILE→FD close/replacement), `FND-09m2b` (borrowed FILE reset), `FND-09k2/k3/k5` (FILE move ownership), and `FND-09r1/r2` (FILE destructor ownership) already occupy those broader lifecycle behaviors. This focused addition counts ownership-mode transitions, distinct FILE-to-FILE replacement combinations, explicit `destroy()` ownership, and populated-resource failure rollback that are not asserted by those cases.

## Contract and source behavior

- `GetNextLine/README.md` documents that an owned `FILE *` closes on reset, destruction, or replacement. It specifically instructs callers to pass the same `FILE *` with `close_on_reset == FT_FALSE` before switching to its underlying descriptor if they want the FILE to remain open.
- `Libft/AGENTS.md` lifecycle rules require destroy to finish cleanup and return the first cleanup error. GNL-specific README does not define close-error propagation from `fclose` or rollback of a failed source replacement.
- `get_next_line_stream.cpp::reset_source(retained_file)` calls `fclose` only when `_close_on_reset` is true, `_file_handle` is non-null, and the handle differs from `retained_file`. It ignores `fclose`'s return value, then clears source fields.
- `init_from_file` calls `reset_source(file_handle)` before assigning the new FILE and ownership flag. Pointer identity is the retained alias check. Passing the same FILE pointer therefore avoids closing it while ownership mode changes.
- `init_from_fd` rejects a descriptor equal to `fileno(_file_handle)` only when the current FILE is owned. On success it calls `reset_source(nullptr)`, so owned FILE closes and borrowed FILE stays open.
- `reset()` calls `reset_source(nullptr)` after a successful lock; a lock failure returns before changing the source. `destroy()` disables thread safety, calls reset, then marks destroyed. The destructor calls destroy only while initialized.

## Existing test-body and alias verification

A whole-repository test search for `gnl_stream` found one typed, constructed FILE ownership fixture: `test_gnl_stream_reconfiguring_an_owned_file_releases_it` in `Libft/Test/Test/test_get_next_line.cpp`. Its body creates an actual `FILE *` via `fdopen`, constructs `gnl_stream stream`, and initializes it; it does not use a raw-storage helper or a generic lifecycle template.

The body asserts three separate outcomes, counted as COVERED evidence here:

| ID | Existing body assertion | Status |
|---|---|---|
| GNL-FOWN-C01 | Reinitialize from the exact same owned `FILE *` with `close_on_reset=true`; `fseek` succeeds, so replacement did not close the retained pointer. | COVERED |
| GNL-FOWN-C02 | `init_from_fd(fileno(the_owned_file))` returns `FT_ERR_INVALID_ARGUMENT`; subsequent `fseek` proves the owned FILE remains open after rejection. | COVERED |
| GNL-FOWN-C03 | Replace owned FILE with a different descriptor; `lseek(old_fd,...) == -1` proves the owned FILE was closed; the replacement FD still reads. | COVERED |

`test_gnl_stream_reset_unlocks_mutex` does call reset on a `tmpfile()` configured as owned, but only checks that the mutex is unlocked. It does not assert that the FILE was closed. `test_gnl_stream_reset_lock_failure` and the file/callback lock-failure bodies use no populated FILE source, so they do not prove ownership preservation. No GNL body directly checks `is_thread_safe` or checks FILE ownership during explicit `destroy()` / destructor cleanup.

**Native Windows verification limit:** the existing ownership body uses CRT `lseek`, but its assertion only checks `-1`; it does not capture `errno` and prove `EBADF`. The proposed immediate `EBADF` probe is a test-design criterion, not verified native Windows behavior. CRT invalid-parameter handling may intervene for a closed descriptor. A future Windows FT_TEST should prefer a saved native handle captured while FILE is valid and an OS invalid-handle probe if that avoids CRT behavior. This runtime question does not change the API-case count; no tests were run in this audit.

## Independent candidate cases

Each row below is one fresh, independently runnable FT_TEST behavior. `FILE A/B` mean distinct FILE objects and distinct descriptors. Assertions should hold an external caller alias only when the expected mode is borrowed; after an owned close, tests must not use that invalid FILE pointer.

| ID | Independent case and expected assertion | Existing body evidence | Status |
|---|---|---|---|
| GNL-FOWN-M01 | README-documented alias sequence: configure FILE A as borrowed, call `init_from_fd(fileno(FILE A))`, and assert both the stream's FD read and a later operation on the preserved FILE succeed. The README specifically requires `close_on_reset=false` before switching to the underlying descriptor. This isolates the documented borrowed-FILE/FD alias behavior. | No body tests the documented switch while preserving the FILE. | MISSING |
| GNL-FOWN-M02 | Exact pointer ownership upgrade: configure FILE A as borrowed, call `init_from_file(FILE A, FT_TRUE)`, then reset/destroy and prove its descriptor is closed. Use a seekable `tmpfile()` and `fileno`; after the ownership transition, assert `lseek(fd, 0, SEEK_CUR) == -1`, immediately save `errno`, then assert `errno == EBADF` before any operation can reuse the descriptor. Never dereference or fclose the now-closed FILE pointer. This proves closure, not an exact `fclose` invocation count. | No body tests false→true on the same pointer. | MISSING |
| GNL-FOWN-M03 | Replace owned FILE A with distinct owned FILE B. Replacement closes A; prove closure with an immediate `EBADF` descriptor probe as described for M02; B remains readable until a later reset/destroy, which closes B. | Existing body replaces owned FILE with FD, not a second FILE pointer. | MISSING |
| GNL-FOWN-M04 | Replace owned FILE A with distinct borrowed FILE B. Replacement closes A; reset/destroy preserves B for caller use. | No distinct FILE→FILE replacement body. | MISSING |
| GNL-FOWN-M05 | Replace borrowed FILE A with distinct owned FILE B. Replacement preserves A; subsequent reset/destroy closes B. | No distinct FILE→FILE replacement body. | MISSING |
| GNL-FOWN-M06 | Replace borrowed FILE A with distinct borrowed FILE B. Replacement and reset preserve both caller-owned FILEs; B is the active source until reset. | No distinct FILE→FILE replacement body. | MISSING |
| GNL-FOWN-M07 | Explicit `destroy()` with an owned FILE closes its descriptor and leaves the object destroyed. Use the immediate `EBADF` probe after `destroy()` and do not touch the closed FILE pointer. This proves closure, not an exact `fclose` invocation count. Destructor coverage in FND-09r1 does not prove an explicit destroy assertion. | No body asserts FILE closure after explicit destroy. | MISSING |
| GNL-FOWN-M08 | Explicit `destroy()` with a borrowed FILE leaves the caller's FILE usable while marking the stream destroyed. This is distinct from `reset()` and destructor behavior. | No body asserts borrowed FILE state after explicit destroy. | MISSING |
| GNL-FOWN-M09 | Pass null FILE to `init_from_file` while a valid owned FILE is already active. Returns `FT_ERR_INVALID_ARGUMENT` and preserves the previous owned FILE/source. Current null-argument test uses an empty stream. | No populated-source invalid-argument preservation assertion. | MISSING |
| GNL-FOWN-M10 | Inject `init_from_file` mutex-lock failure while an owned FILE is active. Returns lock error, preserves FILE/source, and a later read or seek succeeds after clearing the override. Existing lock failure test starts with no source. | No populated-source lock-failure preservation assertion. | MISSING |
| GNL-FOWN-M11 | Inject reset lock failure while an owned FILE is active. First reset leaves FILE/source intact; after clearing override, retry reset closes the FILE. Existing reset lock-failure body has no source. | No populated-source lock-failure ownership assertion. | MISSING |
| GNL-FOWN-P01 | Native `fclose` failure during replacement/reset/destroy. Current `reset_source` ignores the return; README says the handle closes but does not define how errors are reported. The generic AGENTS cleanup contract calls for returning the first destroy cleanup error, but there is no deterministic GNL fclose failure seam. | No injected fclose failure body. | PROVISIONAL |
| GNL-FOWN-U01 | Distinct `FILE *` wrappers aliasing the same underlying descriptor. `reset_source` compares pointer identity, not `fileno`; closing owned A might invalidate distinct B if both wrap one descriptor. The README documents only the exact same pointer alias. Whether such duplicate FILE wrappers are supported is unspecified. | No body; no test counted until alias contract is clarified. | UNDECIDABLE |

## Explicit ownership and alias inventory

| Relationship | Current implementation behavior | Count treatment |
|---|---|---|
| Same `FILE *` pointer passed again | `reset_source(new_pointer)` retains that pointer; ownership flag is overwritten with the new argument. | Owned→owned C01; owned→borrowed M01; borrowed→owned M02. |
| FD equals `fileno(current owned FILE)` | `init_from_fd` rejects before `reset_source`; existing test asserts rejection and FILE remains usable. | Covered C02. |
| FD equals `fileno(current borrowed FILE)` | Not rejected by the owned-only guard; reset does not `fclose` borrowed FILE and stores FD. | Not a separate counted case here; caller's FILE remains its responsibility and this is distinct from owned alias protection. |
| Distinct FILE objects, distinct OS descriptors | Old owned FILE closes on replacement; old borrowed FILE stays open; new handle's `close_on_reset` flag controls later cleanup. | M03–M06. |
| Caller holds an alias to an owned FILE pointer | Stream ownership means reset/replacement/destroy/destructor may invalidate the caller's pointer. Tests must not read/close or dereference it after the owning transition; use a saved descriptor and immediate `EBADF` probe instead. | Test-fixture constraint, not an additional behavior row. |
| Source FILE and replacement FILE are distinct pointers over the same OS descriptor | Pointer inequality bypasses retained-file exception and `fclose(old)` can invalidate new wrapper. | U01 pending support contract. |

## Exact unique count

- **MISSING: 11** additional cases (`M01–M11`).
- **PROVISIONAL: 1** native close-error behavior (`P01`).
- **COVERED evidence: 3** existing assertions (`C01–C03`), all in the one typed test body named above.
- **UNDECIDABLE: 1** alias contract (`U01`), excluded from totals.

No source, test, tracker, or build files were changed or run. This is a defensive source review only; the alias issue is a potential ownership hazard identified statically, not reproduced.
