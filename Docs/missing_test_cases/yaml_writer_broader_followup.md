# YAML writer and generic serializer broader follow-up

Static native Windows inventory only. Compared `Libft/AGENTS.md`, the YAML style guidance, `yaml.hpp`, `yaml_writer.cpp`, `yaml_serializer.cpp`, YAML FT_TEST bodies, and `yaml_document.md` plus `yaml_owner_broader_followup.md`. No builds, tests, or source changes were made. Proposed inputs are valid and bounded; failures are ordinary return-code injection or filesystem outcomes, not vulnerability reproductions.

## Independently runnable candidates

| ID | Status | Case | Evidence and bounded assertions |
|---|---|---|---|
| YWGEN-01a | MISSING | Null root through the heap string overload | Require a live initialized empty string and release it through its normal owner. |
| YWGEN-01b | MISSING | Null root through the caller string overload | Seed a nonempty initialized result. Require success and exact replacement with empty output. |
| YWGEN-02a | MISSING | Emit indentation of exactly 64 spaces. | Use a small nested chain with one scalar at indent 64. Verify the full emitted line and the trailing newline. |
| YWGEN-02b | MISSING | Emit indentation of 66 spaces. | Use a separate chain with scalar at indent 66. Require the exact full-block and remainder bytes. |
| YWGEN-03 | MISSING | Successful file write creates/replaces a file with exact serialized bytes | `yaml_write_to_file` opens with create and truncate, writes serialized bytes, closes, and checks count (`Modules/YAML/yaml_writer.cpp:130–143`). `test_yaml_write_to_file_reports_write_failure` tests only `/dev/full` (`Test/Test/test_yaml.cpp:334–344`), which is not a native Windows filesystem path. Use a unique relative test filename in the test working directory, seed it with longer prior content, write a valid scalar or short map, then read the file back and assert exact content and no stale suffix; remove the test file after closing it. |
| YWGEN-04 | MISSING | YAML writer propagates an ordinary backend `write_all` error | `yaml_write_to_backend` serializes and directly returns `sink.write_all(...)` (`Modules/YAML/yaml_writer.cpp:146–152`). Existing `test_yaml_writers_preserve_order_and_previous_output_on_failure` injects failure during serialization via CMA and checks output preservation, then covers a successful memory sink; it does not reach a sink `write_all` error (`test_yaml.cpp:361–386`). Use a minimal test sink whose `write_all` returns a selected ordinary error and assert that exact code is propagated for a valid scalar root. No partial-write or adversarial sink behavior is needed. |
| YWGEN-05 | MISSING | Generic serializer backend success reaches the sink with the populated document | `yaml_serialize_to_backend` initializes a root, invokes the callback, then calls `yaml_write_to_backend` (`Modules/YAML/yaml_serializer.cpp:26–43`). The generic serializer tests cover only string serialization/deserialization success and null callback rejection (`Test/Test/test_yaml_serializer.cpp:106–143`); the direct writer backend success assertion in `test_yaml_writers_preserve_order_and_previous_output_on_failure` does not exercise this wrapper. Use the existing valid character-population callback with `ft_memory_document_sink`; assert success and exact complete output in sink storage. |
| YWGEN-06 | MISSING | String deserialize callback error is propagated after a valid parsed string document. | Callback observes a known field and returns a chosen status. Assert exact returned status and tracked allocations released. |
| YWGEN-07 | MISSING | Null backend serialize callback. | Require invalid argument before a counting sink receives any call. |
| YWGEN-08 | MISSING | Null backend deserialize callback. | Require invalid argument before a counting source is read. |
| YWGEN-09 | MISSING | Valid backend generic deserialize succeeds. | After the underlying source initialization correction, feed a valid map from a memory source and verify the callback receives its complete root. |
| YWGEN-10 | MISSING | Valid backend generic deserialize propagates callback error. | Allow valid parse then return a chosen callback error. Require exact status and cleanup. |
| YWGEN-11 | MISSING | String generic deserialize skips callback on a parser allocation fault. | Use a valid small map, deny the exact first root allocation, and require the expected adapter status and no callback. |
| YWGEN-12 | MISSING | Backend generic deserialize skips callback on a source error. | Return a chosen upstream read error with a counting source and require the adapter's error result with no callback. |

## Holds and overlap checks

| ID | Status | Boundary | Why held |
|---|---|---|---|
| YWGEN-H01 | HOLD | Assert atomic preservation after file write failure | The writer truncates/opens the destination before `fwrite` and reports failure after close (`yaml_writer.cpp:130–143`). No source contract promises rollback. The existing `/dev/full` case is not native Windows runnable and does not justify a general preservation claim. |
| YWGEN-H02 | HOLD | Assert exact serializer quoting/escaping of arbitrary scalar strings | `write_scalar` appends scalar bytes verbatim (`yaml_writer.cpp:28–33`), while escaping/quoting requirements and supported scalar grammar are not established by this writer's implementation contract. Keep such behavior out of this bounded ordinary-path inventory. |

- `yaml_document.md` already covers writer order, output-reference preservation on serialization allocation failure, and direct memory-backend success; those behaviors are not repeated.
- `yaml_owner_broader_followup.md` already covers serialization callback failure after ownership transfer for both string and backend wrappers; those cases are not repeated.
- The existing `/dev/full` write-failure FT_TEST is recorded as source evidence, but is not native Windows runnable as written.
- Parser document source/sink lifecycle behavior is outside this YAML wrapper inventory; YWGEN-04 uses only a local test sink implementing the public interface.

**Count.** 14 ordinary writer and serializer cases. File rollback and arbitrary scalar quoting remain contract questions.
