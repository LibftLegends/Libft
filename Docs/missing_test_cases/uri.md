# URI missing-test ledger

[Verified URI results and case index](uri_implementation_batch.md) cover all 93 accepted cases. The review below records the original findings.

## Scope and evidence

This ledger compares the public declarations in `Libft/Modules/URI/uri.hpp`, implementation files in `Libft/Modules/URI/`, and actual test assertions across `Libft/Test/`. The public surface has 10 functions: component reset/destroy; parse; normalize; percent encode/decode; query value/has-key; and error/error-string accessors. The tests contain 11 URI-focused `FT_TEST` bodies in six files. Searching the full test source tree for URI API calls found no further URI tests under another prefix. Efficiency benchmark calls are not test assertions.

`Libft/AGENTS.md` has no URI-specific rules. `uri_components` is a C aggregate, not a lifecycle class. `README.md` documents that `uri_components_reset` only nulls pointers without freeing them, `uri_components_destroy` frees then resets, and returned string/byte buffers are released with `cma_free`.

One row is one independently assertable method/state/input/failure-site scenario. Existing grouped IDs are lineage and are not added on top of atomic rows. `MISSING` means a supported, implementation-defined result has no equivalent assertion in the reviewed test bodies; it does not assert a production defect. No source/tests/builds were changed and no tests were run.

## Disjoint count

| Scope | MISSING | PROVISIONAL | COVERED references | DRAFTED | Total rows |
|---|---:|---:|---:|---:|---:|
| Lifecycle/resource state | 9 | 1 | 0 | 0 | 10 |
| Other API behavior | 23 | 2 | 11 | 0 | 36 |
| **Total** | **32** | **3** | **11** | **0** | **46** |

Stable MISSING ID list: `URI-L01`–`URI-L09` and `URI-O01`–`URI-O23`.

## Lifecycle and resource state

| ID | Status | Method/state/site | Independent assertion | Existing body / source evidence |
|---|---|---|---|---|
| URI-L01 | MISSING | `uri_components_reset` / populated component fields | Seed all seven fields with non-owned sentinel strings; assert reset sets each field to null without freeing the sentinels. | No direct reset call found in `Libft/Test`; README explicitly distinguishes reset from destroy. |
| URI-L02 | MISSING | `uri_components_destroy` / populated successful parse | Parse a URI populating all seven fields, destroy it, assert every field is null and assert the live CMA allocation baseline is restored before stopping the test controller. Do not mix repeated destroy into this row. | `test_uri_parse_absolute_uri` and `test_uri_parse_relative_reference` call destroy but do not assert post-destroy fields. `uri_components_destroy.cpp` frees each field then resets. |
| URI-L03 | MISSING | `uri_parse` / scheme allocation site | Make only the scheme component allocation exceed the configured CMA maximum; assert `FT_ERR_NO_MEMORY`, all fields null/destroyable, zero live tracked allocations before controller end, and a successful retry after clearing the limit. | `uri_parse.cpp` allocates scheme first; no URI parse test injects allocation failure. |
| URI-L04 | MISSING | `uri_parse` / userinfo allocation site | Allow earlier scheme allocation, fail the userinfo allocation; assert no-memory, all fields null, zero live tracked allocations before controller end, and retry. | `uri_parse_authority` allocates userinfo and caller cleans authority failure; no current body covers it. |
| URI-L05 | MISSING | `uri_parse` / conventional host allocation site | Allow scheme/userinfo, fail host; assert no-memory, all fields null, zero live tracked allocations before controller end, and retry. | `uri_parse_authority` conventional host assignment path; no current body covers failure. |
| URI-L06 | MISSING | `uri_parse` / conventional port allocation site | Allow scheme/userinfo/host, fail port; assert no-memory, all fields null, zero live tracked allocations before controller end, and retry. | `uri_parse_authority` has separate conventional port assignment after host; no current body covers it. |
| URI-L07 | MISSING | `uri_parse` / path allocation site | Allow authority components, fail path; assert no-memory, all fields null, zero live tracked allocations before controller end, and retry. | `uri_parse_tail` assigns path after authority; no current body covers it. |
| URI-L08 | MISSING | `uri_parse` / query allocation site | Allow earlier components/path, fail query; assert no-memory, all fields null, zero live tracked allocations before controller end, and retry. | `uri_parse_tail` assigns query after path; no current body covers it. |
| URI-L09 | MISSING | `uri_parse` / fragment allocation site | Allow earlier components/path/query, fail fragment; assert no-memory, all fields null, zero live tracked allocations before controller end, and retry. | `uri_parse_tail` assigns fragment after query; no current body covers it. |

### Deterministic parse allocation setup

`cma_set_alloc_limit` is a maximum requested allocation size, not a fail-the-Nth-allocation hook. The test-only `test_cma_failure_controller` can nevertheless track actual live blocks at the same time: its `begin` installs CMA backend hooks and sets the size limit to zero; `cma_malloc_uninstrumented` checks a cap set afterward before backend dispatch. Successful earlier allocations are tracked in `allocation_slots`; a cap-blocked target request is not counted by the backend attempt counter, but its exact size/phase is recorded in `g_cma_malloc_failure_for_test` under `LIBFT_TEST_BUILD`.

Parser fields allocate sequentially as scheme, userinfo, host, port, path, query, fragment when present. For each target row choose component lengths so earlier allocation requests (`component length + 1`) are at or below the cap and the target site's request is above it. Before controller end, snapshot backend attempts, live slots, and the failure record. Check the target size and `allocation limit` phase, expected successful earlier backend attempt count, and zero remaining live slots. Do not rely on controller end as proof: it frees all remaining slots. `URI-L03` has zero earlier successful allocations; `URI-L04`–`URI-L09` have one through six earlier successful allocations, respectively, and each must unwind back to the baseline. Restore the cap to zero before retrying.

For `URI-L02`, perform parsing and destroy while the backend controller is active, then assert `allocation_slots` returns to the pre-parse baseline before ending the controller. Null component fields alone do not prove the strings were freed. For `URI-O05`, parsing requests must pass while the final assembled output request is over the cap; capture the same counters/failure record before ending the controller.

## Other API behavior

| ID | Status | API/method | Independent assertion | Existing body / implementation evidence |
|---|---|---|---|---|
| URI-O01 | MISSING | `uri_parse` / null components | Null output components returns `FT_ERR_INVALID_ARGUMENT` and updates `uri_get_error()` to that code. | No invalid-input parse body found; `uri_parse.cpp` combines null components with invalid null input in this explicit guard. |
| URI-O02 | MISSING | `uri_parse` / null input with nonzero span | Returns `FT_ERR_INVALID_ARGUMENT` and updates the URI error accessor. | Existing parse tests use non-null, NUL-terminated inputs with `ft_strlen_size_t`. |
| URI-O03 | MISSING | `uri_parse` / input size boundary | `input_size >= FT_SYSTEM_SIZE_MAX` returns `FT_ERR_OUT_OF_RANGE` before dereferencing or allocating. Use a valid small pointer with the oversized length because the check precedes reads. | Explicit size guard in `uri_parse.cpp`; no boundary body found. |
| URI-O04 | MISSING | `uri_parse` / malformed bracketed authority | An unmatched `[` in authority returns `FT_ERR_INVALID_ARGUMENT`, releases any previously allocated userinfo and leaves all fields reset. | `uri_parse_authority` returns invalid-argument for missing `]`; `uri_parse` cleans authority errors. Existing parse tests use valid authorities only. |
| URI-O05 | MISSING | `uri_normalize` / final output allocation failure | With failure controller active, set the size cap after begin so parsing requests pass and assembled output request fails. Assert null result, `FT_ERR_NO_MEMORY`, backend attempts equal the successful parser-component allocation count, zero live slots before controller end, and exact `g_cma_malloc_failure_for_test` request size/`allocation limit` phase. The over-cap output request must not increment backend attempts. | `uri_normalize.cpp` builds output after parsing/normalization, destroys components, then sets no-memory on output failure. Existing normalize tests only succeed. |
| URI-O06 | MISSING | `uri_percent_encode_component` / `keep_slash == FT_TRUE` | Slash bytes are preserved while other reserved bytes remain percent-encoded. | `test_uri_percent_encode_component_encodes_reserved_bytes` tests only `FT_FALSE` and expects slash encoded. README explicitly describes the keep-slash option. |
| URI-O07 | MISSING | `uri_percent_encode_component` / null nonempty input | Returns null and sets `FT_ERR_INVALID_ARGUMENT`. | Explicit guard in `uri_percent_encode_component.cpp`; current body is a successful non-null input only. |
| URI-O08 | MISSING | `uri_percent_encode_component` / multiplication boundary | `input_size > (FT_SYSTEM_SIZE_MAX - 1) / 3` returns null and sets `FT_ERR_OUT_OF_RANGE` before reading input. | Explicit overflow guard; no boundary body found. |
| URI-O09 | MISSING | `uri_percent_encode_component` / allocation failure | A CMA maximum below the encoded output request yields null and `FT_ERR_NO_MEMORY`; restore the cap. | One direct `cma_malloc` site; existing encoder body covers only success. |
| URI-O10 | MISSING | `uri_percent_decode_component` / trailing `%` | Rejects an incomplete escape with null result, `FT_ERR_INVALID_ARGUMENT`, and `output_size == 0`. | Existing decode body tests valid escapes only. Decoder sets output size to zero on entry; malformed path frees its temporary buffer. |
| URI-O11 | MISSING | `uri_percent_decode_component` / `%` plus one hex digit | Rejects the truncated three-byte escape with the same error/output-size result. | Same decode guard; no body covers this input shape. |
| URI-O12 | MISSING | `uri_percent_decode_component` / invalid first hex digit | A complete-width escape with invalid high nibble is rejected, error is invalid-argument, output size remains zero. | `uri_read_percent_byte` checks high nibble; no direct decoder body covers malformed input. |
| URI-O13 | MISSING | `uri_percent_decode_component` / invalid second hex digit | A complete-width escape with valid high and invalid low nibble is rejected, error is invalid-argument, output size remains zero. | `uri_read_percent_byte` checks low nibble; no direct decoder body covers it. |
| URI-O14 | MISSING | `uri_percent_decode_component` / embedded NUL byte | `%00` returns a non-null byte buffer with `output_size == 1` and byte zero; assert by length/byte, not C-string comparison. | Existing decoder body checks ordinary escaped bytes and size four, not embedded NUL. |
| URI-O15 | MISSING | `uri_percent_decode_component` / null nonempty input | Returns null, sets invalid-argument, and leaves output size zero. | Explicit guard after output-size reset; no direct error body. |
| URI-O16 | MISSING | `uri_percent_decode_component` / size boundary | `input_size >= FT_SYSTEM_SIZE_MAX` returns null with out-of-range and output size zero before allocation. | Explicit guard; no body covers it. |
| URI-O17 | MISSING | `uri_percent_decode_component` / allocation failure | A CMA cap below `input_size + 1` returns null, sets no-memory, and leaves output size zero. | Single allocation site in decoder; direct decoder test only covers success. |
| URI-O18 | MISSING | `uri_query_get_value` / null query with nonzero span | Returns null and sets invalid-argument through `uri_query_find_value`. | Query-has-key has null-span false assertions, but none call `uri_query_get_value` with this invalid span. |
| URI-O19 | MISSING | `uri_query_get_value` / null key with nonzero span | Returns null and sets invalid-argument. | Same helper guard, distinct null key setup; no direct query-get body covers it. |
| URI-O20 | MISSING | `uri_query_get_value` / query-size boundary | Query size at/above `FT_SYSTEM_SIZE_MAX` returns null and sets out-of-range. | Explicit helper boundary; no existing body covers it. |
| URI-O21 | MISSING | `uri_query_get_value` / key-size boundary | Key size at/above `FT_SYSTEM_SIZE_MAX` returns null and sets out-of-range. | Distinct explicit helper boundary; no existing body covers it. |
| URI-O22 | MISSING | `uri_query_get_value` / malformed matched value | A matching key whose value has an invalid percent escape returns null and propagates invalid-argument from the decoder. | Existing `uri_query_has_key` body checks malformed matching value but does not call `uri_query_get_value`; existing query-get body checks success and not-found only. |
| URI-O23 | MISSING | `uri_get_error_str` | After setting a known URI error, direct accessor text matches `ft_strerror` for that code and is readable/non-null. | No `uri_get_error_str` call found in any test body; README promises readable text. |

## COVERED reference rows

| ID | Limited covered claim | Actual FT_TEST body evidence |
|---|---|---|
| URI-C01 | Absolute URI parse fills scheme, userinfo, host, port, path, query and fragment. | `test_uri_parse_absolute_uri`. |
| URI-C02 | Relative reference fills path/query and leaves scheme/host null. | `test_uri_parse_relative_reference`. |
| URI-C03 | Normalize lowercases scheme/host, removes dot segments, and normalizes unreserved percent escapes. | `test_uri_normalize_lowercases_and_removes_dot_segments`. |
| URI-C04 | Path-storage reuse succeeds under a size cap that still permits the result. | `test_uri_normalize_reuses_path_storage`. This does not cover final output allocation failure. |
| URI-C05 | Reserved-byte percent encoding with slash preservation disabled. | `test_uri_percent_encode_component_encodes_reserved_bytes`. |
| URI-C06 | Ordinary percent decode returns expected bytes and output size. | `test_uri_percent_decode_component_decodes_escaped_bytes`. |
| URI-C07 | Query value decoding, flag-without-equals as empty value, missing key and not-found error. | `test_uri_query_get_value_decodes_value`. |
| URI-C08 | `uri_query_has_key` accepts empty/encoded values and rejects a missing key. | `test_uri_query_has_key_accepts_empty_and_encoded_values`. |
| URI-C09 | Query-has-key rejects null spans, prefixes and a malformed value; encoded key and duplicate/first-match behavior are asserted. | `test_uri_query_has_key_rejects_invalid_null_spans_and_prefixes`; `test_uri_query_has_key_matches_encoded_keys_and_duplicate_first_value`. |
| URI-C10 | Query key lookup needs no allocation; query-get allocation failure propagates no-memory; malformed matching value sets invalid-argument; later valid query resets error to success. | `test_uri_query_lookup_requires_no_allocations_for_keys` asserts all of these. In particular `uri_query_get_value("last")` is directly called under `cma_set_alloc_limit(3U)` and its null result/error are checked, so do not add another query-get allocation-failure row. |
| URI-C11 | Query-has-key accepts all-null zero-length spans as an empty key/query match and sets success. | `test_uri_query_lookup_requires_no_allocations_for_keys`. |

## PROVISIONAL / source-only review notes

| ID | Candidate or observation | Why excluded from stable missing count |
|---|---|---|
| URI-P01 | Lifecycle/resource-state concern: reparse already-populated `uri_components` may lose the old allocated pointers because `uri_parse` calls non-freeing reset first. | `README.md` explicitly says reset does not free, but does not state whether parse requires an empty/destroyed output. This is the one source-only ownership concern, counted once; no reproducer or test assertion is provided. |
| URI-P02 | `uri_query_has_key` returns false immediately for invalid null/nonzero spans without updating `uri_get_error`; prior thread-local error may remain stale. | This differs from helper errors, which call `uri_set_error`, but README does not define last-error behavior for this boolean early guard. No expected error state is assumed. |
| URI-P03 | URI grammar edge cases such as embedded NUL/control bytes, empty authority/port, malformed percent escapes in parser components, and duplicate query values. | The README does not define complete RFC conformance or all acceptance rules. Keep these out of stable MISSING until API policy is explicit; duplicate/first-value behaviors already asserted by query-has-key bodies are not duplicated. |

## Historical grouped-ID lineage and corrections

| Earlier grouped row | Atomic disposition here |
|---|---|
| `FS-L-12` (`uri_components_reset/destroy` after parse) | `URI-L01` and `URI-L02` replace it. The earlier COVERED status overstates the bodies: they invoke destroy but do not assert reset fields; no test directly calls reset. |
| `FS-L-13` (parse partial allocation unwind) | `URI-L03`–`URI-L09` replace it as seven independently reachable component-allocation sites. In the atomic review, old row 18 maps to `URI-L03`; aggregate provisional row 19 expands to `URI-L04`–`URI-L09`. Do not count the grouped parent or old rows in addition. |
| `FS-O-15` (query-has-key invalid spans/duplicates) | `URI-C09` and `URI-C11` record existing body coverage; no new query-has-key gap is added for these assertions. |
| `FS-O-16` (normalization/storage reuse) | `URI-C03` and `URI-C04` cover the asserted success behaviors. Final output allocation failure is a distinct `URI-O05`. |
| `FS-O-17` (malformed decode/output size and `%00`) | `URI-O10`–`URI-O14` split the independent malformed shapes and embedded-NUL behavior. Correct the earlier expectation: `uri_percent_decode_component` sets non-null `output_size` to zero immediately on entry, including invalid input/allocation failure; it does not preserve the caller's prior sentinel value. |
| `FS-O-18` (normalize allocation error) | `URI-O05` resolves the old provisional seam. Use a URI where final assembled output request is larger than each temporary component request; CMA max-size limit then lets parsing succeed and fails the final normalized allocation. |

## Error-injection and fixture constraints

- `cma_set_alloc_limit` limits maximum request size, not allocation count. Every use must restore the limit to zero on all normal assertion paths.
- Parse component failures should have individually sized components so the targeted field is the first request above the cap. The controller and cap coexist, but the controller's nth-failure counter does not see the over-cap request because the cap check occurs first; inspect `g_cma_malloc_failure_for_test` for the targeted request/phase and use backend slots for live-allocation evidence.
- Normalize output failure should distinguish the assembled output allocation from parse component allocations. Select a URI whose final output byte count exceeds every individual parsed component request; set the cap between those maxima and the final allocation request.
- Encode, decode and direct query-get allocation cases use one result allocation site each. Query-get allocation failure is already explicitly covered by `test_uri_query_lookup_requires_no_allocations_for_keys`; direct percent encoder/decoder allocation failure is not.
- For malformed decode rows, assert `output_size == 0`, not unchanged. The decoder writes zero before validating input and frees its temporary allocation on malformed escape.
- `uri_components_reset` tests must use non-owned sentinels or preserve/free original allocations separately: the documented operation nulls pointers but deliberately does not free them.

## Remaining limits

- The ledger only treats return/error behavior explicitly present in source and the simple README contract as stable; URI-standard conformance not documented by this module stays provisional.
- The source-only reparse ownership concern needs an API decision before converting it into a regression expectation.
- `uri_get_error_str` expected text can be compared against `ft_strerror` for a known module-set code; no direct test currently checks the accessor.
- Outside the accepted intake, the parser's bracketed-authority branch has distinct paths for bracketed host without a port, bracketed host plus port, missing closing bracket, and a non-colon byte after the closing bracket. Existing absolute URI coverage exercises only conventional `host:port`; these branch-specific assertions remain a later scope review because URI README does not describe bracketed-host grammar or error policy.

The [broader URI review](uri_module_review.md) reconciles this original 32-case inventory with the supplemental cases. Use the [exact allocation checkpoints](uri_allocation_checkpoints.md) for the updated one-shot allocator fixtures.
