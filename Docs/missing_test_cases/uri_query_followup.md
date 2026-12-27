# URI query follow-up inventory

[Verified URI results and case index](uri_implementation_batch.md) cover all 93 accepted cases. The review below records the original findings.

## Scope and result

Reviewed `uri_query_get_value`, `uri_query_has_key`, their shared `uri_query_find_value` helper, the URI README, and every direct `FT_TEST` body calling either public helper. Existing inventory rows in `uri.md` and `uri_remaining.md` were checked against the exact assertions in those bodies.

Earlier gaps include invalid and oversized get spans (`URI-O18`–`URI-O21`), malformed matched get value (`URI-O22`), empty get value and empty-query miss (`URI-R16`–`URI-R17`), and has-key null/zero and size-boundary spans (`URI-R12`–`URI-R14`). Do not count those again here.

## Existing evidence checked

| Direct body | Exact fixture/operation | Assertions relevant to coverage |
|---|---|---|
| `test_uri_query_get_value_decodes_value` | `name=Ada%20Lovelace&empty=&count=1`, get `name`; then `flag&name=ada`, get `flag`; then `name=ada`, get `missing` | Decoded value is `Ada Lovelace`; flag-without-equals returns allocated empty text; nonempty-query miss returns null and `FT_ERR_NOT_FOUND`. It does not retrieve the explicit `empty=` pair. |
| `test_uri_query_has_key_accepts_empty_and_encoded_values` | `empty=&name=Ada%20Lovelace` | Existing empty and encoded values are accepted; missing key returns false. The missing-key error accessor is not asserted (`URI-R15` already tracks this strengthening). |
| `test_uri_query_has_key_rejects_invalid_null_spans_and_prefixes` | `alpha=1&alphabet=2&name=Ada+Lovelace`; `bad=%ZZ` | Prefix is rejected; null/nonzero query and key spans return false; malformed matching value returns false. Invalid-span error state is intentionally unresolved (`URI-P02`). |
| `test_uri_query_has_key_matches_encoded_keys_and_duplicate_first_value` | `a%20b=first&a%20b=second`; `flag&&tail=value`; empty query | Encoded key matches, flag before an empty pair matches, and an empty non-null query misses. This asserts only has-key behavior for duplicates, not which value get-value returns. |
| `test_uri_query_lookup_requires_no_allocations_for_keys` | `unmatched=first&a%00b=%2f&last=value`; `a\0b`; then allocation-limited get of `last`; `a%ZZ=skip&name=%ZZ&name=valid`; all-null zero spans | Encoded NUL key lookup succeeds without allocation; get allocation failure returns null with `FT_ERR_NO_MEMORY`; malformed first matching `name` value makes has-key false with `FT_ERR_INVALID_ARGUMENT`; all-null zero spans match and leave success. This malformed-value assertion is for has-key, not get-value. |

## Independent query outcomes

| ID | Single call or input | Required observation |
|---|---|---|
| UQF-01 | Get key `"first name"` from `"first%20name=Ada"`. | Return allocated `"Ada"` and success. An encoded-key match is already asserted through has-key. |
| UQF-02 | Get key `"name"` from `"name=Ada+Lovelace"`. | Preserve the literal plus in the allocated value and report success. The existing has-key fixture contains a plus without retrieving that value. |
| UQF-03 | Get key `"range"` from `"range=start=end"`. | Return `"start=end"` and success. Only the first equals sign splits the pair. |
| UQF-04 | Get a nonempty key from a null query of size zero. | Return null and `FT_ERR_NOT_FOUND`. URI-R17 retains a nonnull empty query; URI-R12 owns the null-span has-key result. |
| UQF-05 | Check whether `"tail"` is present in `"flag&&tail=value"`. | Return true with success. The existing body uses the same query but matches before the empty pair. |
| UQF-06 | Check a matching value containing one valid complete escape followed by an incomplete escape. | Return false with `FT_ERR_INVALID_ARGUMENT`. The current direct test rejects a malformed first escape and does not advance through a previous one. |
| UQF-07 | Get key `"mode"` from `"Mode=fast"`. | Return null and `FT_ERR_NOT_FOUND`. Character matching is case-sensitive. |

**Seven new ordinary registrations.** The earlier query-body fixture needs one stronger assertion set for exact allocation failure and no-allocation lookup. See [the checkpoint sheet](uri_allocation_checkpoints.md). URI-R15 remains its previously counted distinct missing-key assertion.

## Unresolved policy notes (not counted)

| Item | Evidence and reason it remains unresolved |
|---|---|
| `uri_query_has_key` invalid-span error state | Its direct early guard returns false without calling `uri_set_error`; the body supplies no assertion for the prior error value. `URI-P02` records this, and the README does not define whether the accessor must change. |
| Empty query key semantics | Shared matching logic can compare a zero-length key with an empty pair key, but the README does not define whether empty keys are supported. `URI-R19` already records the question as provisional. |
| Duplicate get-value selection | The helper stops at the first matching pair, but direct duplicate coverage is only through `uri_query_has_key`, whose boolean result cannot reveal the selected value. README wording does not specify duplicate selection; `URI-P03` keeps this grammar behavior out of the stable missing count. |
