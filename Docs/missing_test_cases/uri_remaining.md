# URI remaining-path audit

[Verified URI results and case index](uri_implementation_batch.md) cover all 93 accepted cases. The review below records the original findings.

## Scope and relationship to `uri.md`

This document records endpoint and bracketed-authority paths added after the initial [`uri.md`](uri.md) intake. The current accepted supplement imports `URI-R01–14`, `URI-R16/17`, and `URI-R20/21` (18 MISSING total: 3 lifecycle and 15 other), raising URI's accepted MISSING total from 32 to 50. `URI-R15` strengthens one existing body; `URI-R18/19/22` remain provisional and add no MISSING cases.

Evidence is from `Libft/Modules/URI/uri.hpp`, `README.md`, `uri_parse.cpp`, `uri_normalize.cpp`, `uri_query_has_key.cpp`, `uri_query_get_value.cpp`, `uri_query_find_value` in `uri_internal.cpp`, and all URI API calls across `Libft/Test`. The relevant current tests are `test_uri_parse.cpp`, `test_uri_normalize.cpp`, `test_uri_query_get_value.cpp`, and `test_uri_query_has_key.cpp`; no different-prefix FT_TEST body exercises the remaining outcomes below. Efficiency benchmarks are not test evidence.

## Supplemental candidate inventory

| ID | Status | Scope | Independent public outcome | Existing assertion / implementation evidence |
|---|---|---|---|---|
| URI-R01 | MISSING | Other | Parse a valid bracketed host without a port; assert the host field retains the brackets and port is null. | No bracketed authority in `test_uri_parse.cpp`; `uri_parse_authority` recognizes `[` and ends host at matching `]`, then returns success if no suffix. This is a reachable standard bracketed-host path; no claim is made that the code validates IPv6 literal contents. |
| URI-R02 | MISSING | Other | Parse a valid bracketed host with a port; assert bracketed host and exact port field, including userinfo if present in the fixture. | Existing absolute URI test covers only conventional `host:port`; bracket branch separately assigns host through `]` and then assigns port after `:`. |
| URI-R03 | MISSING | Lifecycle | A non-colon byte immediately after the matching `]` returns `FT_ERR_INVALID_ARGUMENT`; assert all components null and live CMA allocation slots restored before controller end. | The bracket branch allocates host before checking the suffix, then returns invalid-argument. `uri_parse` destroys components on authority error. No current body covers this post-allocation error/unwind site. |
| URI-R04 | MISSING | Lifecycle | Fail the bracketed-host component allocation after earlier components have succeeded; assert `FT_ERR_NO_MEMORY`, null fields, and zero live tracked allocations before controller end. | This is the bracketed-host allocation call site, distinct from conventional host assignment in `URI-L05`; no current test injects it. Use the CMA cap plus tracking method documented in `uri.md`; record target request/phase and prior backend attempts before teardown. |
| URI-R05 | MISSING | Lifecycle | Fail the bracketed-port allocation after host allocation; assert no-memory, null fields and zero live tracked allocations before controller end. | This is the bracket-specific port call site, distinct from conventional port assignment in `URI-L06`; no current test injects it. The failure must occur after host was tracked, and parse cleanup must release it. |
| URI-R06 | MISSING | Other | `uri_normalize(nullptr, nonzero_size)` returns null and leaves `uri_get_error() == FT_ERR_INVALID_ARGUMENT`. | No normalize argument-error body. `uri_normalize` delegates to `uri_parse`, which rejects null input/nonzero size. |
| URI-R07 | MISSING | Other | `uri_normalize(nullptr, 0)` succeeds with an allocated empty string and `FT_ERR_SUCCESS`. | No empty-normalize body. Parse permits null/zero span, assigns empty path, then normalizer builds a one-byte empty string. Caller frees result with `cma_free`. |
| URI-R08 | MISSING | Other | A non-null empty span normalizes to an allocated empty string and success. | Same empty-path result via non-null input; no test distinguishes this valid zero-length input from null/zero. |
| URI-R09 | MISSING | Other | An empty query marker remains present after normalization (`?` stays `?`). | `uri_parse_tail` creates a non-null empty query component; `uri_build_normalized` emits `?` when the component pointer is present. No test covers empty query preservation. |
| URI-R10 | MISSING | Other | An empty fragment marker remains present after normalization (`#` stays `#`). | Same pointer-presence behavior for fragment; no test covers empty fragment preservation. |
| URI-R11 | MISSING | Other | `uri_normalize(valid_small_pointer, FT_SYSTEM_SIZE_MAX)` returns null and reports `FT_ERR_OUT_OF_RANGE` without reading the supplied span. | No normalize length-boundary body. `uri_normalize` propagates `uri_parse`'s early size guard. |
| URI-R12 | MISSING | Other | `uri_query_has_key(nullptr, 0, "flag", 4)` returns false and sets `uri_get_error()` to `FT_ERR_NOT_FOUND`. | `test_uri_query_has_key_matches_encoded_keys_and_duplicate_first_value` checks `uri_query_has_key("", 0, "flag", 4)`; no body checks the distinct null/zero pointer case. `uri_query_find_value` normalizes null/zero query to `""` then returns not-found; wrapper stores that error. |
| URI-R13 | MISSING | Other | `uri_query_has_key(valid_pointer, FT_SYSTEM_SIZE_MAX, valid_key, key_size)` returns false and sets out-of-range. | No query-has-key size-boundary body. `uri_query_find_value` checks query span size before reading it and wrapper stores helper error. |
| URI-R14 | MISSING | Other | `uri_query_has_key(valid_query, query_size, valid_pointer, FT_SYSTEM_SIZE_MAX)` returns false and sets out-of-range. | Separate key-span boundary in the same helper; no body covers it. |
| URI-R15 | STRENGTHEN EXISTING | Other | Existing missing-key case should also assert `uri_get_error() == FT_ERR_NOT_FOUND`. | `test_uri_query_has_key_accepts_empty_and_encoded_values` already asserts false for a missing key; adding the error assertion strengthens that body and does not create another FT_TEST registration. |
| URI-R16 | MISSING | Other | `uri_query_get_value` for a present `key=` pair returns a non-null allocated empty string and success. | Existing query-get body has a query containing `empty=` but retrieves `name` and a flag without `=`; it never retrieves the explicit empty-value pair. The separate has-key body proves only boolean acceptance. |
| URI-R17 | MISSING | Other | A missing key in a zero-length query returns null and `FT_ERR_NOT_FOUND`. | Existing query-get body checks a missing key in nonempty text. Empty-query loop termination is a distinct endpoint path. |
| URI-R18 | PROVISIONAL | Other | URI last-error state remains isolated between threads; each thread sets a distinct error through public calls and reads its own code. | `uri_internal.cpp` declares `g_uri_error` `thread_local`, but URI header/README have no thread-safety or TLS promise. `Libft/AGENTS.md` class error/thread-safety rules do not apply to this C aggregate/module diagnostic. Treat as implementation characterization until contract is added. |
| URI-R19 | PROVISIONAL | Other | A zero-length key (including null pointer with size zero) matches an empty query key such as `=value` according to a documented policy. | Helper logic accepts null/zero spans and can match an empty encoded key, but README does not say whether empty keys are intended. Existing all-null zero-span `uri_query_has_key` assertion covers one empty case only. |
| URI-R20 | MISSING | Other | `uri_normalize` on malformed bracket syntax returns null and retains the parser's `FT_ERR_INVALID_ARGUMENT` in `uri_get_error()`. | Parser's unmatched-bracket failure is in accepted `URI-O04`, but no normalize body checks the wrapper's null result/error propagation. |
| URI-R21 | MISSING | Other | A parse-stage allocation failure inside `uri_normalize` returns null and propagates `FT_ERR_NO_MEMORY`, distinct from final normalized-output allocation failure `URI-O05`. | `uri_normalize` returns immediately when `uri_parse` fails; no normalize body injects a parser-stage allocation failure. Use a CMA cap that blocks a parser component request and capture error before controller end. |
| URI-R22 | PROVISIONAL | Other | An explicit empty port after a bracketed host is represented as a non-null empty port string, distinct from no port. | Source assigns the zero-length span after `]:`, but README does not define whether an empty port is an accepted URI form. Keep this as a contract question, not a stable expected assertion. |

## Bracketed-authority branch distinctions

The conventional authority branch finds the last `:` before the path/query/fragment separator, allocates host before it, then allocates port. The bracketed branch instead scans for `]`, allocates the host including brackets, and only treats the immediately following `:` as a port separator. These are distinct reachable control-flow and allocation sites, so R01–R05 do not duplicate `URI-L05`/`URI-L06` in the accepted ledger.

The unmatched-bracket path (no `]`) is already recorded as `URI-O04` in `uri.md`; do not create another row for it. A matching bracket followed by a non-colon byte is a different branch: host has already been allocated before the invalid-argument result, so R03 specifically checks cleanup.

The parser does not validate the contents between brackets as an IPv6 literal. Empty brackets and arbitrary bracket contents are accepted by the current branch if a closing bracket exists. Whether those inputs should be rejected is an unresolved URI-grammar policy, not a stable expected test outcome; do not infer strict IPv6 validation from this parser.

## CMA fixture requirements

For R03–R05, use a `test_cma_failure_controller` and inspect results before controller end, because end frees residual tracked blocks. The controller's `begin` clears the size limit; set `cma_set_alloc_limit` after begin. Earlier allocation requests must fit under the chosen cap while the target bracket host/port request exceeds it. Snapshot backend attempts, `allocation_slots`, and `g_cma_malloc_failure_for_test` before end. A cap failure is checked before backend dispatch, so the target failure should appear in the CMA failure record and must not increment backend allocation attempts. For R03, no cap is needed: the parser allocates bracket host, then detects invalid suffix and must release that host before returning.

For R07/R08, assert non-null result, exact zero-length text and success, then release with `cma_free`. For R09/R10, keep the query/fragment marker at the end of a deterministic input so expected normalized output is exactly clear. For size-boundary cases R11/R13/R14, provide a valid small pointer with the oversized length; source checks the size before reading the claimed span.

## Error-state interpretation

`uri_query_has_key` has two invalid-span routes that already assert false in `test_uri_query_has_key_rejects_invalid_null_spans_and_prefixes`. The wrapper returns early before `uri_set_error`, so it preserves whatever prior thread-local error existed. The accepted ledger records that as provisional `URI-P02`; R12 is a different, valid null/zero query span and expects helper not-found. R15 concerns the missing-key error accessor assertion, not another boolean-false case.

R18 is now [UDI-01 in the broader review](uri_module_review.md#diagnostic-isolation). The test verifies the existing TLS behavior via public guards with distinct thread-local observations and does not use a shared allocation hook.

## Supplemental status totals

This supplemental audit has 18 MISSING, 3 PROVISIONAL, and 1 STRENGTHEN EXISTING row. Three of the MISSING rows are lifecycle cleanup cases (R03–R05); the remaining 15 are other API behavior. The strengthen-existing row is not a new registration. Rows not listed in the accepted subset remain separately scoped; they are not added to the 50-case URI total.

The [broader URI review](uri_module_review.md) adds the subsequent parser, codec, query and diagnostic cases.
