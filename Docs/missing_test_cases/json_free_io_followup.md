# Free JSON reader and writer follow-up

## Scope and evidence

Static Windows-source audit of `Modules/JSon/json_reader.cpp`, `json_writer.cpp`, and `json_parsing.cpp`, plus the exact registered `FT_TEST` bodies in `Test/Test/test_json_reader.cpp` and `test_json_writer.cpp`. This ledger covers only the free tree reader/writer entry points. Document wrappers, generic serializers, streaming APIs, schema, and tree CRUD/ownership contracts are handled by their separate audits.

The registered free-reader tests cover null input; selected quote, colon, closing-brace, fractional and exponent errors; basic success; escaped strings including a surrogate pair; missing file; long-span file/string parity with number and boolean values; raw controls; a broad CMA allocation-limit failure followed by retry; and a constructor cleanup check. Free-writer coverage checks initial and output allocation failure, exact one-item formatting, large-number and empty-group formatting, backend/string parity, partial file writes, and zero-progress failure. The separate stream reader/writer tests are not evidence for the free functions.

The historical `PAR-11` and `PAR-12` grammar/escape items are covered by those focused bodies. `PAR-13` combines free and stream sources; its long free file/string parity and missing-file portions are covered, while free backend I/O is separately described by `json_document_io_followup.md`. `PAR-14` is stream/serializer scoped and is excluded here. The broad `PAR-17` parser-allocation sweep and `PAR-18/19` boundary/truncation matrices are not turned into speculative cases: they include unbounded or malformed-input inventories outside this bounded ordinary I/O pass. Existing allocation-limit recovery is recorded as covered only for its actual tested input and assertions, not as an exhaustive sweep.

## Independently runnable cases

| ID | Case | Bounded setup and assertion | Current disposition |
|---|---|---|---|
| JFIO-01 | Empty free-writer output | Call `json_write_to_string_with_length` with a null group head; require non-null output, exact bytes `"{\n}\n"`, reported length 4, then release with `cma_free`. | MISSING. Current writer emits this empty object, but registered free-writer tests only cover populated groups (including one empty group), not an empty root. This is a useful exact output/length contract and needs no invalid input. |

## Aliases and holds

- **Covered alias:** reader escape decoding and raw-control rejection are already in `test_json_read_from_string_decodes_escaped_strings` and `test_json_reader_rejects_raw_controls_and_recovers_after_allocation_failure`; do not add another escape-only test here.
- **Covered alias:** exact populated output and backend byte parity are asserted by `test_json_write_to_string_success_resets_errno`, `test_json_write_to_string_preserves_group_and_item_format`, and `test_json_write_to_file_matches_string_and_checks_write_progress`; no duplicate ordinary populated writer case is proposed.
- **Hold:** do not assert valid JSON escaping from the free writer for quote, backslash, control characters, or arbitrary string contents. The current writer copies key/value bytes between quotes without JSON escaping, so an expected legal round trip would be a behavior/source fix, not a verified test gap with an established passing oracle.
- **Hold:** `json_read_from_string("{}")` returns a null group head while setting its private reader status to success. The free API exposes no status getter, so a standalone caller cannot distinguish valid empty root from parse failure using the return value; document wrapper empty-root cases are tracked separately. Do not write a free-reader test that calls null a success or failure without a public observable oracle.
- **Hold:** do not duplicate `JDI-01` for the free backend reader. It already specifies the one-group successful free-backend path and notes the source/output initialization requirement. A backend implementation repair is prerequisite to a runnable success case.
- **Count:** one verified independently runnable missing case (JFIO-01). Existing reader/parser allocation and ordinary error coverage is described above; no exhaustive allocation sweep or malformed-boundary matrix is counted.
