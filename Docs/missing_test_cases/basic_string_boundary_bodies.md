# Basic string and ASCII boundary audit

**Implemented and passed on Linux, 2026-12-18** — BSB-01–25 (25 tests). [Test registrations](../../Test/Test/test_basic_string_boundaries.cpp) · [Focused run](../review_checkpoint.md#basic-test-progress)

This pass adds 25 individual runtime cases and three corrections to existing test bodies. No historical MISSING parent is retired. The registrable cases below supplement the [declaration census](basic_declaration_census.md), [ASCII classification review](basic_ascii_classification.md) and [text boundary review](basic_text_boundaries.md).

## New runtime cases

| ID | Independent test case |
|---|---|
| BSB-01 | Put a three-byte needle at candidate 63 in `ft_strnstr`. Set the bound to end immediately after the needle. Verify it matches exactly at the limit, one byte below the optimized prefix scan threshold. |
| BSB-02 | Put a three-byte needle at candidate 64 in `ft_strnstr`. Set the bound to end immediately after the needle. Verify the match at the first optimized handoff boundary. The existing handoff body uses a longer bound. |
| BSB-03 | Use a short bounded haystack with an interior NUL and a complete needle after it. Verify `ft_strnstr` returns null, exercising its short scan rather than the optimized prefix scan. |
| BSB-04 | Append with `ft_strlcat` using exactly enough declared capacity for the result and terminator, plus a sentinel outside that region. Verify the reported length, exact fit, and sentinel. |
| BSB-05 | Copy a nonempty string with `ft_strncpy_s` and maximum copy length `FT_SYSTEM_SIZE_MAX` into an exact-fit destination. Verify success and exact bytes so an unguarded maximum-plus-one cannot break the scan. The existing maximum-length test targets append. |
| BSB-06 | Copy an empty source via `ft_strncpy` with positive count. Verify the entire declared span is NUL-padded, the original destination pointer is returned, and the sentinel after the span survives. |
| BSB-07 | Compare distinct backing arrays with identical C strings and different bytes after the terminators via `ft_strcmp`. Verify zero. |
| BSB-08 | Search for a byte present only after an interior terminator with `ft_strchr`. Verify null. |
| BSB-09 | Use `ft_strrchr` on an array with a match before the interior terminator and a second matching byte after it. Verify the first address. |
| BSB-10 | Compare two equal strings via `ft_locale_compare` and a nonnull empty locale name. Verify zero. The test should be independent of which environment locale is available. |
| BSB-11 | Compare an empty left operand and nonempty right operand via `ft_locale_compare` with explicit `C` locale. Verify negative ordering. |
| BSB-12 | In a fresh thread, call `ft_strtok` with a null input and valid delimiters before any input is supplied. Verify null. |
| BSB-13 | During tokenization, supply a new input buffer with null delimiters, then resume by supplying only valid delimiters. Verify the first token comes from the new input and points into its buffer. BTE-24 passes no new buffer during the null-delimiter call. |
| BSB-14 | Convert the last lowercase ASCII letter to uppercase via `ft_to_upper`. Place the adjacent byte immediately after it and assert the resulting `Z` and unchanged adjacent byte. |
| BSB-15 | Convert the last uppercase ASCII letter to lowercase via `ft_to_lower`. Place the adjacent byte immediately after it and assert the resulting `z` and unchanged adjacent byte. |
| BSB-16 | Pass the byte immediately after `9` to `ft_isdigit`. Verify false. The earlier test covers the adjacent byte below `0`. |
| BSB-17 | Pass the first ASCII uppercase letter to `ft_isalpha`. Verify true. |
| BSB-18 | Pass the last ASCII lowercase letter to `ft_isalpha`. Verify true. |
| BSB-19 | Pass the byte immediately after `F` to `ft_isxdigit`. Verify false. The earlier test checks the corresponding lowercase rejection. |
| BSB-20 | Pass the byte immediately below DEL to `ft_iscntrl`. Verify false. |
| BSB-21 | Pass an out-of-byte-range positive integer whose low byte is a space to `ft_isspace`. Verify false. |
| BSB-22 | Pass an out-of-byte-range positive integer whose low byte is an ASCII digit to `ft_isalnum`. Verify false. |
| BSB-23 | Give `ft_strnlen` an unterminated array whose full storage length equals the bound. Verify it returns the bound. |
| BSB-24 | Pass two equal, separately allocated unterminated character arrays to `ft_strncmp`, with length equal to the full live arrays. Verify equality at the bound. |
| BSB-25 | Pass two unterminated arrays that differ only by ASCII case to `ft_strncasecmp`, with length equal to the full live arrays. Verify equality at the bound. |

## Existing-body corrections

| Registration | Required assertion |
|---|---|
| `test_basic_strcpy_s_basic` | Check the initialized tail sentinels after the terminator. The existing assertions stop at the copied NUL. |
| `test_strncpy_s_copies_within_bounds` | Use explicit SUCCESS and verify its prefilled tail after the copied terminator remains intact. |
| `test_basic_strlcat_null_arguments_errno` | Initialize a nonempty destination and assert its bytes remain unchanged on null source. Rename the body to describe the actual behavior. |

## Coverage and API follow-up

- The existing `ft_strnstr` handoff body proves matches on either side of candidate 64, a blocked partial match and rejection after an early NUL with a long bound. The two exact-boundary additions distinguish the threshold equality from the next-lower value.
- The secure string copy/append bodies already own the pointer checks, zero capacity, input truncation, destination clearing, and exact-fit results in [their focused ledger](basic_secure_string_copy_append.md). Overlap remains unspecified for the secure string APIs. No overlap policy is inferred from which copy helper they call.
- The three tokenizer additions already tracked by BTE-22–24 remain independent. BTE-S01 still owns the deterministic interleaving correction. The null-input/null-delimiter fixtures require local buffers to stay alive through the last continuation.
- The existing locale bodies cover null-locale ordering, named classic ordering, equality, invalid locale, and both null operands. The wrapper's `-1` error return also represents valid negative ordering. This is a legacy result ambiguity rather than a new test expectation. The delegated native and locale-allocation failure seams belong to the System_utils review.
- Case conversion and classification operate on ASCII without allocating. The existing lower and uppercase bodies already exercise high bytes and terminator boundaries. The character classifiers that are not listed above already have direct class and boundary assertions in the ASCII review.
