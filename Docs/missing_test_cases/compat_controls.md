# Compatebility native input controls

See the [native input control results](compat_controls_batch.md) for current Compatebility test coverage.

This review adds **26 ordinary MISSING cases** and **one existing-body correction**. The DUMB public polling and edge detection cases retain their existing count. No historical MISSING rows are retired.

The [Windows](../../Modules/Compatebility/Compatebility_dumb_controls_win32.cpp), [X11](../../Modules/Compatebility/Compatebility_dumb_controls_linux_x11.cpp), and [macOS](../../Modules/Compatebility/Compatebility_dumb_controls_platform_macos.mm) adapters were matched to the [Windows mouse tests](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) and [DUMB polling tests](../../Test/Test/test_dumb_controls_mouse_delta.cpp). The DUMB polling bodies replace the platform functions, so they verify wrapper state and edge detection. Use fake windows, recorded native calls, and ordinary in-memory samples. Avoid changing the user's cursor, capture, or display. Linux and macOS cases have source and test-body evidence only under the current Windows-only execution requirement.

## Windows input and capture

The existing shim exercises the production mouse-poll implementation, including a centered sample, motion and successful recentering, loss of foreground focus, and failed warp. It assigns capture state directly. It does not exercise native capture registration and release.

| ID | Test and assertion |
|---|---|
| CIN-01 | Register a valid fake capture window. Verify the client rectangle is converted to screen coordinates, then passed to clipping, and capture requests the same window. |
| CIN-02 | Fail the native client-rectangle query during a new registration. Assert there are no clipping, capture, or visibility changes and the existing registered window is preserved. |
| CIN-03 | Let rectangle lookup and first corner conversion succeed, then fail the second corner conversion. Assert no capture or clipping change. |
| CIN-04 | Reregister a captured window while its cursor is already hidden. Assert the visibility counter is not decremented again. |
| CIN-05 | Unregister a different window while capture is active. Assert the active capture and visibility are untouched. |
| CIN-06 | Unregister the matching captured window. Assert clipping is cleared, capture is released, the cursor is shown, and mouse sampling starts with no baseline. |
| CIN-07 | Pass null to registration while a window is captured. Assert it takes the release path with the same captured resource. |
| CIN-08 | Establish a baseline under capture, lose foreground focus, and regain focus at a different cursor position. Assert the first refocused sample produces zero delta. |
| CIN-09 | Fail the native cursor position query after a valid prior sample. Assert the failed sample and the first subsequent successful sample each produce zero delta. |
| CIN-10 | Fail the client rectangle query during a captured mouse sample. Assert no coordinate conversion or warp and that the observed position becomes the next baseline. |
| CIN-11 | Return only the low transition bit for a known virtual key. Assert the control is up. |
| CIN-12 | Select AZERTY and return the down bit for the primary forward key. Assert the AZERTY mapping is used and the alternate query is skipped. |
| CIN-13 | Leave the primary left key up and mark the left arrow down. Assert the alternate satisfies the movement control and was queried after the primary. |

**CIN-S01** adds a third sample to the existing failed-warp body, with the pointer moving after the failed warp and expecting delta from the real prior position. Verify both axes on the first baseline and keep the native warp-call assertions.

Capture registration publishes its window before checking that native clipping and capture succeeded. It ignores clipping failure and does not check the resulting capture owner. Confirm the capture state and rollback contract before defining a new assertion for partial native failure. The mouse sampling guard compares foreground focus only while a capture window is registered. Control-state polling has a separate policy.

## X11 input and pointer sampling

Use the registered-display shim for ordinary queries. A fallback-display case should run in an isolated child so the static connection cache cannot influence it.

| ID | Test and assertion |
|---|---|
| CIN-14 | Fail to open the fallback display while no window is registered. Assert the aggregate poll clears all control outputs, returns zero motion, and issues no key or pointer query. |
| CIN-15 | Supply an ordinary keyboard sample and pointer mask in the aggregate poll. Assert the backend takes one keymap and one pointer sample for all controls. |
| CIN-16 | Return keycode zero for an unmapped symbol beside a set bit in the keymap. Assert that symbol is treated as up. |
| CIN-17 | Return only Button3 in a successful pointer query. Assert secondary mouse control is down and that its single-control poll does not query the keyboard. |
| CIN-18 | Fail the pointer query after a prior successful position. Assert that the first successful sample after failure establishes a fresh baseline with zero motion. |
| CIN-19 | Register a valid window, disable capture, and return two known root positions. Assert the motion is the difference of the samples and no warp is requested. |
| CIN-20 | Enable capture and make the window attribute query fail after a valid pointer sample. Assert no warp occurs and the next sample uses the observed pointer position as its baseline. |
| CIN-21 | Enable capture and return a valid window center and translated root coordinates. Assert the next delta uses the translated center instead of the pre-warp position. |
| CIN-22 | Unregister a different window and then poll. Assert the current display and window remain usable. |

The captured X11 path reads translated coordinates without checking the conversion result. It also uses the expected recenter position without checking whether the pointer moved. Record how failed recentering should affect the baseline before implementing the regression. The fallback connection is held in static storage, with no release in this adapter.

## macOS event queries

| ID | Test and assertion |
|---|---|
| CIN-23 | Fail to create a pointer event after a successful sample. Assert zero motion and that the next valid sample is also a fresh baseline. |
| CIN-24 | Give the captured pointer sample the exact display center. Assert no warp is attempted and the acquired event is released once. |
| CIN-25 | Give the captured pointer sample a known offset from the display center after initialization. Assert the delta and the coordinates passed to warp. |
| CIN-26 | Poll a single-key action with its key up. Assert the key-state adapter performs no alternate key query. |

The macOS adapter still measures displacement from the display center when capture is off. Check how the DUMB caller expects uncaptured motion to behave and whether the window rather than the primary display supplies the relevant coordinates. The current review covers the captured behavior with normal samples.
