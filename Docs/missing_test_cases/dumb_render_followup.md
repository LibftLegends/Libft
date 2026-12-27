# DUMB render window receiver and operation follow-up

[DUMB rendering draft registrations](dumb_render_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows inventory, 2026-12-08. Documentation only; no tests or builds run. Scope is the public `ft_render_window` owner in `Modules/DUMB/dumb_render.cpp`, its public descriptor and ordinary operations, and deterministic test-only platform stubs. The native Win32 resource acquisition/presentation failures remain in [`compat_render_windows.md`](compat_render_windows.md); no adapter-level cases are repeated here. This follow-up does not claim that public lifecycle coverage in [`dumb.md`](dumb.md) is missing: the existing lifecycle bodies cover reinitialization, self operations, destination states, and destroyed-source propagation.

`test_dumb_render_uninitialized_abort.cpp` has individual abort assertions for the listed public receiver methods except `depth_buffer()` and `shade()`. [The test support header](../../Test/test_internal.hpp) supplies Windows shims for the older signal API calls. `test_dumb_render_shader.cpp` covers shader outputs, optional `user_data`, null shader, callback error, callback mutation/exception, and clear/pixel bounds with caller-owned arrays. `test_dumb_mutex.cpp` covers the uninitialized-native-window status for poll/present/clear/pixel/fullscreen and mutex balance. The lifecycle tests do not exercise uninitialized copy/move sources. The existing descriptor check groups nonpositive width, nonpositive height, and null title in one invalid descriptor, so it does not isolate those validation branches.

## Receiver lifecycle and misuse

Each row is one test case. Use the actual object lifetime to reach destroyed state (initialize, then destroy); do not edit `_initialised_state` directly. Destroying a fresh or destroyed object is an intentional no-op success and is already covered.

| ID | State | Test and required evidence |
|---|---|---|
| DRW-R01 | Uninitialised | Call `depth_buffer()` on a fresh object in the native Windows abort harness; require lifecycle abort. |
| DRW-R02 | Uninitialised | Call `shade` with a deterministic non-null callback on a fresh object; require lifecycle abort before callback invocation. |
| DRW-R03 | Destroyed | Call `initialize(desc)` after initialize/destroy with a valid descriptor; require lifecycle abort before the fake platform creator runs. |
| DRW-R04 | Destroyed | Call `shutdown()` after initialize/destroy; require lifecycle abort. |
| DRW-R05 | Destroyed | Call `poll_events()` after initialize/destroy; require lifecycle abort before the fake backend runs. |
| DRW-R06 | Destroyed | Call `present()` after initialize/destroy; require lifecycle abort before the fake backend runs. |
| DRW-R07 | Destroyed | Call `framebuffer()` after initialize/destroy; require lifecycle abort. |
| DRW-R08 | Destroyed | Call `depth_buffer()` after initialize/destroy; require lifecycle abort. |
| DRW-R09 | Destroyed | Call `clear(color)` after initialize/destroy; require lifecycle abort. |
| DRW-R10 | Destroyed | Call `put_pixel(0, 0, color)` after initialize/destroy; require lifecycle abort. |
| DRW-R11 | Destroyed | Call `shade` with a deterministic callback after initialize/destroy; require lifecycle abort before callback invocation. |
| DRW-R12 | Destroyed | Call `set_fullscreen(FT_FALSE)` after initialize/destroy; require lifecycle abort before the fake backend runs. |
| DRW-R13 | Destroyed | Call `enable_thread_safety()` after initialize/destroy; require lifecycle abort. |
| DRW-R14 | Destroyed | Call `disable_thread_safety()` after initialize/destroy; require lifecycle abort. |
| DRW-R15 | Destroyed | Call `is_thread_safe()` after initialize/destroy; require lifecycle abort. |
| DRW-R16 | Destroyed | Call `should_close()` after initialize/destroy; require lifecycle abort. |
| DRW-R17 | Uninitialised source | Call `initialize(const ft_render_window&)` on a separate destination with a fresh source; require lifecycle abort. |
| DRW-R18 | Uninitialised source | Call `initialize(ft_render_window&&)` on a separate destination with a fresh source; require lifecycle abort. |
| DRW-R19 | Uninitialised source | Call `move(source)` on a separate destination with a fresh source; require lifecycle abort. |

## Descriptor validation and deterministic owner/backend boundary

Use a test translation unit with static definitions for the platform entry points so these tests do not create an actual Win32 window. Keep those owner-level statuses separate from Compatibility's HWND/DC/DIB call-order and cleanup cases.

| ID | Test and required evidence |
|---|---|
| DRW-O01 | On an initialized owner, call `initialize(desc)` with only `width == 0`, positive height, non-null title, and known flags. Require `FT_ERR_INVALID_ARGUMENT`; fake create call count remains zero. |
| DRW-O02 | On an initialized owner, call `initialize(desc)` with positive width, only `height == 0`, non-null title, and known flags. Require `FT_ERR_INVALID_ARGUMENT`; fake create call count remains zero. |
| DRW-O03 | On an initialized owner, call `initialize(desc)` with positive dimensions and null title. Require `FT_ERR_INVALID_ARGUMENT`; fake create call count remains zero. |
| DRW-O04 | Return success from fake create and publish a small caller-owned framebuffer. Require `initialize(desc)` success, exact descriptor forwarding (including flags), matching depth dimensions, zero-initialized depth values, and initialized native-owner state; shut down/destroy and verify the owner clears its depth storage. |
| DRW-O05 | Return a distinctive non-success status from fake create. Require exact status propagation and destroyed owner state with reset framebuffer/depth/platform fields; do not assert adapter resource release beyond the fake's owner-level contract. |
| DRW-O06 | With an initialized fake window, return a distinctive error from fake poll. Require exact status propagation and that the method releases its optional recursive lock (subsequent lock/disable succeeds). |
| DRW-O07 | With an initialized fake window, return a distinctive error from fake present. Require exact status propagation and balanced optional recursive lock. |
| DRW-O08 | With an initialized fake window, return a distinctive error from fake fullscreen. Require exact status propagation, requested boolean forwarded unchanged, and balanced optional recursive lock. |
| DRW-O09 | Fail the owner depth-buffer allocation after successful fake platform creation. Observe the exact allocation request, then assert one platform teardown, released owner mutex and destroyed receiver. Reinitialize and open successfully after clearing the fault. |
| DRW-O10 | Call `initialize(desc)` a second time with an already open owner and valid descriptor. Verify lifecycle abort before a second platform creation. |
| DRW-O11 | Fail the owner lock in `initialize(desc)` before native creation. Verify the exact lock error and no attempt to create native or depth resources. |
| DRW-O12 | Shut down an open fixture window. Verify framebuffer/depth cleanup, one native teardown, and a later successful descriptor initialization on the same live owner. |
| DRW-O13 | Shut down an initialized owner with no open native window. Assert no native teardown call and no lifecycle transition. |
| DRW-O14 | Poll an open fixture with a fake close event. Assert `should_close()` reflects the updated flag and the exact fixture state is passed to the poll adapter. |
| DRW-O15 | Present a valid open fixture. Verify both live buffer addresses and native state are forwarded to the adapter and the buffers remain owned afterward. |
| DRW-O16 | Return successful known dimensions from the fake primary-screen adapter. Assert the public `ft_render_get_primary_screen_size()` result matches them. |
| DRW-O17 | Return a failure from the fake primary-screen adapter that leaves its output unchanged. Assert the public dimensions are zero. |
| DRW-O18 | Copy-initialize from an open fixture window. Assert `FT_ERR_INVALID_OPERATION`, destroyed destination, and unchanged usable native owner in the source. |
| DRW-O19 | Move an open fixture window into a distinct open destination. Track disposal of the former destination, exact transfer of the source's native and depth allocations, and one teardown of the transferred resources. |
| DRW-O20 | Fail source mutex acquisition in copy initialization from an unopened live window. Require the exact lock error, destroyed destination and unchanged source. |
| DRW-O21 | Fail source mutex acquisition in explicit move from an open window into a fresh destination. Require the exact lock error, destroyed destination and preserved source ownership. |
| DRW-O22 | Fail the object allocation in `enable_thread_safety`. Assert no-memory, no mutex published and a successful retry. |
| DRW-O23 | Fail the native mutex initialization after allocating the candidate in `enable_thread_safety`. Verify exact error, candidate release and successful retry. |

The current public-owner suite has no successful `initialize(desc)` body or backend status-forwarding body. The `ft_render_window` source directly returns `error_code` from create, poll, present, and fullscreen; successful create is followed by owner depth allocation and publishes `_is_initialised`. The existing buffer/shader tests seed internals to avoid platform creation, so they do not cover that descriptor/backend owner boundary.

## Count

**Count.** 42 additional cases, including 27 lifecycle or ownership cases and 15 ordinary cases. Use a static platform fixture for descriptor and runtime cases and [the native lifecycle child fixture](errno_diagnostic_cases.md) for termination checks.
