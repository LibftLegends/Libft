# ft_istringstream operation and ownership follow-up

[CPP_class string input streams draft registrations](cpp_class_string_input_drafts.md) are awaiting compilation and execution. The original audit follows.

The [source](../../Modules/CPP_class/cpp_class_istringstream.cpp) and [direct lifecycle tests](../../Test/Test/test_cpp_class_istringstream_lifecycle.cpp) were matched across the base owner, nested string buffer, heap results and public extraction overloads. Existing bodies assert live-source moves into U, I and D receivers, live self-move, retry after a buffer-lock failure, nested allocation failure from U, and numeric extraction without consuming the cursor. The string extraction overload has separate receiver guards.

| ID | Single lifecycle case | Required result |
|---|---|---|
| ISF-L01 | Reinitialize an already live stream using a valid source. | Base initialization aborts before preparing its nested buffer again. |
| ISF-L02 | Initialize a fresh stream with a real default-constructed source string. | Abort from the live-source requirement. Use a child abort fixture that does not strand constructor work in the parent. |
| ISF-L03 | Initialize a fresh stream with a destroyed source string. | Abort on the destroyed source through the nested assign path. |
| ISF-L04 | Move a distinct default source into a populated live destination. | Abort before destination cleanup. Use a fixture with live, owned payload prepared before the target guard. |
| ISF-L05 | Move a real D source into a U destination. | Both end D, no acquired allocations and the diagnostic propagates. |
| ISF-L06 | Move a real D source into a populated I destination. | Release the prior nested buffer and mutex; both end D, with no remaining allocation. |
| ISF-L07 | Move a D stream into itself. | Success and D remains unchanged with no ownership transferred. |
| ISF-L08 | Reject the source's outer stream mutex acquisition during move. | Destination ends D, source stays live with unchanged cursor and owned resources, and retry succeeds. Existing failure test enables only the nested buffer mutex. |
| ISF-L09 | Initialize from D and fail the nested string's first backing allocation. | Destroyed base and buffer, one null reallocation and ordinary attempt, exact no-memory error and safe retry. Existing allocation body starts U. |
| ISF-L10 | Let a live stream with owned buffer and enabled base mutex leave scope. | Ordinary destructor releases both resources before controller teardown. |
| ISF-L11 | Report outer mutex failure during destroy after its actual release. | Preserve first error and still destroy the nested buffer, with no live slots left. |
| ISF-L12 | Report nested buffer mutex failure during destroy with successful outer teardown. | Both owners become D, all owned allocations released, and nested failure stored and returned. |
| ISF-L13 | Invoke `operator>>(ft_string&)` on a default receiver with a live output string. | A real default input aborts before changing the output. The existing inactive body invokes only integer extraction. |
| ISF-L14 | Invoke `operator>>(ft_string&)` on a destroyed receiver with a live output string. | Destroyed-state abort with the output unchanged, through the string extraction entry point. |

| ID | Single ordinary operation | Required result |
|---|---|---|
| ISF-01 | Initialize an istringstream from an allocated empty input string. | Success, zero available bytes on a positive read, zero count and valid status. This resolves the empty success part of CPP-L15. |
| ISF-02 | Fail the first ordinary CMA allocation in `get_string()` while the source stream is live. | Target `sizeof(ft_string)`, return null, record no memory and retain original source position. The existing body allows the returned owner before failing its backing buffer. |
| ISF-03 | Let `get_string()` allocate its owner and fail the outer stream lock. | Return null with exact lock error and release the returned owner before controller cleanup. |
| ISF-04 | Call `get_string()` after consuming the entire nonempty stream. | Owned initialized empty string and unchanged exhausted cursor. |
| ISF-05 | Call `get_string()` after consuming a prefix of a binary string with a NUL in the remaining input. | Return exact remaining bytes, size and terminator. The next read begins at the same position. |
| ISF-06 | Extract into a live string output while failing the outer stream lock. | Preserve output, publish exact injected status, and leave the cursor unchanged. Existing first-lock failure covers integer extraction. |
| ISF-07 | Extract a string into an explicitly destroyed destination. | Reinitialize destination with the remaining text and keep the stream cursor unchanged. Existing success uses a default destination. |
| ISF-08 | Read through the base API with no base mutex and an enabled nested buffer mutex. Fail the nested mutex acquisition. | Read returns minus one, stores the nested lock error, clears base count and marks the stream invalid. Caller bytes and nested cursor remain unchanged. |
| ISF-09 | Call `get_string()` with only the nested buffer mutex enabled and fail its acquisition. | Return null, preserve the cursor, and release the allocated output owner. This is separate from failure of the outer stream lock. |

Use the established recursive override only when there is a single real acquisition at the intended stage. For teardown errors use a scoped report-after-release seam. The current grouped allocation-failure body should also capture the individual reallocation callback deltas and check zero live tags immediately after each failure. This is one existing-body correction. Keep the integer parser's accepted input and range policy separate.

**23 new cases**, including 14 lifecycle and nine ordinary, plus one existing-body correction.
