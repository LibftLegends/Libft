# XML wrapper and file/backend I/O follow-up inventory

Static native Windows inventory only. Compared `Libft/Modules/XML/xml_document.hpp/.cpp`, `Libft/Modules/Parser/document_backend.hpp` and relevant backend implementations, `Libft/Test/Test/test_xml.cpp`, `test_xml_document.cpp`, `test_xml_serializer.cpp`, and existing XML ledgers. FT_TEST bodies were inspected; no builds, source changes, or test changes were made. Parser allocation internals, direct parser allocations, and lock lifecycle are outside this note.

## Independently runnable candidates

| ID | Status | Case | Evidence and bounded assertions |
|---|---|---|---|
| XMLIO-01 | MISSING | `load_from_backend` success with a memory source | `xml_document::load_from_backend` initializes a temporary string, calls `source.read_all`, then parses it (`Modules/XML/xml_document.cpp:1203–1221`). No XML FT_TEST calls this API. Initialize an `ft_memory_document_source`, set a counted valid XML buffer, load it into an initialized document, and assert the resulting root name/text. This verifies the wrapper forwards successful backend data into the parser. |
| XMLIO-02 | MISSING | `load_from_backend` source read failure preserves the current root | Same wrapper returns immediately on `read_all` error before calling `load_from_string` (`xml_document.cpp:1210–1218`). A valid initialized `ft_memory_document_source` with null data and nonzero length takes its checked `FT_ERR_INVALID_ARGUMENT` path (`Modules/Parser/parser_document_backend.cpp`, `ft_memory_document_source::read_all`). Load a known root first; then assert the error and that `get_root()` still returns the current root with its original payload. This keeps the failure at the source boundary and avoids parser allocations. |
| XMLIO-03 | MISSING | `load_from_file` open failure preserves the current root | `read_file_content` returns when `fopen` fails, before `load_from_string` can replace the root (`xml_document.cpp:1136–1147`, `1183–1200`). Existing file coverage checks null path, successful long-file input, and empty-file parse failure (`test_xml_document.cpp:204–246`), but not a missing path. Use a uniquely named absent path in the test working directory; assert a non-success status and the original root/payload remain. Avoid asserting a platform-specific mapped errno code. |
| XMLIO-04 | MISSING | `load_from_file` wrapper-buffer allocation failure preserves the current root | `read_file_content` allocates its file buffer with `cma_malloc(size + 1)` and returns `FT_ERR_NO_MEMORY` before parsing when that allocation fails (`xml_document.cpp:1155–1160`). Existing allocation coverage is for `load_from_string`, not this file wrapper allocation (`test_xml_document.cpp:96–106`). Use a small valid temporary file and the allocator fail limit to fail the first wrapper allocation; assert `FT_ERR_NO_MEMORY` and the existing root remains. This is a bounded ordinary allocation-failure case, not a parser allocation sweep. |
| XMLIO-05 | MISSING | `write_to_backend` sink rejection is returned and recorded | `write_to_backend` serializes first, then forwards to `sink.write_all` and records its status (`xml_document.cpp:1377–1385`). The existing writer test verifies success and serialization-allocation failure only (`test_xml_document.cpp:147–202`). An initialized `ft_memory_document_sink` with no storage returns `FT_ERR_INVALID_STATE` (`Modules/Parser/parser_document_backend.cpp`, `ft_memory_document_sink::write_all`). Assert the returned status and document diagnostic. |

## Verified overlap

- Successful `load_from_file`, malformed/empty-file root preservation, and null-path rejection are covered in `test_xml_document_loads_long_file_spans_and_rejects_invalid_input` (`test_xml_document.cpp:204–246`).
- Successful `write_to_file`, successful `write_to_backend`, direct `write_to_string(ft_string&)`, and buffer-growth failure atomicity are covered in `test_xml_document_writers_preserve_bytes_and_fail_atomically_on_buffer_growth` (`test_xml_document.cpp:147–202`). The large writer's backend allocation failure is serialization failure before sink invocation, so it does not cover sink rejection.
- `write_to_file` open/write failure coverage exists in `test_xml_document_write_to_file_failures` (`test_xml_document.cpp:64–77`), but `/dev/full` is Linux-only. No additional cross-platform injected filesystem failure is proposed here.

## Holds

| ID | Status | Boundary | Why held |
|---|---|---|---|
| XMLIO-H01 | HOLD | Deterministically force partial native `fwrite`/`fclose` failure in `write_to_file` on Windows | The implementation maps native stream errors (`xml_document.cpp:1348–1373`), and the existing `/dev/full` check is Linux-only. No portable, ordinary failure injection hook is exposed by this API. The [native I/O follow-up](xml_output_and_native_io_cases.md) specifies scoped test-build stages for ordinary write and close failures, using a regular temporary file. |

**Count.** Five missing wrapper/I/O cases and one held platform boundary.
