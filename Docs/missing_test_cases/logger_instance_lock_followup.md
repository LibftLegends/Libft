# Logger initialized receiver lock failures

[Logger instance locks draft registrations](logger_instance_drafts.md) are awaiting compilation and execution. The original audit follows.

The [instance implementation](../../Modules/Logger/logger.cpp) forwards these entry points through the instance recursive mutex. Give the fixture a live initialized logger, enable only the relevant instance mutex, use valid ordinary arguments, and set the existing recursive-mutex override only around the selected operation. Choose a non-success status distinct from the fallback. Require the exact status in `get_error()` before further calls, and verify state after resetting the override. Early failure must leave the shared runtime untouched.

| ID | Public instance call | Independent outcome |
|---|---|---|
| LOG-IL-01 | `set_level()` | No change to the configured threshold. |
| LOG-IL-02 | `set_file()` | Return exact status before opening the fixture path. |
| LOG-IL-03 | `set_rotation()` | Return exact status and preserve prior size, retention and age settings. |
| LOG-IL-04 | `get_rotation()` | Return exact status and preserve all three caller outputs. |
| LOG-IL-05 | `add_sink()` | Return exact status without registering the new callback. |
| LOG-IL-06 | `remove_sink()` | Keep the existing callback registered. |
| LOG-IL-07 | `set_color()` | Keep prior color flag. |
| LOG-IL-08 | `get_color()` | Return false while the override is active and retain the prior flag. |
| LOG-IL-09 | `close()` | Preserve registered sinks and runtime. |
| LOG-IL-10 | `set_syslog()` | Return exact status before reaching the native adapter. |
| LOG-IL-11 | `set_remote_sink()` | Return exact status before invoking the stand-in socket adapter. |
| LOG-IL-12 | `set_async_queue_limit()` | Preserve the previous limit and queued messages. |
| LOG-IL-13 | `get_async_queue_limit()` | Return zero fallback while the override is active and retain the prior limit. |
| LOG-IL-14 | `get_async_metrics()` | Return exact status and leave all prepared output counters unchanged. |
| LOG-IL-15 | `reset_async_metrics()` | Preserve the prior asynchronous counters. |
| LOG-IL-16 | `enable_remote_health()` | Do not start or stop the worker. |
| LOG-IL-17 | `set_remote_health_interval()` | Leave the configured interval unchanged. |
| LOG-IL-18 | `probe_remote_health()` | Return exact status without invoking the fixture probe. |
| LOG-IL-19 | `get_remote_health()` | Return exact status and leave the count and entry outputs unchanged. |
| LOG-IL-20 | `push_context()` | Return exact status and retain the current thread-local context. |
| LOG-IL-21 | `pop_context()` | Keep the previous thread-local context. |
| LOG-IL-22 | `debug()` | Produce no record or callback invocation. |
| LOG-IL-23 | `info()` | Produce no record or callback invocation. |
| LOG-IL-24 | `warn()` | Produce no record or callback invocation. |
| LOG-IL-25 | `error()` | Produce no record or callback invocation. |
| LOG-IL-26 | `structured()` | Produce no record or callback invocation. |
| LOG-IL-27 | `structured_debug()` | Produce no record or callback invocation. |
| LOG-IL-28 | `structured_info()` | Produce no record or callback invocation. |
| LOG-IL-29 | `structured_warn()` | Produce no record or callback invocation. |
| LOG-IL-30 | `structured_error()` | Produce no record or callback invocation. |

## Owner rollback

| ID | Exact fixture | Expected outcome |
|---|---|---|
| LOG-OR-01 | Scope an injected failure to the registration-lock attempt inside live-source move initialization. The destination starts default, so old-destination release cannot consume the fault. | Require FT_ERR_INTERNAL and empty D destination, with live source ownership and existing global registration unchanged. The current early return does not transition the destination. Resolves the proposed LOG-P04 stage. |
| LOG-OR-02 | Inject an owned-mutex teardown error at the Logger boundary after the real fixture mutex releases its resources. | Explicit destroy preserves the reported error, clears the owned mutex, and finishes the D transition. Use an ordinary unlocked fixture and no unsupported busy teardown. Resolves the wrapper-return part of LOG-P06. |
| LOG-OR-03 | Use a real registered Logger and have a scoped test seam reject runtime close preparation before worker or sink mutation. | Destroy returns the error, clears the global pointer from the dying owner, frees its own mutex and ends D. The caller can close the retained runtime normally after reset. Resolves the LOG-P07 preparation boundary. |

Failure to acquire the global registration lock during destruction remains a separate ownership-policy hold (LOG-P05). Define a safe retry and destructor behavior before testing real concurrent global registration changes. The test seams above report errors against exclusively owned fixtures.

**Count.** 30 ordinary operation-lock cases and three lifecycle rollback cases.
