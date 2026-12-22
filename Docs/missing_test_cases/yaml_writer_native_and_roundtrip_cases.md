# YAML native writer failures and scalar round trips

The [writer](../../Modules/YAML/yaml_writer.cpp) stages formatted output before opening the destination. The [System_utils stream adapter](../../Modules/System_utils/System_utils_file_stream.cpp) calls `su_write` and exposes an existing test-build write syscall seam. Use regular temporary files and exact progress assertions.

| ID | Independent test |
|---|---|
| YWN-01 | Deny the heap object allocation in the pointer-returning string writer before serialization begins. Require null and no tracked allocation remaining. |
| YWN-02 | Serialize a valid scalar and pass a uniquely named file under a deliberately absent parent directory. Require the exact portable YAML open-error status. |
| YWN-03 | Let serialization and native open succeed, then allow one recorded short write followed by a hard write error. Use the existing syscall hook and require the YAML error status, exact accepted prefix, and closed descriptor. This tests Windows normal file I/O and avoids relying on a device path. |
| YWN-04 | Let serialization, open, and full write succeed, then inject failure during close through a scoped call seam. Verify status and resource cleanup. The current `su_fclose` failure path retains its stream allocation, so settle ownership when closing fails before adding a retry. |
| YWN-05 | Serialize a scalar with ordinary negative decimal text, then read the result. Require the original scalar value. The reader currently treats any leading hyphen as a list marker. |
| YWN-06 | Serialize a one-item list whose scalar text contains a colon with no separating whitespace, then read the result. Require the same scalar item. The line reader currently rejects any colon inside a list item. |
| YWN-07 | Serialize a map with one empty scalar value, then read the result. Require a live map with a present key and empty scalar. The current reader interprets the empty written span as a required nested node and cannot reconstruct the value. |

These are supported-value round-trip expectations at the API boundary. Preserve text and shape even if the spelling needs to change. Decide the representation of entirely empty collections, larger YAML quoting rules, and complete-input validation separately, since the current subset does not define those contracts. The existing `/dev/full` test is existing evidence for its configured path only. Strengthen its Windows fixture with YWN-03's actual progress outcome while keeping its native path-specific evidence.

**Count.** Seven ordinary cases and one existing-body correction. YWN-03 is the exact Windows write stage to cover in that correction only once.
