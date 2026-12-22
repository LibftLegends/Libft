# YAML reader allocation and I/O checks

The [reader](../../Modules/YAML/yaml_reader.cpp) and [line helpers](../../Modules/YAML/yaml_reader_utils.cpp) use counted spans. The [registered YAML reader bodies](../../Test/Test/test_yaml_reader.cpp) include two fixture names that claim a later failure than their setup reaches. An allocation cap of 32 denies the root object before its scalar storage is requested. Opening an empty file reaches zero-byte EOF, not a negative read. Keep these observed outcomes in the suite and add the exact later stages below.

| ID | Independent test |
|---|---|
| YRP-01 | Parse a valid root scalar after allowing its node allocation, then deny its scalar buffer growth. Require null and no retained root storage. |
| YRP-02 | Parse a valid one-entry map and deny the key buffer growth after map construction. Check exact request and root cleanup. |
| YRP-03 | Parse a valid two-child input and deny only the second child object's allocation. Require cleanup of the first linked child and parent. |
| YRP-04 | Allow a nested scalar node to be constructed, then fail its nonempty text assignment. Require complete cleanup, including earlier siblings. |
| YRP-05 | Deny the key-order buffer request during parser map insertion after the child has been parsed and the temporary insertion key prepared. Require cleanup of the detached child and all earlier tree state. |
| YRP-06 | Deny actual map storage growth during parser map insertion after the child and key-order entry were prepared. Use a valid small map. Require release of the untransferred child and earlier tree state. |
| YRP-07 | Parse nine small list entries and deny the list vector growth after the ninth child is built. Require free of both the detached ninth child and the earlier list contents. |
| YRP-08 | With valid nonempty text, deny only the heap object creation in `yaml_substr` and require null. |
| YRP-09 | Permit the substring result object allocation and deny its selected nonempty buffer assignment. Require null and object cleanup. |
| YRP-10 | Split two ordinary lines and deny the second line's string allocation. Verify exact error, first appended line remains available, and no dangling partially appended line. |
| YRP-11 | Split nine empty lines and deny the destination vector growth. Require allocation error and the earlier eight appended lines still accessible. |
| YRP-12 | Open a small valid file and deny the first content-buffer growth after a positive read. Prove the parser was not invoked and the real file descriptor was closed. Empty temporary string initialization itself needs no allocation. |
| YRP-13 | Read one positive chunk of a valid fixture file, then inject a negative read status before parse. Require null, released buffer, and real descriptor closure. Use a scoped read seam with a close observation. |
| YRP-14 | Load a valid map from an initialized memory document source. Require ordinary success and correct root content. The wrapper currently passes an uninitialized output string to the source. |
| YRP-15 | Make a source return one chosen I/O error before emitting bytes. Require a null YAML root, no parser construction, and clean staging teardown. |
| YRP-16 | Complete a normal file read and inject a close error before parse. Require null and release of the buffer. A test seam can close the real descriptor and return the injected status, so the test itself leaves no handle open. |

Use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) around the named steps only. Confirm successful-control allocation order before selecting an ordinal. When an allocation is indistinguishable by size and cannot be selected reliably by ordinal, use a test-build seam at the actual stage and verify its reach. Track release before ending the controller, then run a valid retry where the API allows it. Preserve YAMLO-07's broader unenumerated allocation scope. These cases establish individual paths through valid documents and scoped native failures.

**Count.** 16 ordinary cases and two existing-body corrections.
