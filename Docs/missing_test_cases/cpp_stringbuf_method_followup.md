# ft_stringbuf method and mutex follow-up

[CPP_class string buffers draft registrations](cpp_class_string_buffers_drafts.md) are awaiting compilation and execution. The original audit follows.

The [source](../../Modules/CPP_class/cpp_class_stringbuf.cpp) and [direct method bodies](../../Test/Test/test_stringbuf.cpp) were compared with the [existing direct I/O cases](cpp_stringbuf_io.md) and [lifecycle matrix](cpp_stream_lifecycle_followup.md). This adds one test per call or failure with existing aliases excluded.

| ID | Single lifecycle fixture | Required observation |
|---|---|---|
| CSMB-L01 | Initialize a fresh buffer from a real default source string. | Abort from the required initialized source state. |
| CSMB-L02 | Initialize a fresh buffer from a destroyed source string. | Abort at the nested assign-source guard. |
| CSMB-L03 | Call `get_string` on a live buffer with a default output string. | Abort from the output assignment guard, with no caller result. |
| CSMB-L04 | Call `get_string` on a live buffer with a destroyed output string. | Abort from the destroyed output guard. |
| CSMB-L05 | Enable safety and fail the outer recursive-mutex allocation. | One wrapper attempt, no publication and unchanged cursor/storage. |
| CSMB-L06 | Permit the outer allocation and fail native recursive-mutex setup. | Exact flag is consumed, wrapper is released before controller teardown and enable can be retried. |
| CSMB-L07 | Enable twice on an initialized buffer. | Existing pointer retained with zero new allocation attempts. |
| CSMB-L08 | Disable safety on a live buffer with no mutex. | Success and no release, with buffer and cursor retained. |
| CSMB-L09 | Disable while a scoped teardown seam releases the mutex and then reports failure. | Return and store exact error, clear mutex and keep buffer live. |
| CSMB-L10 | Destroy while mutex teardown reports an error. | Report the mutex error, still release the backing string, clear cursor and reach D. |
| CSMB-L11 | Let a live buffer with data and an enabled mutex leave its C++ scope. | Both resources freed and the controller returns to baseline before teardown. |

| ID | Single ordinary operation | Required observation |
|---|---|---|
| CSMB-01 | Direct `read(nullptr,0)` on a live buffer. | Invalid argument from the explicit pointer guard before length handling, with unchanged cursor. The base stream has a distinct wrapper contract. |
| CSMB-02 | `get_string` at EOF into a live nonempty output. | Replace output with empty text and keep the cursor at EOF. |
| CSMB-03 | `get_string` with an unread suffix containing a NUL. | Copy exact suffix bytes and size without consumption. |
| CSMB-04 | Use an enabled output string while the buffer has no mutex, then inject failure during `get_string`. | Its assignment reaches the output's real lock, returns/stores the injected error, and preserves both output and cursor. SB-IO10 targets the buffer lock instead. |
| CSMB-05 | Query validity with an earlier diagnostic set on a live buffer. | Return true and reset the diagnostic to success. |
| CSMB-06 | Initialize the buffer from text, then mutate the source string and read the buffer. | The buffer still returns its original snapshot, proving ownership independence. |

Use the native child abort harness and proper lifetimes for guard fixtures. Track original mutex wrappers before arming a release-report seam. Keep nested storage synchronization and cursor arithmetic under source review. Ensure a nested accessor failure cannot produce an invalid cursor range or reach a byte copy. No faulting input sequence is needed to review that invariant.

**17 cases**, including 11 lifecycle and six ordinary.
