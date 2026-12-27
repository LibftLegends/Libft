# Regex matching, replacement, and cache behavior

[Verified cases and current lifecycle contract](regex_implementation_batch.md) supersede the original coverage estimates below.

The [implementation](../../Modules/Regex/regex.cpp) delegates to the C++ modified ECMAScript grammar. The [registered bodies](../../Test/Test/test_regex_count_matches.cpp) already prove ordinary full matching, substring search, zero-width counting, a captured replacement, and one optional unmatched group. The [baseline ledger](regex.md) retains the ordinary argument and syntax guards. Each row below specifies one new registration.

## Anchor and lookaround contract

The grammar supports positive and negative lookahead and omits lookbehind. Libft maps unsupported syntax rejected by the compiler to `FT_ERR_INVALID_ARGUMENT`. The two anchor fixtures independently prove boundary rejection. The existing `^|$` count body already establishes the number of boundary matches on a normal nonempty input. [C++ draft grammar](https://eel.is/c++draft/re.grammar) and [modified ECMAScript assertions](https://en.cppreference.com/cpp/regex/ecmascript).

| ID | Independent test |
|---|---|
| REG-G01 | Search `a(?=b)` in `"ab"` and require success with true. |
| REG-G02 | Search `a(?=b)` in `"ac"` and require success with false. |
| REG-G03 | Search `a(?!b)` in `"ac"` and require success with true. |
| REG-G04 | Search `a(?!b)` in `"ab"` and require success with false. |
| REG-G05 | Validate `(?<=a)b` and require `FT_ERR_INVALID_ARGUMENT`. |
| REG-G06 | Validate `(?<!a)b` and require `FT_ERR_INVALID_ARGUMENT`. |
| REG-G07 | Search `^a` in `"ba"` and require false. A version ignoring the leading anchor would find the interior occurrence. |
| REG-G08 | Search `a$` in `"ab"` and require false. A version ignoring the trailing anchor would find the prefix. |

These eight cases replace the grouped historical PAR-100. They pin the grammar used by these APIs. No flags parameter is exported.

## Independent public behaviors

| ID | Independent test |
|---|---|
| REG-B01 | Validate an empty pattern and require success. The existing zero-width count case uses the counting entry point. |
| REG-B02 | Full-match an empty pattern against empty text and require true. |
| REG-B03 | Full-match `"a"` against `"ba"` and require false even though the same pattern occurs in the text. |
| REG-B04 | Search an empty pattern in empty text and require true. |
| REG-B05 | Count capture slots for noncapturing `(?:a)` and require one slot for the full match. |
| REG-B06 | Extract `(a*)` from `"b"` and require the participating group to have matched=true, start 0 and length 0. The optional group test exercises a different state. |
| REG-B07 | Capture `(b)` in the byte string `"\xC3\xA9" "b"` and require group 1 byte offset 2. Use ASCII pattern matching on the two preceding UTF-8 bytes. |
| REG-B08 | Call capture with capacity zero and a real sentinel slot. Require required count 2 for `(a)` on `"a"`, status `FT_ERR_OUT_OF_RANGE`, and unchanged slot. |
| REG-B09 | Call capture with capacity greater than the required count and require the first unused slot to retain its seeded fields. |
| REG-B10 | Replace `"z"` with `"Y"` in `"abc"` using a distinct initialized destination and require `"abc"` on success. |
| REG-B11 | Replace all `"a"` in `"aa"` with an empty replacement. Require a preseeded initialized output to become empty and NUL-terminated. |
| REG-B12 | Replace `"a"` in `"aba"` with `"$$"` and require `"$b$"`. The existing replacement test only checks numbered captures. |
| REG-B13 | With a destroyed output, use a malformed pattern. Require `FT_ERR_INVALID_ARGUMENT` and unchanged destroyed state because compilation fails before assignment. REG-L01 covers the valid pattern reaching assignment and aborting. |

Preserve the existing exact-capacity capture assertion. Strengthen its registered body to seed and check every capture slot across the insufficient nonzero capacity call before the later successful call. The same body can assert the unmatched group's start field. Count this as one existing-body correction (REG-BS01).

## Cache correctness through public calls

The [module README](../../Modules/Regex/README.md) documents a thread-local two-entry cache for short classic-locale patterns and uncached compilation for longer patterns, opening braces, or other locales. Exact eviction order remains an implementation detail. These cases check observable results across those paths.

| ID | Independent test |
|---|---|
| REG-C01 | Full-match a literal pattern of 256 characters using a 257-byte NUL-terminated backing array. In the classic locale, repeat with a distinct pattern pointer of equal content and require the same true result. |
| REG-C02 | Warm the classic-locale cache with a 256-character literal. Then query a 257-character pattern that shares the first 256 bytes against text equal only to the 256-character prefix. Require a false full match. |
| REG-C03 | Warm two patterns whose length and capture count differ. Revisit the older pattern after the second compilation and require its original capture count. This checks the second-slot lookup with a semantic oracle. |
| REG-C04 | Warm two patterns, compile a third, then revisit the first. Verify its capture count after replacement of a cache slot. Use three short patterns with distinct capture counts. |
| REG-C05 | Warm a classic-locale pattern and use the existing custom ctype facet in [the standalone locale check](../../Test/Efficiency/Standalone/check_regex_locale.cpp) to change character classification. In an isolated process, assert classic, custom and restored-classic match outcomes and restore the original global locale. Keep the facet table and locale alive throughout the comparisons. |

**Count.** 26 additional ordinary cases, one existing-body correction, and one retired grouped parent (PAR-100), for a net increase of 25.
