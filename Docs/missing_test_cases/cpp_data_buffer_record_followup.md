# DataBuffer record dispatch and rollback follow-up

Scope includes `CPP_class` `DataBuffer` record serialization, typed reads, operators and proxies. Record fixtures use small ordinary values and inspect cursor and output before retrying.

## Existing registrations and fixture details

| ID | One independent case and expected assertions |
|---|---|
| DB-R02 (DBRF-01) | Custom `std::ostream` insertion succeeds. Serialize a small custom value and check its exact length-prefixed text. |
| DB-R04 (DBRF-02) | With exceptions enabled by the writer, the custom insertion sets `std::ios::failbit`. Assert `FT_ERR_IO`, unchanged preceding record, and successful retry. |
| DB-R05 (DBRF-03) | Custom insertion throws `std::runtime_error`. Assert one invocation, `FT_ERR_INTERNAL`, unchanged preceding record, and successful retry. |
| DB-R14 (DBRF-04) | Read a small record with no integer digits as `int32_t`. Assert `FT_ERR_INVALID_ARGUMENT`, unchanged sentinel and cursor, and successful reread as `ft_string`. |

## Two accepted registrations

| ID | Exact checkpoint and outcome |
|---|---|
| DB-R16 (DBN-X09) | Write a short nonempty custom record before injection. Fail the second subsequent ordinary allocation during a generic read. The first allocation comes from staged record-string assignment. The next comes from the nested string buffer copying that staged string during `ft_istringstream::initialize`. Verify two reallocations with null inputs that delegate to ordinary allocations, the staged string is freed before controller cleanup, the extractor was never invoked, and the proxy and owner both report `FT_ERR_NO_MEMORY` with unchanged caller output and cursor. Clear the fault and retry the same record. |
| DB-R17 (DBN-X08, DBRF-H01) | Use a valid small record and a test extractor that reports `FT_ERR_INVALID_ARGUMENT` through the test-visible `input.set_error()` and leaves the output argument untouched. Assert exactly one extractor call, error propagation through the owner and proxy, and the cursor restored. The current generic read discards the nested result. |

General rollback for a custom extractor that already mutated the caller's object needs an explicit contract. DB-R18 also remains open. The `ft_string` branch uses move assignment, so a failed initialized-destination publication requires a preserving commit path and a targeted seam for that path.

## Dispatch and diagnostics notes

The current write template serializes before appending, so both exception mapping cases can assert preservation of the prior record without an allocation hook. Integer reads dispatch separately for `int32_t`; exact syntax failure should check `get_operation_error()` immediately after the failed proxy result if diagnostic state is asserted, because later buffer operations replace that diagnostic. The generic `ft_string` route and custom stream route use temporary `ft_string` and `ft_istringstream` objects; fixture cleanup should occur outside any signal-jump helper. Proxy chaining already has a separately proposed first-error propagation case and is not included in the four additions above.

No source or test files were changed, and no builds or tests were run.
