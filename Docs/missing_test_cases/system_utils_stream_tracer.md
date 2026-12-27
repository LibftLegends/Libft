# System_utils stream and resource tracer failure cases

[Verified cases and platform coverage](system_utils_implementation_batch.md#descriptor-streams-and-resource-tracers) are recorded separately from this original audit.

## Stream operations

The public `su_file` is a descriptor owner. [System_utils_file_stream.cpp](../../Modules/System_utils/System_utils_file_stream.cpp) sends writes directly through `su_write` and closes through `cmp_close`. It has no stream buffer or flush operation. This scope is distinct from the `FILE *` path in File, whose existing `ft_fclose` error test uses a CRT stream.

| ID | Status | Fixture and assertions |
|---|---|---|
| SU-G01a | MISSING | Open a writable temporary file with `su_fopen`. With nonzero size/count, set the existing `su_write` callback to record one call with the opened descriptor and expected byte count, set `errno = EIO`, and return `-1`. Call `su_fwrite`, remove the callback, then verify zero complete elements and unchanged descriptor/open state. Retry a real write on the same live stream, close it exactly once, and verify saved bytes. The descriptor tests assert hook behavior through `su_write`. The stream suite has only success and early-rejection assertions for `su_fwrite`. |
| SU-G01c-S01 | STRENGTHEN | `test_su_fclose_invalid_descriptor_sets_errno` already invokes `su_fclose` with a negative descriptor. `cmp_close` rejects it before calling the native close routine, and the stream wrapper restores `closed` on error. Assert `closed == FT_FALSE` and the saved negative descriptor before the existing cleanup. This strengthens the state assertions for the same operation. |

The post-open flush and native valid-descriptor close failure parts of SU-G01 remain unresolved. The descriptor owner has no flush to inject, and the write callback cannot reach `cmp_close`. A valid-descriptor close failure needs its own seam and an explicit ownership outcome. The existing negative-descriptor fixture establishes neither. The [descriptor stream follow-up](system_utils_stream_boundaries.md) replaces the residual SU-G01 entry with SFS-L01 and records the separate live-descriptor I/O error as provisional.

## Resource tracer operations

[System_utils_resource_tracer.cpp](../../Modules/System_utils/System_utils_resource_tracer.cpp) stores callbacks in a `std::vector`. `su_clear_resource_tracers` swaps it with a fresh empty vector, releasing retained capacity through the temporary. The linked [global allocator](../../Modules/CMA/cma_global_overloads.cpp) sends ordinary `new` through `cma_malloc`, so a small CMA request cap can force the vector allocation to throw. Registration and snapshot copy each catch `std::bad_alloc` while holding the registry mutex and unlock before returning.

| ID | Status | Fixture and assertions |
|---|---|---|
| SU-TR-01 | MISSING | Clear the registry as in the existing tracer fixture. Clear the CMA failure record and apply a cap below `sizeof(t_su_resource_tracer)` before registering a valid counting callback. Save the record and reset the cap immediately after the call. Assert `-1`, with a recorded request at least one callback slot, `FT_ERR_NO_MEMORY`, and `allocation limit`. A subsequent unregister reports absent. Register again with the cap lifted, run once, confirm one callback invocation, and unregister or clear during cleanup. Failure, absence, and retry are assertions for this one insertion case. |
| SU-TR-02 | MISSING | Register nine distinct nonallocating counting callbacks with the cap off. The source copies more than eight callbacks into a separate vector before logging or invoking anything. Clear the CMA failure record and apply the small cap only around `su_run_resource_tracers`. Capture a failed request of at least nine callback slots, reset the cap, and verify zero callbacks ran. Retry normally and assert all nine callbacks in registration order. Clear the fixture registry before leaving. |

The [existing tracer tests](../../Test/Test/test_system_utils_resource_tracer.cpp) cover ordinary registration, removal, and an ordered two-callback snapshot under the allocation cap. That snapshot uses the inline array. None asserts rejected insertion or a failed heap snapshot with registered callbacks preserved. Run the new cases serially because the cap, callback, and registry are shared fixture state.

SU-TR-01 replaces SU-G02. SU-TR-02 is a separate allocation branch. This review adds three ordinary registrations and one existing-body strengthening. The later descriptor stream follow-up replaces the remaining historical SU-G01 entry. No runtime injection has been performed.
