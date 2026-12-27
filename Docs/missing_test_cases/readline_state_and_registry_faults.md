# ReadLine state and customization failure paths

[State, registry and history results](readline_state_batch.md) record 102 additional verified cases and the RDL-K07 correction. The original audit follows.

The [state-lock implementation](../../Modules/ReadLine/readline_thread_safety.cpp), [editing and registry implementation](../../Modules/ReadLine/readline_customization.cpp), and [API baseline](readline.md) establish the covered routes. RDL-M11 retains the cursor-getter lock failure. RDL-M01/M02 retain owner setup allocation checks.

Use a live state with a valid short line, a distinct byte cursor, and preseeded display metrics. For lock-failure cases, construct its mutex before arming the existing recursive mutex override. For registry failures, establish the global mutex and data first in an isolated child. Scope faults to the selected mutex or call and reset before asserting state or retrying. Record any reads/writes through the [native session fixture](readline_native_session_followup.md); dry-run hooks record actual descriptor and request. Avoid calling test assertions while a fault hook is installed.

## Editing entry points

Each operation below uses valid parameters and fails its first state lock. Require unchanged buffer pointer/content, cursor, display and completion fields, with no output or reads. Restore the fault and retry the same operation. State helpers map the failure to internal error; most dedicated handlers return the exact lock error.

| ID | Call | Failure result |
|---|---|---|
| RLSF-01 | `rl_state_insert_text`, nonempty text. | `FT_ERR_INTERNAL`. |
| RLSF-02 | `rl_state_delete_previous_grapheme`, cursor after a grapheme. | `FT_ERR_INTERNAL`. |
| RLSF-03 | `rl_state_set_cursor`, valid new cursor. | `FT_ERR_INTERNAL`. |
| RLSF-04 | `rl_state_get_buffer`, preseeded output. | `FT_ERR_INTERNAL` and unchanged output sentinel. |
| RLSF-05 | `rl_state_refresh_display`, valid prompt. | `FT_ERR_INTERNAL`. |
| RLSF-06 | `rl_handle_printable_char`, ASCII letter and valid prompt. | Exact injected error. |
| RLSF-07 | `rl_handle_backspace`, cursor after a grapheme. | Exact injected error. |
| RLSF-08 | `rl_handle_escape_sequence`, valid prompt and scripted input. | Exact injected error before the first read. |
| RLSF-09 | `rl_handle_tab_completion`, nonempty prefix. | Exact injected error, provider not invoked. |
| RLSF-10 | `rl_handle_reverse_history_search_key`, valid prompt. | `FT_ERR_INTERNAL` before snapshot allocation and input. |
| RLSF-11 | `rl_reset_completion_mode`, active completion with owned candidates. | Void return with mode, index, list and candidate ownership unchanged. With lock restored the same call clears completion. |

## Direct ownership utilities

| ID | Call | Result and fixture |
|---|---|---|
| RLSF-12 | `rl_state_prepare_thread_safety(ft_nullptr)`. | `FT_ERR_INVALID_ARGUMENT`. Confirm no allocation. |
| RLSF-13 | Repeat `rl_state_prepare_thread_safety` on a state with an existing mutex. | Success and exact same wrapper and native mutex. A denied next allocation remains unused. |
| RLSF-14 | `rl_state_lock(ft_nullptr, &acquired)`, initially true flag. | `FT_ERR_INVALID_ARGUMENT` and false flag. |
| RLSF-15 | `rl_state_lock(&state, &acquired)` with no mutex and initially true flag. | Success and false flag. No owned mutex is installed. |
| RLSF-16 | Direct `rl_state_lock` with an enabled mutex and an injected lock failure. | Exact status, cleared flag and no held mutex. |
| RLSF-17 | `rl_state_unlock(ft_nullptr, FT_FALSE)`. | `FT_ERR_INVALID_ARGUMENT`. Preflight precedes the no-acquisition handling. |
| RLSF-18 | `rl_state_unlock(&state, FT_FALSE)` while a separate valid acquisition is held by the same caller. | Success and original acquisition still held. Release that original acquisition through its matching token before teardown. |
| RLSF-19 | `rl_state_teardown_thread_safety` on a valid unlocked owned state. | Wrapper and native resources released, mutex null, preexisting buffer and editor positions intact. Check exact tracked release while buffer is still owned. |
| RLSF-20 | `rl_resize_buffer(ft_nullptr, &capacity, 8)`. | `FT_ERR_INVALID_ARGUMENT`, unchanged capacity sentinel and no allocation. |
| RLSF-21 | `rl_resize_buffer(&buffer, ft_nullptr, 8)` on a valid allocation. | `FT_ERR_INVALID_ARGUMENT`, pointer/content unchanged and no allocation. |
| RLSF-22 | `rl_resize_buffer(&buffer, &capacity, 0)`. | Reject before reallocating, preserve pointer and capacity, and retain sole allocation. |
| RLSF-23 | `rl_resize_buffer` on a null buffer with capacity zero, requesting eight bytes. | One allocation through the null-realloc path, size 8, all newly exposed bytes zero and one returned owner. |
| RLSF-24 | Grow a four-byte owned buffer holding `abc` to eight bytes. | Return success, preserve the original four bytes including NUL, and zero all four new bytes. |

## Registry acquisition and ownership

Seed isolated entries, callbacks and client context as needed. Only the customization singleton is synchronized. A failed operation must not invoke a callback or alter registry/dynamic-list ownership. RDL-M15 owns new-key rejection at capacity and RDL-K09 owns replacement while full.

| ID | Call under scoped failure | Exact result |
|---|---|---|
| RLSF-25 | First valid `rl_bind_key` in a fresh child with native singleton initialization denied by the one-shot allocation flag. | Return `FT_ERR_INTERNAL`. Restore the hook, check the key was never installed, and retry successfully. This fails native mutex setup for the static wrapper. |
| RLSF-26 | `rl_bind_key` on an existing key with the initialized customization lock denied. | Return `FT_ERR_INTERNAL`. Dispatch after reset still invokes the original callback. |
| RLSF-27 | `rl_unbind_key` on an existing key with the same lock failure. | Return `FT_ERR_INTERNAL`, and the binding still dispatches after reset. |
| RLSF-28 | `rl_dispatch_custom_key` for an existing key, with the initialized lock denied. | `FT_ERR_INTERNAL`, preseeded true handled flag becomes false, and registered callback is never invoked. |
| RLSF-29 | `rl_set_completion_callback` with a replacement provider and denied lock. | `FT_ERR_INTERNAL`, existing provider, context and list retained. Verify original provider after reset. |
| RLSF-30 | `rl_completion_add_candidate` with initialized lock denied. | `FT_ERR_INTERNAL`, no duplication allocation, no ownership change. |
| RLSF-31 | `rl_completion_reset_dynamic_matches` with initialized lock denied. | Void return, old matches retained and no frees. With the seam restored, reset frees them exactly once. |
| RLSF-32 | `rl_completion_prepare_candidates` with initialized lock denied. | `FT_ERR_INTERNAL`, old matches retained and provider not invoked. |
| RLSF-33 | `rl_completion_get_dynamic_count` with initialized lock denied. | `FT_ERR_INTERNAL`, output sentinel and current list unchanged. |
| RLSF-34 | `rl_completion_get_dynamic_match` for a valid index with initialized lock denied. | Null return, match retained and readable after restoring the seam. |

For already accepted RDL-M23 use a provider that first registers an owned candidate, then returns a failure. The direct prepare call currently returns failed status without clearing those newly created candidates. Assert release at the corrected direct preparation boundary; full-session cleanup remains independently covered.

ReadLine's lazy customization-mutex setup and borrowed suggestion references also need source review for synchronization. Registry and candidate ownership should stay coherent across initialization, replacement and teardown. No concurrency failure reproduction is proposed here.

Count **34 cases**, six lifecycle (RLSF-12/13/16/18/19/25) and 28 ordinary.
