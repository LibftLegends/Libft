# ReadLine terminal session ownership and direct key reads

[All 214 accepted cases verified](readline_final_batch.md), including RLR-01 through 29, RDN-01 through 10 and RDL-B06/B07. The original review follows.

[Scripted input results](readline_script_batch.md) cover RDU-04 through 11, RDU-21 through 27, RDN-11 through 14, RLEF-01 through 26 and four existing fixture repairs.

The [session](../../Modules/ReadLine/readline.cpp), [initialization](../../Modules/ReadLine/readline_initialize.cpp), [state locks](../../Modules/ReadLine/readline_thread_safety.cpp), and [platform adapter](../../Modules/Compatebility/Compatebility_readline.cpp) have separate failure responsibilities. The [existing real-console test](../../Test/Test/test_readline_raw_mode.cpp) verifies repeated enable and failed initialization while raw mode is already active. The [redirected session tests](../../Test/Test/test_readline_session.cpp) do not establish native mode restoration. The [Compatebility terminal review](compat_terminal_io.md) owns direct adapter status mapping.

Run the integration fixtures in an isolated native Windows child. Use scoped wrappers for system calls that script a recognized console handle, original mode with echo/line bits set, and every mode change. Save and restore compatibility-layer state during fixture setup and teardown. Script one-byte reads through a narrow test-build seam at the file read adapter. For read errors use a permanent error such as a bad descriptor, which does not trigger System_utils transient retry sleep. Verify native-call order and original mode bits. The fixtures exercise ReadLine calls and leave the user's console untouched.

## Initialization and session lifecycle

Check the state buffer and mutex for direct initialization. Verify the CMA test backend's live-slot records in addition to the general leak tracker, because the test build intentionally untracks ReadLine mutex allocations. RDL-M02 retains the separately counted prebuilt-mutex buffer allocation failure.

| ID | Entry and fixture | Exact outcome |
|---|---|---|
| RDN-01 | Initialize fresh state. Mode read succeeds, but scripted raw-mode write fails with access denied. | Return `FT_ERR_TERMINATED`, release the newly created owner mutex, make no buffer request and perform no restoration call for unactivated mode. |
| RDN-02 | Same raw-mode write failure with a live prebuilt state mutex. | Return `FT_ERR_TERMINATED`, keep the exact preexisting mutex, and leave the buffer unchanged. |
| RDN-03 | Raw activation succeeds during fresh initialization. Inject failure only at the subsequent state mutex lock. | Return the exact injected lock error, restore initial mode once, release the newly created mutex and make no buffer request. |
| RDN-04 | Raw activation succeeds, then the preexisting state's mutex lock fails. | Return the exact error and restore initial mode while retaining the original mutex and buffer. |
| RDN-05 | Fresh initialization reaches the first 1,024-byte buffer request after successfully creating its mutex and activating raw mode. Deny only that request. | Return `FT_ERR_NO_MEMORY`, restore original mode and free the newly created mutex. No state-owned buffer is published. |
| RDN-06 | Fresh initialization with scripted raw activation and a full key registry that does not contain Ctrl-R. | Permit the state buffer allocation, reject registration with `FT_ERR_INTERNAL`, and verify candidate buffer/mutex release and mode restoration. Fill the registry outside the target call in the isolated child. |
| RDN-07 | Initialize a live state with an oversized heap buffer and preserved input text against the same full registry. | Release only the newly allocated candidate buffer. Return the registration error, retain original buffer identity/text/cursor and original mutex, and restore the active mode change. |
| RDN-08 | Call `rl_readline`, activate raw mode and supply immediate EOF. | Return null, restore initial console flags exactly once and release state buffer and mutex. Resolves the EOF portion of RDL-P01. |
| RDN-09 | Call `rl_readline`, activate raw mode and script one permanent read error. | Return null, perform no retry that issues another read, restore console mode, and release state buffer and mutex. Resolves the read-error portion of RDL-P01. |
| RDN-10 | Call `rl_readline` with scripted raw activation and input a followed by newline. | Return an owning line containing a, restore mode and release session mutex. Release the returned line and any inserted history entry before checking fixture resource baseline. |

When raw mode is active before session entry, `rl_readline` still disables it on completion or error even though `rl_initialize_state` distinguishes activation on its failure paths. Reuse an activation flag or document the session's ownership rule before asserting nested behavior. Direct-mode restore failure and recovery stay in the adapter inventory.

## Direct key-read outcomes

Use the [utility body](../../Modules/ReadLine/readline_utilities.cpp) and the one-byte read shim. Only assert output changes on successful reads. Existing line-session bodies assert edited strings and cancellation through a different entry point.

| ID | Call or script | Expected result |
|---|---|---|
| RDN-11 | `rl_read_key(ft_nullptr)`. | `FT_ERR_INVALID_ARGUMENT` and no read attempt. |
| RDN-12 | One successful byte 0x1B. | `FT_ERR_SUCCESS`, exactly one read of one byte and output equals the supplied byte. The read helper leaves key interpretation to its caller. |
| RDN-13 | One EOF result with a preseeded output. | `FT_ERR_TERMINATED`, sentinel unchanged and one read. |
| RDN-14 | One permanent read error with a preseeded output. | `FT_ERR_TERMINATED`, sentinel unchanged and one read. |

Count **14 cases**, ten lifecycle and four ordinary. RDL-P01 was provisional and is split into RDN-08/09 with exact fixtures.
