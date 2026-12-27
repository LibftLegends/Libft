# Compatebility native rendering windows

[Eight macOS rendering cases](compat_render_drafts.md) passed on the Intel runner. The original audit follows.

See the [software window results](compat_render_batch.md) for current Compatebility test coverage.

This review adds **28 ordinary MISSING cases** and no historical MISSING retirements. The cases target the platform software-window ownership and presentation boundaries. The [Win32](../../Modules/Compatebility/Compatebility_dumb_render_win32.cpp), [X11](../../Modules/Compatebility/Compatebility_dumb_render_linux_x11.cpp), and [macOS](../../Modules/Compatebility/Compatebility_dumb_render_platform_macos.mm) sources were matched to the [DUMB render owner](../../Modules/DUMB/dumb_render.cpp), its [registered lifecycle tests](../../Test/Test/test_dumb_lifecycle.cpp), and the [standalone Win32 lifecycle check](../../Test/Efficiency/Standalone/check_dumb_render_win32_lifecycle.cpp).

Use narrowly scoped native-call shims and track each acquired resource by identity. Seed caller outputs and verify they remain as supplied until the adapter publishes a complete result. Validate call order, release, and error source after injecting failures. A fixture should avoid opening an on-screen window. The existing Win32 standalone check uses a private desktop for actual windows and checks buffer preservation on move, present, window-specific close, destruction, and reopening. The registered lifecycle tests mostly target the DUMB object's initialized and destroyed states. POSIX backends have source and test-body evidence only under the current Windows-only execution requirement.

## Win32

| ID | Test and assertion |
|---|---|
| CRW-01 | Fail the native heap allocation for window state. Assert no-memory, unchanged outputs, and no class registration. |
| CRW-02 | Fail class registration with a native error other than class-already-exists. Assert initialization failure with that native error, state release, and no window creation. |
| CRW-03 | Return class-already-exists from registration. Assert creation proceeds through the existing window class. |
| CRW-04 | Fail window creation after class registration. Assert the native failure is retained, heap state is released, and no device context is acquired. |
| CRW-05 | Create a window and fail acquisition of its device context. Assert that window is destroyed and no device-context release is attempted. |
| CRW-06 | Acquire the window device context and fail DIB creation. Assert that the context, window, and state are released. |
| CRW-07 | Allocate a DIB, then fail creating the compatible memory device context. Assert the DIB and other owned resources are released. |
| CRW-08 | Acquire the memory context and DIB, then fail bitmap selection with null. Assert both are released, no previous bitmap is restored, and outputs stay unpublished. |
| CRW-09 | Give present a client area with zero width. Assert success without a blit. |
| CRW-10 | Fail the native client-rectangle call during presentation. Assert I/O status with the captured native error and no blit. |
| CRW-11 | Return nonempty client geometry and fail the blit. Assert I/O status and that the request used the expected client and framebuffer dimensions. |

The fullscreen path consumes monitor geometry without checking its query result and marks fullscreen enabled without confirming the native transition. Define what to report and which window attributes to retain on failure before writing transition rollback assertions. Check whether the DIB selection helper needs to recognize any failure sentinel beyond the null return currently handled.

## X11

Use a shim that models the appropriate default-screen values and resource ownership without connecting to a display server. Record when render controls are registered and unregistered.

| ID | Test and assertion |
|---|---|
| CRW-12 | Pass a positive width whose row layout exceeds the signed native stride limit. Assert out-of-range before any display or allocation call. |
| CRW-13 | Allocate outer state and fail opening the display. Assert initialization failure, state release, and no window creation. |
| CRW-14 | Open the display, then fail the native window creation. Assert display close and no graphics-context creation. |
| CRW-15 | Create a window, then fail graphics-context creation. Assert the window is destroyed, the display is closed, and no input controls are registered. |
| CRW-16 | Create all native drawing resources including a back buffer, then fail software pixel allocation. Assert back buffer, graphics context, window, and display all release. |
| CRW-17 | Successfully allocate pixels, then fail native image creation. Assert the unowned pixel buffer is freed and the outer creation resources are released. |
| CRW-18 | Report double-buffer support and then fail back-buffer acquisition. Assert window creation remains usable and present targets the window with no swap. |
| CRW-19 | Successfully acquire a back buffer. Assert image transfer targets that buffer, then the matching window is swapped and the display flushed. |
| CRW-20 | Poll with ordinary native client close and non-close events queued. Assert the close atom for the given window sets the output flag while the queue drains. |

The X11 close predicate uses the first client-message data value. Review the intended event identity checks for window, protocol, and payload format. X11 create also leaves fullscreen state false regardless of the initial flag. Define the startup behavior alongside the later fullscreen request. Asynchronous presentation and window-manager failures need an explicit error-reporting contract.

## macOS

Use isolated framework shims and fake objects that track reference ownership. Keep public DUMB lifecycle assertions separate from the failure and rollback checks below.

| ID | Test and assertion |
|---|---|
| CRW-21 | Allow state and render-pixel allocation, then fail allocation of the display-pixel copy. Assert no-memory and release of both the render pixels and state. |
| CRW-22 | Allocate both pixel buffers and fail creating the color space. Assert initialization failure and release of all storage. |
| CRW-23 | Acquire buffers and a color space, then fail window initialization. Assert the color space and buffers release and no delegate is initialized. |
| CRW-24 | Create a window and fail delegate initialization. Assert the window is closed and the backing state is released. |
| CRW-25 | Present a valid framebuffer when the target view lacks its layer. Assert initialization failure without creating a graphics context. |
| CRW-26 | Provide a layer and valid framebuffer, then fail creating the bitmap context. Assert initialization failure without setting the layer contents. |
| CRW-27 | Allow context creation and fail creating its image. Assert the context is released exactly once and the old layer contents remain untouched. |
| CRW-28 | Attempt fullscreen with neither a window screen nor a main screen. Assert initialization failure, unchanged fullscreen state, and no native style or frame change. |

macOS startup calls fullscreen without checking that status. Clarify whether the initial flag is required for successful creation or is a best-effort preference.
