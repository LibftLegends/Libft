# Time display and interval boundaries

All [13 display and allocation cases](time_display_batch.md) passed on Windows and Linux.

The existing [parser review](time_format_parse_followup.md) owns interval argument and parser allocation failures. The [formatter allocation review](time_formatter_allocation.md) owns the shared single-string helper. Interval formatting builds both endpoint texts and allocates its resulting string at two separate sites.

| ID | Independent call or failure | Required assertion |
|---|---|---|
| TDB-01 | Call `time_strftime` with valid buffer, size and format but null calendar. | Return zero and leave the sentinel buffer untouched. |
| TDB-02 | Enable safety on a valid calendar and inject failure on its first lock in `time_strftime`. | Return zero and leave buffer untouched. Reset the recursive lock override and verify the owner is still lockable before cleanup. |
| TDB-03 | Call `time_strftime` with an empty format and valid calendar and buffer. | Return zero, write one NUL and leave the rest of the buffer untouched. |
| TDB-04 | Call `time_strftime` with format `"%d"`, day 12 and a two-byte buffer. | Return one and emit `"1"` followed by NUL, with the guard beyond the declared capacity unchanged. This isolates truncation in the two-digit fast path. |
| TDB-05 | Call `time_format_timezone_offset` with null output and nonzero size. | Return zero. |
| TDB-06 | Call `time_format_timezone_offset` with a valid sentinel buffer and size zero. | Return zero and preserve all bytes. |
| TDB-07 | Format offset -330 with a six-byte declared capacity. | Return zero, emit `"-05:3"` followed by NUL, and preserve the byte outside the capacity. |
| TDB-08 | Set the one-shot `cmp_gmtime_override_for_test` immediately before `time_format_interval(0, 3600)`. | First endpoint failure returns null. Verify hook consumption and zero CMA allocation attempts. |
| TDB-09 | Use a valid first endpoint and `INT64_MAX` for the end on Windows. | First calendar conversion succeeds and the second is rejected by the native UTC calendar conversion. Require null and zero CMA allocations. Confirm the Windows endpoint rejection through the compatibility call outside injection. |
| TDB-10 | Format interval from 0 to 3600 and fail the first ordinary CMA allocation. | Return null. Observe one attempt of size `sizeof(ft_string)` and no live owner before fixture teardown. |
| TDB-11 | Format the same interval and fail the second ordinary CMA allocation. | Return null. Observe wrapper allocation followed by backing-buffer allocation failure and no live owner before fixture teardown. |

Confirm each failure stage using allocation attempts and live-slot counts captured before ending the CMA controller. Prepare controller state and inputs before arming failures. Positive interval fixtures already prove the two endpoint inputs format successfully.

**11 ordinary registrations.** The current timezone formatter permits wide offsets even though the README describes `+HH:MM` and the parser validates the hour range. Hold the wide-offset acceptance policy and any change to the existing partial-buffer behavior until the formatter contract is settled.
