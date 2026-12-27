# GPGR window lifecycle follow-up

**All 39 cases passed on Windows.** See the [window test report](gpgr_window_batch.md) for individual registrations and fixes. The original findings below describe the pre-fix baseline.

Native Windows source and registered-body inventory for `ft_gpu_window` and its factory-created Win32 implementation. `ft_gpu_window` is abstract; tests must obtain a concrete owner through `ft_gpu_window::create()`. Use a private desktop / isolated hidden-window fixture for cases that need a live window and OpenGL context. Do not write implementation state directly.

## Existing coverage reconciliation

`Docs/missing_test_cases/gpgr.md` is specifically the shader destroyed-destination case GPG-L01; it does not cover windows. `Docs/missing_test_cases/compat_render_windows.md` owns DUMB's Win32/X11/macOS software-window and presentation shims, not the GPGR OpenGL window owner.

Registered bodies in `Test/Test/test_gpgr_window.cpp` cover factory creation/independent instances, destroy on an uninitialized object followed by a repeated destroy, individual uninitialized getter/cursor aborts (mouse checks are grouped in one registration), self-move, uninitialized move source abort, and destroyed source move into a fresh destination. They do not initialize a real GPGR window or exercise a live Win32 transfer, a destroyed destination, or any guarded query on a destroyed receiver. The Windows `poll_events()` and `swap_buffers()` implementations currently have no lifecycle guards. No native test body or test seam was found for a completed real window/context lifecycle.

## Missing native Windows tests

Each row is one independently asserted outcome. For U use a new factory object; for D call `destroy()` on an object that has been initialized, then destroyed. For live-source cases, initialize actual window/context resources on the private desktop and preserve the HWND/HDC/HGLRC identity through the move. Run aborting calls in separate registrations through the native child abort fixture. GPW-15 and GPW-20 specify the historical GP-L08 and GP-L09 cases.

| ID | Receiver / argument state | Test and required evidence |
|---|---|---|
| GPW-01 | guarded query, receiver D: `get_width` | Abort, matching the existing U-state width test. |
| GPW-02 | guarded query, receiver D: `get_height` | Abort, matching the existing U-state height test. |
| GPW-03 | guarded query, receiver D: `should_close` | Abort, matching the existing U-state close test. |
| GPW-04 | guarded query, receiver D: `get_mouse_x` | Abort. Existing U-state mouse query is asserted only inside a grouped registration. |
| GPW-05 | guarded query, receiver D: `get_mouse_y` | Abort. |
| GPW-06 | guarded query, receiver D: `was_mouse_clicked` | Abort. |
| GPW-07 | guarded query, receiver D: `primary_press_count` | Abort. |
| GPW-08 | guarded query, receiver D: `was_settings_key_pressed` | Abort. |
| GPW-09 | guarded mutator, receiver D: `set_cursor_visible(FT_FALSE)` | Abort before cursor capture registration changes. |
| GPW-10 | `poll_events`, receiver U | Lifecycle abort required by the authoritative lifecycle contract; current Win32 method has no guard. |
| GPW-11 | `poll_events`, receiver D | Lifecycle abort required; current Win32 method has no guard. |
| GPW-12 | `swap_buffers`, receiver U | Lifecycle abort required; current Win32 method silently no-ops when `_dc` is null. |
| GPW-13 | `swap_buffers`, receiver D | Lifecycle abort required; current Win32 method silently no-ops when `_dc` is null. |
| GPW-14 | `initialize`, receiver I | Second initialization aborts. The Win32 implementation has this lifecycle check; no matching body exists. |
| GPW-15 | `initialize`, receiver D | Reinitialize after a real initialize/destroy cycle; require success, reset input/close state, valid new HWND/HDC/HGLRC, then successful destroy. |
| GPW-16 | `move`, source D → receiver D | Success and both remain destroyed with all destination native handles null. The existing fresh-receiver test needs a real destroyed source fixture before the separate D-to-D case is added. |
| GPW-17 | `move`, source D → receiver I | Success after destination cleanup; destination D and native handles cleared. |
| GPW-18 | `move`, source I → receiver U | Transfer live HWND/HDC/HGLRC and current input/window state; destination works, source D/empty, window proc user data targets destination, and final destroy releases each native resource once. |
| GPW-19 | `move`, source I → receiver D | Same live transfer evidence as GPW-18 with an already-destroyed destination. |
| GPW-20 | `move`, source I → receiver I | Existing live destination is destroyed before source transfer; source becomes D/empty and the destination owns the source's native window/context. |

| GPW-21 | `move`, active self | Verify success and unchanged native resource identities, and destroy each resource once at final cleanup. The existing self-move is on a fresh instance. |
| GPW-22 | `destroy` after real teardown | Call destroy again and verify the owner remains D, with no second release attempts. The pre-initialization test remains separate. |
| GPW-23 | `create` object allocation | Deny specifically the concrete owner's allocation. Require null result, no native acquisitions, and successful factory retry with the selector restored. |

Split the grouped mouse abort test. In the existing pre-initialization destroy test, verify that destruction preserves U. Win32 currently always sets D. Retain the native partial-initialization cleanup by separating internal cleanup from the public U no-op. Repair the existing destroyed-source move fixture to initialize a real window before destroying it. Calling destroy on a fresh object currently makes that test pass for the wrong reason.

## Exact native failure sites

Use an injectable Win32/WGL call seam around the selected operation. Earlier calls must be observed to succeed and each failure must be observed at the selected site. Track private window, device context and rendering context ownership independently. A deterministic fixture may provide cooperative fake handles through the same seam. Dispose of any live test resources even when simulating failed cleanup.

| ID | Selected stage | Required result |
|---|---|---|
| GPW-24 | `RegisterClassA` fails with an error other than already registered | Return false with no later native acquisition and permit retry. |
| GPW-25 | `AdjustWindowRect` fails | Stop before creating a window and permit retry. Current source ignores its result. |
| GPW-26 | `CreateWindowExA` fails | Return false with no native ownership and permit a successful retry on the same owner. |
| GPW-27 | `GetDC` fails | Release just the acquired window, verify rollback and permit retry. |
| GPW-28 | `ChoosePixelFormat` fails | Release acquired DC and window and permit retry. |
| GPW-29 | `SetPixelFormat` fails after a valid format selection | Release acquired DC and window and permit retry. |
| GPW-30 | `wglCreateContext` fails | Release acquired DC and window and permit retry. |
| GPW-31 | Initialization `wglMakeCurrent` fails after context creation | Release the owned context, DC and window and permit retry. |
| GPW-32 | Initial GL function load fails after making the context current | Unbind the owned context, release it and the window/DC, and permit retry. |
| GPW-33 | Rebinding source context during live destination move fails | Assert source resource identities survive, no ownership transfers, and destination satisfies the failed-move lifecycle contract. |
| GPW-34 | Source GL reload during move fails after context switch | Assert source resources remain owned, destination satisfies the failed-move lifecycle contract, and context/pointer state is coherent after cleanup. |
| GPW-35 | Window userdata retarget during move fails | Assert source stays usable and its window procedure still targets it. Assert the destination is D and ownership was not transferred. |
| GPW-36 | Context unbind during destroy fails | Assert an error and continued context, DC, and window cleanup attempts, with D final state. |
| GPW-37 | Native context deletion during destroy fails | Assert the mapped error and continued DC and window cleanup. |
| GPW-38 | Native DC release during destroy fails | Assert the mapped error and continued window cleanup. |
| GPW-39 | Native window destruction fails after earlier cleanup succeeds | Assert the mapped error and cleared ownership bookkeeping, with no repeated destructor release attempts. |

## Source-only platform notes

These are not included in the native Windows count because only the native Windows platform is in this task's execution scope.

- Linux and macOS implementations also guard `poll_events()` and `swap_buffers()`; Win32 is the platform-specific exception. They each implement lifecycle state internally, while public tests use the common factory API.
- All platform `move()` implementations downcast the abstract `ft_gpu_window&` to the platform's concrete type. A cross-platform/concrete-type mismatch is not a valid fixture for this API and is not proposed as a test.
- Win32 context rebinding and userdata changes remain native test targets. Linux and macOS platform implementation findings are source-only.

## Counts

**39 missing cases**, including GPW-15 and GPW-20, which specify GP-L08 and GP-L09. GPW-24–32 expand the historical native creation family GP-O06 into precise Windows fault sites. Three existing registrations need corrections. Platform-specific non-Windows execution remains outside the native Windows verification run.
