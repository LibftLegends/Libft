# Printf temporary stream hook outcomes

[Windows verification and case index](printf_implementation_batch.md) covers all 69 planned cases, one additional registration and the FILE test correction. The original review follows.

The [hooked buffer path](../../Modules/Printf/printf_vsnprintf.cpp) opens a temporary stream, formats and flushes through `ft_vfprintf`, flushes again, obtains its position, rewinds, and copies a bounded prefix. Existing [bounded tests](../../Test/Test/test_printf_snprintf.cpp) cover failure on open, flush and tell, plus a throwing tell hook. The accepted direct `ft_vfprintf` final flush case remains PRT-O10.

| ID | Independent fixture | Required observation |
|---|---|---|
| PFH-01 | Install a forwarding tell hook and format three bytes through `pf_vsnprintf` with capacity one. | Return full count three, write only the terminator, preserve the next byte and observe the tell hook. |
| PFH-02 | Install a forwarding tell hook and format three bytes through `pf_vsnprintf(nullptr, 0, ...)`. | Return three and observe the tell hook. No caller buffer is needed in this length-only mode. |
| PFH-03 | Install a forwarding tell hook and format a three-byte span with a NUL in its middle and room for the terminator. | Return three, retain the two non-NUL bytes and the embedded NUL, terminate after the three-byte span, and preserve the next guard. |
| PFH-04 | Install a flush hook where the first invocation delegates to real `fflush` and the second returns failure. | Return minus one, clear the start of the caller buffer, leave its guard untouched, observe exactly two flushes, and never reach the tell hook. |
| PFH-05 | Call internal `pf_flush_stream(nullptr)` with a counting hook installed. | Return `FT_ERR_INVALID_ARGUMENT` and do not call the hook. |
| PFH-06 | Install a rejecting flush hook and then call `pf_set_fflush_function(nullptr)` before direct FILE formatting. | Format successfully through the default and make no call to the rejecting hook. Read the actual formatted bytes from the stream. |
| PFH-07 | Install a rejecting tell hook and then call `pf_set_ftell_function(nullptr)` before formatting with a separate forwarding open hook active. | Observe the open hook and successful bounded output without calling the rejecting tell hook. Keep the stream-backed path selected to prove the default tell works there. |

Reset all hooks before assertions or unrelated stdio calls. Use distinct fixtures for the two flush stages. The rewind and read stages currently have no scoped failure hooks and short copy can be reported as success. Confirm the intended public behavior when stream positioning or copying fails before adding those cases.

**Seven ordinary registrations.**
