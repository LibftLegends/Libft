# CSV I/O wrapper failure follow-up

## Scope

Static source-to-test inventory of CSV wrapper I/O in `Libft/Modules/CSV/csv.cpp`, the document backends, and `Libft/Test/Test/test_csv.cpp`. These are exact-body wrapper cases for deterministic failures and output side effects. Inputs and paths are bounded and suitable for native Windows. No tests, builds, or source changes were made.

## Independently runnable cases

| ID | Status | Behavior and bounded fixture | Exact failure stage and distinction |
|---|---|---|---|
| CSVIO-01 | MISSING | `write_to_backend` propagates a sink error: initialize a simple one-field document and an `ft_memory_document_sink` without calling `set_storage`; call the wrapper and assert `FT_ERR_INVALID_STATE`. | Wrapper serializes first, then calls `sink.write_all` once. The memory sink deterministically rejects its missing storage pointer. Current backend success test always binds storage and only checks successful bytes. Assert document remains usable after the failed output. |
| CSVIO-02 | MISSING | Fail assignment to a real memory sink's existing storage after serialization succeeds. Prepare the source CSV first. Under the CMA backend controller, seed sink storage to a short sentinel, then arm the second reallocation in the wrapper. Require `FT_ERR_NO_MEMORY` and unchanged sink bytes. | For one ordinary field longer than the storage capacity, serialization performs one local-output reallocation and the sink then reallocates its existing storage. Confirm exactly two reallocation attempts, unchanged storage identity, release of the temporary serialized output, and a valid retry. End the controller after destroying its owned storage. |
| CSVIO-03 | MISSING | `write_to_backend` stops before the sink when serialization allocation fails: prepare the document and initialized memory sink/storage (`sentinel`) first; set the CMA allocation limit to 1, write a simple field `a`, assert `FT_ERR_NO_MEMORY` and unchanged storage, then reset the limit exactly once. | `write_to_backend` initializes its local output string, calls `write_to_string`, and only invokes the sink after successful serialization (`csv.cpp:929–947`). `csv_append_escaped_field` appends the one-byte field into the empty local output; string growth requests capacity plus terminator through `cma_realloc`, and the one-byte `a` growth request is 3 bytes (minimum capacity 2 plus terminator), so cap 1 rejects it (`csv.cpp:49–56`; `cpp_class_string_methods.cpp` append/reserve). The cap targets the first serialization growth after all fixture setup. Also prove that a counting sink receives no write call, or scope the first-reallocation controller and verify the denied 3-byte growth. This is distinct from CSVL-21's parse allocation failure. |
| CSVIO-04 | MISSING | `write_to_file` reports open failure after successful serialization: initialize a one-field document, pass a bounded path beneath a deliberately absent subdirectory in the test working directory, and assert `FT_ERR_FILE_OPEN_FAILED`; document remains usable. | Null-path validation and serialization precede `file_write_all` (`csv.cpp:950–972`); the absent parent makes the native file open fail deterministically in `file_write_all` (`Modules/File/file_read_write.cpp:129–149`). No CSV FT_TEST calls `write_to_file`; CSVB-04 only specifies its successful exact-byte behavior. |
| CSVIO-05 | MISSING | `write_to_file(nullptr)` returns `FT_ERR_INVALID_POINTER` before creating/opening a file; assert existing document still returns its original field afterward. | This is the wrapper's explicit early argument check at `csv.cpp:956–957`, independent of file backend failures and the lifecycle abort rows CSVG-037/038. |
| CSVIO-06 | MISSING | Serialize into a default-constructed output string. Require initialized output and exact in-memory bytes. | Reaches the output initialization branch of the public writer. Current direct string writer tests initialize output first. |
| CSVIO-07 | MISSING | Serialize into a destroyed output string. Require successful reinitialization and exact bytes. | Same public entry point, distinct recipient lifecycle state. |
| CSVIO-08 | MISSING | Deny the first field growth in direct `write_to_string` using an initialized output prepared before arming the CMA controller. | Require exact no-memory status, empty initialized output, and later valid serialization. CSVIO-03 selects the backend wrapper's local temporary. |
| CSVIO-09 | MISSING | Deny the first field growth in `write_to_file` with a prepared nonempty temp file. | Require exact no-memory status and verify stored file bytes remain intact. Serialization precedes the call that would open the path with truncation. |
| CSVIO-10 | MISSING | Pass a null line to `csv_split_line` with an initialized, nonempty destination. | Require invalid-pointer and preserved old fields. This selects the pre-clear argument check. |
| CSVIO-11 | MISSING | Pass a null field to `csv_escape_field`. | Require a null result before length measurement or allocation. |

## Exclusions and overlap review

- CSVL-22/23 already cover source `read_all` failure from uninitialized and initialized CSV receivers, including the receiver-state result. No duplicate source-read-failure row is added here. The successful source path is already exercised by `test_csv_document_reads_from_backend`.
- CSVL-24/25 and CSVL-29/30 cover missing-file and null-path initialization failures. These rows concern the opposite direction: CSV output wrappers.
- CSVG-033–038 are invalid receiver-state abort guards for serialization/output methods, not failures from a valid document and valid receiver state.
- CSVB-04 describes successful `write_to_file` bytes; CSVIO-04 and CSVIO-05 specify independent failure stages. The existing successful memory sink test asserts serialized content, so CSVIO-01/02/03 cover sink/serialization failure contracts only.
- A counting sink can be a small test subclass with no owned resources. Do not use HTTP sinks or depend on external processes. Any CMA-limit test must set/reset the global cap around only the wrapper call.

**Count.** Eleven cases, including two output lifecycle cases and nine ordinary cases.
