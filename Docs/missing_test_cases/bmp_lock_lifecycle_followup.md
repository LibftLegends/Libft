# BMP operation locks and lifecycle diagnostic follow-up

Evidence comes from the lock ordering and return paths in [bmp.cpp](../../Modules/BMP/bmp.cpp), the existing [BMP tests](../../Test/Test/test_bmp.cpp), and the [initial ledger](bmp.md). The existing tests exercise successful use with thread safety enabled. They do not inject operation-lock errors.

## Initialized receiver lock failures

Use an initialized, mutex-enabled image with a small 2×2 asymmetric RGBA pattern. Seed every output before injection. Scope `pt_recursive_mutex_lock_override_error_code` to the selected call, and restore it before ordinary readback and retry. For status-returning calls, also assert the exact stored error before another operation can update it.

| ID | Call | Independent outcome |
|---|---|---|
| BMP-LK-01 | `encoded_size()` | Seed the size output. Assert the injected status and unchanged size. |
| BMP-LK-02 | `encode()` | Use a writable buffer and non-null count. Assert the injected status, zero written count and unchanged buffer. The implementation resets the count before acquiring the lock. |
| BMP-LK-03 | `save()` | Use a test-owned path containing sentinel bytes. Assert the injected status and that the file is unchanged. |
| BMP-LK-04 | `fill()` | Choose channels different from the current pixels. Assert the injected status and unchanged bytes. |
| BMP-LK-05 | `flip_horizontal()` | Use asymmetric columns. Assert the injected status and unchanged bytes. |
| BMP-LK-06 | `flip_vertical()` | Use asymmetric rows. Assert the injected status and unchanged bytes. |
| BMP-LK-07 | `grayscale()` | Use colored pixels. Assert the injected status and unchanged bytes. |
| BMP-LK-08 | `invert_colors()` | Use nonzero color components. Assert the injected status and unchanged bytes. |
| BMP-LK-09 | `adjust_brightness()` | Use a valid nonzero adjustment and unsaturated components. Assert the injected status and unchanged bytes. |
| BMP-LK-10 | `crop()` | Request a smaller in-bounds region. Assert the injected status, same pixel pointer, dimensions and bytes. |
| BMP-LK-11 | `resize_nearest()` | Request different positive dimensions. Assert the injected status, same pixel pointer, dimensions and bytes. |
| BMP-LK-12 | `get_pixel()` | Pass valid coordinates and seed all outputs. Assert the injected status and unchanged channels. |
| BMP-LK-13 | `set_pixel()` | Pass valid coordinates and new channels. Assert the injected status and unchanged bytes. |
| BMP-LK-14 | `data()` | Assert null while the failure is active. After reset assert the original non-null pixel pointer and bytes. |
| BMP-LK-15 | `width()` | Assert zero during the failure, then recover the original nonzero width. |
| BMP-LK-16 | `height()` | Assert zero during the failure, then recover the original nonzero height. |
| BMP-LK-17 | `pixel_size()` | Assert zero during the failure, then recover the original nonzero decoded byte count. |

## Moved-from receiver and diagnostics

BMP's current move leaves the source in D with its own mutex, a supported state evidenced by the retained-mutex test. Under that policy the initializers can still attempt the lock on a live D owner. For the first three rows, move a real thread-safe image, confirm the moved-from source retains its mutex and has empty fields, then inject one lock failure while reinitializing the source. Check exact error, state D and untouched destination. Reset the override and verify a valid retry with the same overload.

| ID | Independent call or outcome |
|---|---|
| BMP-LM-01 | No-argument `initialize()` on the moved-from source returns the injected error without entering I. |
| BMP-LM-02 | `initialize(valid_bytes, size)` on the moved-from source returns the injected error before decoding. |
| BMP-LM-03 | `initialize_rgb(valid_pixels, width, height, FT_TRUE)` on the moved-from source returns the injected error before copying pixels. |
| BMP-LM-04 | Move from an initialized source after a harmless public error has set its class diagnostic. Verify the destination error matches the source value captured before the move. Capture it immediately after seeding the source because BMP's diagnostic is class-wide per thread. `move` currently resets it to success after destination teardown, which conflicts with the documented diagnostic propagation rule. |

BMP-L04 in the original ledger already covers the accepted move from a destroyed source and the destination's resulting state. BMP-LM-04 checks diagnostic propagation for an initialized source separately. Keep the compatibility behavior for the moved-from mutex unless the owning lifecycle contract changes. [Libft lifecycle contract](../../AGENTS.md)

## Abort precedence on a moved-from image

Use a child linked against the test build for each row so the mutex override is available. Construct an initialized image with thread safety enabled, then move its pixels to a separate destination. Confirm the live D receiver retains its instance mutex. Enable the lock override before one call with otherwise valid arguments. Expect lifecycle termination from the indicated method even with the lock fault active. The current methods acquire the mutex first and return a failure or fallback, bypassing the required guard. The original D guard cases cover the usual destroyed receiver with no mutex.

| ID | Call on D receiver with a retained mutex |
|---|---|
| BMP-LG-01 | `encoded_size()` must abort before the lock can return an injected error. |
| BMP-LG-02 | `encode()` must abort before the lock can return an injected error. |
| BMP-LG-03 | `save()` must abort before the lock can return an injected error. |
| BMP-LG-04 | `fill()` must abort before the lock can return an injected error. |
| BMP-LG-05 | `flip_horizontal()` must abort before the lock can return an injected error. |
| BMP-LG-06 | `flip_vertical()` must abort before the lock can return an injected error. |
| BMP-LG-07 | `grayscale()` must abort before the lock can return an injected error. |
| BMP-LG-08 | `invert_colors()` must abort before the lock can return an injected error. |
| BMP-LG-09 | `adjust_brightness()` must abort before the lock can return an injected error. |
| BMP-LG-10 | `crop()` must abort before the lock can return an injected error. |
| BMP-LG-11 | `resize_nearest()` must abort before the lock can return an injected error. |
| BMP-LG-12 | `get_pixel()` must abort before the lock can return an injected error. |
| BMP-LG-13 | `set_pixel()` must abort before the lock can return an injected error. |
| BMP-LG-14 | `data()` must abort before the lock can return an injected error. |
| BMP-LG-15 | `width()` must abort before the lock can return an injected error. |
| BMP-LG-16 | `height()` must abort before the lock can return an injected error. |
| BMP-LG-17 | `pixel_size()` must abort before the lock can return an injected error. |

## Thread-local diagnostics

Use a live initialized peer to read the class diagnostic when the subject's own diagnostic access is invalid. If an assertion reads the subject through a status-updating method, record the diagnostic first. The [authoritative diagnostic rules](../../AGENTS.md#_last_error-contract) require success status for public query methods and preservation across destruction.

| ID | Receiver state | Independent outcome |
|---|---|---|
| BMP-LD-01 | U | Default constructor preserves an existing initialized peer's diagnostic. Seed the live peer using a harmless operation error before constructing the new object. |
| BMP-LD-02 | U | Default owner destructor completes without abort and preserves the existing initialized peer's diagnostic. Seed the peer after constructing the default test owner. |
| BMP-LD-03 | D | Destroyed owner destructor completes without abort or a second release, preserving a seeded peer diagnostic. Seed the peer after explicit teardown. |
| BMP-LD-04 | I | Populated, mutex-enabled owner destructor releases pixels and mutex on scope exit and preserves a seeded peer diagnostic. Check live slots before fixture teardown. |
| BMP-LD-05 | U | Direct no-op `destroy()` stores `FT_ERR_SUCCESS`. Seed a different error through a live same-class peer, destroy the default image, then observe the status through the peer. |
| BMP-LD-06 | D | Direct no-op `destroy()` stores `FT_ERR_SUCCESS`. Explicitly destroy the subject, seed a different error, and repeat destroy before checking it through an initialized peer. |
| BMP-LD-07 | D | Move propagates a destroyed source's saved non-success diagnostic to the destroyed destination. Seed the source using an ordinary failed initialization after preparing the destination. The state propagation itself stays covered by BMP-L04. |

For BMP-L05, verify successful self-move also clears a seeded stale diagnostic. Fold this assertion into that existing inventory case.

| ID | Query | Expected result after seeding an earlier error |
|---|---|---|
| BMP-QD-01 | `data()` | Return non-null pointer to the original pixels and set the class diagnostic to `FT_ERR_SUCCESS`. |
| BMP-QD-02 | `width()` | Return original nonzero width and set the class diagnostic to `FT_ERR_SUCCESS`. |
| BMP-QD-03 | `height()` | Return original nonzero height and set the class diagnostic to `FT_ERR_SUCCESS`. |
| BMP-QD-04 | `pixel_size()` | Return original nonzero byte count and set the class diagnostic to `FT_ERR_SUCCESS`. |
| BMP-QD-05 | `is_initialised()` | Return true and set the class diagnostic to `FT_ERR_SUCCESS`. |
| BMP-QD-06 | `is_thread_safe()` | Return true for a mutex-enabled owner and set the class diagnostic to `FT_ERR_SUCCESS`. |

Under the same contract, BMP-LK-14–17 must record the exact injected diagnostic on fallback. Capture it before clearing the override and performing the successful retry.

**Count.** 23 ordinary cases and 28 lifecycle cases. Native execution is pending.
