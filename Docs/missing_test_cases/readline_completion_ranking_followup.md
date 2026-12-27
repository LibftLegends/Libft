# ReadLine completion ranking and cycling follow-up

[State, registry and history results](readline_state_batch.md) record 102 additional verified cases and the RDL-K07 correction. The original audit follows.

Static inventory for native Windows. Compared `readline_tab_completion.cpp`, `readline_suggestions.cpp`, the completion functions in `readline_customization.cpp`, exact `FT_TEST` bodies, and the ReadLine ledgers. No source or test files were changed; no build or test was run. This follow-up covers ranking, cycling, selection, and callback semantics. It excludes allocator, lock, and write fault paths, which are inventoried separately.

## Exact body coverage

| Registered body | Assertions that matter here | Reconciliation |
|---|---|---|
| `test_readline_suggestions_register_in_order_and_preserve_entries_on_failure` (`test_readline_suggestions.cpp`) | Null is ignored; caller input is copied; static suggestions remain sorted; duplicate is ignored; allocation failure preserves existing entries; retry and clear work. | Covers static suggestion ordering and duplicate semantics. It does not cover the capacity-full case already recorded as RDL-M35 in `readline.md`. |
| `test_readline_tab_completion_preserves_suffix` (`test_readline_completion.cpp`) | With `say hel there`, cursor 7 and suggestion `hello`, first Tab yields `say hello there`, cursor 9, completion mode set, and display length updated. | Covers one selected completion replacing only the prefix before the cursor while preserving the suffix. It does not exercise a second selection against that suffix or a cycle wrap. |
| `test_readline_tab_completion_supports_fuzzy_matches` | `hlo` plus `hello` produces `hello` and enters completion mode. | Covers a single subsequence/fuzzy match. |
| `test_readline_completion_callbacks_register` | Registers one callback/user-data counter, calls prepare with `input`, observes one call and one `custom-option`, resets dynamic matches to zero, then unregisters with null. | Covers basic callback invocation, candidate ownership/count retrieval, reset, and null unregister. The callback explicitly ignores buffer, cursor, and prefix; their values are not asserted. |
| `test_readline_tab_completion_orders_names_scores_and_exact_ties` | Dynamic `help` and static `help` plus `helo` and `h_e`, prefix `he`; first Tab selects `helo`; four matches; dynamic duplicate precedes static duplicate on equal score/name; `help` outranks `h_e`; second Tab selects `help`. | Already covers prefix ranking above fuzzy ranking, lexical ordering of equal-length/equal-score prefix matches (`helo` before `help`), and stable source order for identical candidate name/score. Do not duplicate those claims as missing. It does not reach the remaining candidates or wrap to the first match. |
| `test_readline_completion_reset_releases_dynamic_matches_and_can_rank_again` (`test_readline_session_state.cpp`) | Resets mode/index/matches and dynamic count, then recomputes `apple` from `ap`. | Covers explicit reset and subsequent ranking. |
| `test_readline_session_returns_edited_line_and_releases_cancelled_completion` (`test_readline_session.cpp`) | A provider adds `hello`; input accepts `hello` after Tab, then a later cancelled session leaves dynamic count zero. | Covers end-to-end single-candidate selection and cancellation cleanup. |
| `test_readline_session_releases_candidates_on_failed_completion_callback` | Provider adds `hello` then returns `FT_ERR_INTERNAL`; session returns no line and dynamic count is zero. | Covers session cleanup on provider failure. It does not directly assert `rl_completion_prepare_candidates`'s return mapping. RDL-M23 in `readline.md` remains a distinct direct-helper gap. |
| `test_readline_tab_completion_rejects_long_prefix` and `test_readline_tab_completion_resize_failure_preserves_cursor_for_retry` | Long prefix rejects before entering mode; failed resize leaves buffer/cursor intact and a retry selects `abcdef`. | These are length and allocation-path checks, not ranking or cycle coverage. |

## Distinct bounded gaps

| ID | Status | One-body fixture and exact expected result | Evidence / deduplication |
|---|---|---|---|
| RDL-C01 | MISSING | Register same-length matches `heap`, `help`, `helm`. Start from `he`, use three Tab presses as setup, then assert the next Tab wraps to `heap` and advances index to 1 without altering count or mode. | The ranking body makes only two calls, observing the top two of four matches. This regression asserts just the wrap transition, independently of prior pairwise rank checks. |
| RDL-C02 | MISSING | Register `hello` and `help` with `say hel tail` and cursor 7. Use the first Tab as setup. On the next Tab assert `say hello tail`, cursor 9, and unchanged suffix. | Existing suffix body covers first selection. The ranked four-character `help` precedes `hello`, so this independent second selection replaces the preceding completion text. |
| RDL-C03 | MISSING | Use a callback that records its arguments and adds one candidate. Call `rl_completion_prepare_candidates("say hel tail", 7, "hel", 3)`; assert exactly one callback, exact buffer pointer contents, cursor 7, prefix `hel`, and the supplied user-data marker identity. | The existing callback increments a counter but discards all three inputs. Keep this as a direct prepare call to avoid terminal input and redraw. |
| RDL-C04 | MISSING | First install provider A with marker A and prepare once so a dynamic candidate exists. Replace it with provider B/marker B; assert the setter succeeds and clears A's dynamic list, then prepare and assert only B runs, receives marker B, and installs only B's candidate. Unregister and assert dynamic count zero. | Existing registration body covers initial registration and null unregister, not replacement of both callback and user data. The implementation overwrites both globals and resets matches in `rl_set_completion_callback`. |
| RDL-C05 | ALIAS | The provider publishes one candidate and then fails; call prepare directly. | RDL-M23 and its [fault-route fixture](readline_state_and_registry_faults.md) own status mapping and partial cleanup. |

## Correction to baseline wording

The public API row in `readline.md` says callback registration/reset are covered, which is accurate but broad. The exact current bodies cover initial install, invocation, a user-data counter, dynamic candidate count/content, clearing, and unregistering. They do not prove callback input argument values or callback replacement semantics (RDL-C03/C04). The ranking test already proves tie handling for same name and score through dynamic `help` preceding static `help`; that behavior is covered, not an additional gap.

No additional gap is counted for “prefix beats fuzzy,” lexical tie-breaking, or equal-name source-order tie-breaking: these are asserted in `test_readline_tab_completion_orders_names_scores_and_exact_ties`. No unsafe scenario is proposed.

Count **four ordinary cases**.
