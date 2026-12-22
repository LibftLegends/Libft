# Foundation atomic missing-test baseline

**Linux verification, 2026-12-18** — ERR-O-01, ERR-O-02a/b and ERR-O-03b/c/d using the public-contract IDs passed. [Tests and execution details](../review_checkpoint.md#errno-test-progress). Windows remains pending. Earlier missing counts below describe the original audit.

**Linux verification, 2026-12-18** — B-MEM-03a, FND-02a/b (3 new tests) passed. [Run details](../review_checkpoint.md#basic-test-progress)

**Implemented and passed on Linux, 2026-12-18** — B-MEM-02a/b, B-MEM-03b.1–3 (5 tests). [Test registrations](../../Test/Test/test_basic_memory_boundaries.cpp) · [Focused run](../review_checkpoint.md#basic-test-progress)

Native Windows static review, 2026-12-05. Each row below is one independently runnable `FT_TEST` setup, split by method/input/source or receiver state/failure site when those differ. Assertions that describe consequences of one invocation stay together. This durable list replaces grouped foundation gaps where stated. No source, tests, or builds were modified or run.

## Basic — 9 missing cases

| ID | Independent test setup | Evidence / expected assertions |
|---|---|---|
| FND-01f | Call `ft_strcat_s` with destination not NUL-terminated within `destination_size`. | Assert invalid argument and effects confined to the declared range; no matching body found. |
| FND-02a | Fail CMA allocation for `ft_utf8_to_utf16`. | Assert null result and output-length contract; reverse conversion failure does not cover it. |
| FND-02b | Fail CMA allocation for `ft_utf8_to_utf32`. | Assert null result and output-length contract; reverse conversion failure does not cover it. |
| B-MEM-02a | `ft_memmem` with null haystack and positive needle length. | Assert null result. |
| B-MEM-02b | `ft_memmem` with valid haystack, null needle, positive needle length. | Assert null result. |
| B-MEM-03a | `ft_memswap(buffer, buffer, length)`. | Assert original pointer returned and bytes unchanged; implementation has explicit same-pointer branch. |
| B-MEM-03b.1 | `ft_memswap(valid_left, nullptr, 0)`. | Assert the valid left pointer is returned and bytes remain unchanged. The non-null left pointer distinguishes this zero-size result from null-operand rejection. |
| B-MEM-03b.2 | `ft_memswap(nullptr, valid_right, positive_length)`. | Assert null result and valid right bytes unchanged. |
| B-MEM-03b.3 | `ft_memswap(valid_left, nullptr, positive_length)`. | Assert null result and valid left bytes unchanged. |

The two positive-length `ft_memmem` cases and the three null/zero `ft_memswap` cases use different inputs; retain separate test registrations. Existing covered zero-needle behavior for `ft_memmem` is not counted here.

## Errno — 6 missing cases

| ID | Independent test setup | Evidence / expected assertions |
|---|---|---|
| ERR-O-01 | Invoke `ft_exit` from an isolated child with a requested exit code. | Assert the child status; no direct `ft_exit` test body found. |
| ERR-O-02a | Capture `ft_perror(nullptr, FT_ERR_SUCCESS)`. | Assert exact output from the null-prefix branch. |
| ERR-O-02b | Capture `ft_perror(nonnull_prefix, FT_ERR_SUCCESS)`. | Assert exact prefix-plus-newline output. |
| ERR-O-03b | Invoke `ft_exit` in a child with nonnull message and zero system errno. | Assert the diagnostic prefix/newline and requested child exit status. |
| ERR-O-03c | Invoke `ft_exit` in a child with null message and nonzero system errno. | Assert mapped diagnostic text/newline and requested child exit status. |
| ERR-O-03d | Invoke `ft_exit` in a child with null message and zero system errno. | Assert no diagnostic output and requested child exit status. |

`ERR-O-02a/b` are separate because `errno_perror.cpp` has distinct null-prefix and success-code branches. ERR-O-03a aliases ERR-O-01 (requested child status); keep ERR-O-03b/c/d separate because they exercise distinct diagnostic conditions. Historical FND-03d/f/g rows are not additive in the active count. Native-Windows stderr-write failure remains provisional and excluded from this missing count.

## Advanced — 4 missing, 2 provisional

| ID | Status | Independent setup | Expected assertions / evidence |
|---|---|---|---|
| FND-04c.1 | MISSING | `ft_utf8_next_grapheme` index exactly at end. | Out-of-range; index and grapheme-length output remain stable. |
| FND-04c.2 | MISSING | Same API with index past end. | Out-of-range; outputs remain stable. |
| FND-04e.1 | MISSING | Force allocation failure in valid `ft_utf8_duplicate_grapheme`. | Error/null output and index contract; no failure body found. |
| FND-05c.1 | MISSING | Force `adv_strjoin_multiple` result allocation failure. | Null result; reset allocator and verify successful retry. |
| FND-04b.p1 | PROVISIONAL | `ft_utf8_transform` malformed input. | Confirm expected behavior/state contract before assigning a gap. |
| FND-04b.p2 | PROVISIONAL | `ft_utf8_transform` null-hook input. | Confirm null-hook contract/equivalence before assigning a gap. |

The old FND-05f invalid-locale/null-argument row is covered by `test_basic_locale.cpp` and `test_advanced_strings.cpp`; it contributes zero. Existing valid transform, grapheme duplicate, and `adv_split` allocation cases remain covered.

## Buffer — 15 missing, 2 provisional, 11 drafted

### Missing cases

| ID | Independent test setup | Expected assertions |
|---|---|---|
| FND-07b.1 | Force allocation failure at `reserve` growth. | Preserve bytes/capacity; reset CMA limit and retry. |
| FND-07c.1 | Force allocation failure at `append` growth. | Preserve bytes/size/cursor; reset and retry. |
| FND-07d.1 | Force destination allocation failure in `append_buffer`. | Preserve source and destination; reset and retry. |
| FND-07e.1 | Force `shrink_to_fit` allocation failure. | Preserve old allocation/data and retry successfully. |
| FND-08a.1 | Truncated `read_u8`. | Error; output and cursor unchanged. |
| FND-08a.2 | Truncated `read_u16_be`. | Error; output and cursor unchanged. |
| FND-08a.3 | Truncated `read_u16_le`. | Error; output and cursor unchanged. |
| FND-08a.4 | Truncated `read_u32_be`. | Error; output and cursor unchanged. |
| FND-08a.5 | Truncated `read_u32_le`. | Error; output and cursor unchanged. |
| FND-08a.6 | Truncated `read_u64_be`. | Error; output and cursor unchanged. |
| FND-08a.7 | Truncated `read_u64_le`. | Error; output and cursor unchanged. |
| FND-08b.1 | `read_varuint64` on unterminated continuation bytes. | Error; output and cursor unchanged. |
| FND-08b.2 | `read_varuint64` on >10-byte/overflow encoding. | Error; output and cursor unchanged. |
| FND-06l.1 | `move` from an uninitialized source. | Lifecycle abort; explicit production guard. |
| FND-06l.2 | Self-move initialized buffer. | Success and content/state unchanged; explicit production no-op branch. |

### Provisional cases

| ID | Independent setup | Reason not counted missing |
|---|---|---|
| FND-06b | Initialize one receiver twice, expecting abort. | Current test uses correct receiver, but Windows abort capture is in-process: first initialization mutates that target before second call aborts, conflicting with the test's later uninitialized-state assertion. Needs Windows-safe postcondition/isolation. |
| FND-08c | Round-trip `INT64_MIN` and `INT64_MAX` through signed varint helpers. | Boundary values were not confirmed in inspected existing round-trip body; the pair fits one successful setup. |

### Existing DRAFTED cases, atomic count = 11

These are already present but unrun in `test_buffer_byte_buffer_lifecycle.cpp`; they are not missing additions. Each line is a separate planned `FT_TEST` setup, even where current registrations group them.

| ID | Setup represented by existing draft assertion |
|---|---|
| FND-06a.1 | Fresh default state then capacity/fixed initialize succeeds. |
| FND-06c.1 | Destroyed buffer accepts repeated destroy and error queries. |
| FND-06d.1 | Initialize after destroy restores empty/default fields. |
| FND-06f.1 | Copy-initialize over initialized destination; source and copied data/capacity/cursor are preserved. |
| FND-06k.1 | Self-copy initialize leaves content unchanged. |
| FND-06g.1 | Copy from destroyed source clears initialized destination; destination can reinitialize. |
| FND-06h.1 | Move initialized source into initialized destination; storage/cursor/fixed/mutex ownership transfers and source resets. |
| FND-06h.2 | Reinitialize moved-from source successfully. |
| FND-06i.1 | Move from destroyed source clears initialized destination; destination can reinitialize. |
| FND-06j.1 | Rvalue initialize transfers initialized source data and resets source. |
| FND-06e.1/.2 | Separate uninitialized-receiver and destroyed-receiver append-abort setups. |

FND-06b is excluded from DRAFTED to avoid counting the same setup twice; it is the one provisional scenario described above. The seven current registrations correspond to 11 valid DRAFTED setups plus that provisional setup.

## GetNextLine

Keep the detailed atomic rows only in [`get_next_line.md`](get_next_line.md). This baseline intentionally does not copy them, preventing double-entry. Its current verified count is **35 MISSING and 4 undecidable**, with covered children contributing zero. FND-09/10 grouped missing roots are superseded by the numbered children in that separate list.

## Rollup for this baseline

| Module | MISSING | PROVISIONAL | DRAFTED |
|---|---:|---:|---:|
| Basic | 9 | 0 | 0 |
| Errno | 6 | 0 | 0 |
| Advanced | 4 | 2 | 0 |
| Buffer | 15 | 2 | 11 |
| GetNextLine (linked list, not duplicated here) | 35 | 4 | 0 |
| **Total** | **69** | **8** | **11** |

These are atomic case counts, not registration counts. In particular, Buffer's 11 valid DRAFTED cases are grouped within six sound FT_TEST bodies, while the seventh registration exercises the repeated-initialize abort but has a conflicting Windows postcondition.
