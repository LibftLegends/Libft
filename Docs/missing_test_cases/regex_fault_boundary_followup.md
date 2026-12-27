# Regex error boundaries and exact failure fixtures

[Verified cases and current lifecycle contract](regex_implementation_batch.md) supersede the original coverage estimates below.

The [implementation](../../Modules/Regex/regex.cpp) has one compile error boundary and separate runtime error handling for match, search, count, replacement, and capture. The [registered bodies](../../Test/Test/test_regex_count_matches.cpp) verify malformed-pattern status in matching and counting. The [ownership follow-up](regex_owner_broader_followup.md) separately covers final CMA-backed output assignment.

Use the valid, small patterns below and arm exactly one test-build stage. Place the seam inside the operation's guarded region, scoped to the calling thread. Record the reached stage before propagating the injected error. A pre-operation `std::bad_alloc` proves exception mapping and publication behavior at that stage. For actual allocator denial, use the [CMA global overloads](../../Modules/CMA/cma_global_overloads.cpp) only after confirming the native Windows test link routes the selected standard-library allocation through them. Enable denial only around the named operation, and verify an exact denied request. Standard-library calls can use different amounts of storage or share compiled regex state, so a cap or a guessed allocation ordinal by itself cannot establish a cache-copy failure.

| ID | Stage and fixture | Independent outcome |
|---|---|---|
| REG-F01 | Classic locale, fresh thread, `regex_is_match("(ab)", "ab", &result)`. Fail construction after the cache miss. | `FT_ERR_NO_MEMORY`, false sentinel retained, successful retry returns true. |
| REG-F02 | Warm `"ab"` in classic locale. Fail the cache-hit copy when full-matching `"ab"` against itself. | `FT_ERR_NO_MEMORY`, false sentinel retained, successful retry returns true. |
| REG-F03 | Warm two short patterns with different capture counts. Compile a third and fail at the insertion-copy boundary before replacing the selected entry's compiled value. | `FT_ERR_NO_MEMORY` and unchanged caller count. The two original keys still yield their own captures, and retrying the third returns its distinct count. |
| REG-F05 | Fail immediately before `std::regex_match` in a full-match call on `"a+" / "aaa"`. | `FT_ERR_NO_MEMORY`, false sentinel retained, successful retry returns true. |
| REG-F06 | Fail immediately before `std::regex_search` in an ordinary search on `"a+" / "baaa"`. | `FT_ERR_NO_MEMORY`, false sentinel retained, successful retry returns true. |
| REG-F07a | Fail creation of the count iterator for `"a" / "a-a"` after compile succeeds. | `FT_ERR_NO_MEMORY`, nonzero count sentinel retained, successful retry returns 2. |
| REG-F07b | Fail the first iterator advancement in the same fixture after the local count advances to 1. | `FT_ERR_NO_MEMORY`, caller count still holds the sentinel, successful retry returns 2. |
| REG-F08 | Fail the replacement materialization call after successful compile. Use `"a" / "a-a"`, replace with `"x"`, destination seeded to `"keep"`. | `FT_ERR_NO_MEMORY`, original value remains, successful retry produces `"x-x"`. |
| REG-F09 | Fail the separate capture search for `"(a)" / "a"`, with two sentinel slots and a sentinel count. | `FT_ERR_NO_MEMORY`, no slot/count publication, retry returns two correct spans. |
| REG-F10 | Fail the uncached compile call selected by the valid short pattern `"a{2}"` and text `"aa"`. | `FT_ERR_NO_MEMORY`, false result sentinel retained, successful retry returns true. |
| REG-F11 | Inject a simple non-`std::bad_alloc`, non-`std::regex_error` test exception inside compile, using a valid short pattern. | `FT_ERR_INTERNAL`, and the selected wrapper preserves its output sentinel. |
| REG-F12 | Inject an unexpected exception at the full-match operation on the F05 fixture. | `FT_ERR_INTERNAL`, false sentinel retained. |
| REG-F13 | Inject an unexpected exception at the search operation on the F06 fixture. | `FT_ERR_INTERNAL`, false sentinel retained. |
| REG-F14 | Inject an unexpected exception after local match counting begins on the F07b fixture. | `FT_ERR_INTERNAL`, caller count retains its sentinel. |
| REG-F15 | Inject an unexpected exception before replacement materialization on the F08 fixture. | `FT_ERR_INTERNAL`, destination remains `"keep"`. |
| REG-F16 | Inject an unexpected exception at capture search on the F09 fixture. | `FT_ERR_INTERNAL`, caller count and capture slots retain their sentinels. |

The insertion source changes the private `recent` selector before copying into the destination slot. The F03 pre-copy injection preserves the slot's old key and compiled value. It can change the next eviction choice. Use the existing two keys as correctness witnesses only and avoid asserting the private selector. If the library throws inside assignment to an already populated slot, keeping the old key paired with the old compiled value is the required invariant. Verify the library's exception guarantee or stage the compiled value before publishing a replacement. The plain metadata copy has no allocating or fallible operation to inject.

**Count.** 16 ordinary cases replace the grouped PAR-98 with exact stage and status assertions, for a net increase of 15. Native allocator interception remains a verification task where supported. The catch and output-publication tests can use the deterministic operation seam independently.
