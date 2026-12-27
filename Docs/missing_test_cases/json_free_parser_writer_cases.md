# JSON free parser and writer case list

[JSON tree helpers and free I/O draft registrations](json_tree_drafts.md) are awaiting compilation and execution. The original audit follows.

The [source and test review](json_free_io_followup.md) maps current free reader and writer bodies. The [writer](../../Modules/JSon/json_writer.cpp) emits group names, item keys, and ordinary text values between quotes. Each of those fields needs JSON escaping. The regression fixtures below exercise normal data serialization through the shared emitter and retain the existing formatted output convention.

| ID | Independent test |
|---|---|
| JFIO-01 | Serialize a null group list via the counted free writer. Require `"{\n}\n"`, size four excluding the terminator, and a caller-owned buffer. |
| JFIO-02 | Serialize a group name containing an ordinary quote, verify its escaped representation, then read the output and find the original group name. |
| JFIO-03 | Serialize a key containing a backslash and verify that readback resolves the original key. |
| JFIO-04 | Serialize an ordinary text value containing a newline and verify its escaped representation and exact readback. |
| JFIO-05 | Serialize a short multibyte UTF-8 string and require exact readback without stripping or changing bytes. |
| JFIO-06 | Parse a valid small document and fail when allocating the first group name. Verify exact request and no escaped tree; clear the controller and retry. |
| JFIO-07 | Parse a valid one-group document. Deny the first item-key allocation after the group name succeeded. Verify earlier data is freed and retry works. |
| JFIO-08 | Deny value-buffer allocation after the item key was parsed. Verify the key and group name are both released along the propagation path. |
| JFIO-09 | Deny construction of an item node after both key and value were allocated. Check their ownership remains with the reader and both are freed. |
| JFIO-10 | Deny the group node allocation after an ordinary item was built. Verify the name and partial item chain are cleaned up and no group escapes. |
| JFIO-11 | Use the free item factory with decimal signed maximum and require preserved text with no big-number owner. |
| JFIO-12 | Use the free item factory with decimal signed minimum and require preserved text with no big-number owner. |
| JFIO-13 | Use the free item factory with the decimal value one less than signed minimum. Require exact retained signed text and one owned big-number representation. |
| JFIO-14 | Use the free item factory with the decimal value one greater than signed maximum. Require exact retained text and one owned big-number representation. |

Use ordinary plain one-character names and values for the allocation stages. Verify each selected request with a successful-control trace or a bounded seam fixed to the relevant allocation call, then check the tracked allocation set returns to baseline. A cap that rejects the first allocation cannot prove later cleanup. The signed-range cases exercise the free factory entry point and the range-selection logic in [json_parsing.cpp](../../Modules/JSon/json_parsing.cpp).

The parser-allocation cases cover specific free-reader stages. PAR-17 retains broader stream and nested allocation scope that remains to be scoped. JFIO-11–14 cover the distinct signed-range subcases of PAR-18. Empty-root status for raw pointer-returning readers, unsupported boundary policy, and remaining historical truncation coverage are separate source or contract questions. No malformed or resource-exhaustion fixture is needed for these cases.

**Count.** 14 ordinary cases, including JFIO-01 from the free I/O review.
