# XML output commit and native I/O cases

The [implementation](../../Modules/XML/xml_document.cpp) stages string output before publishing or writing it. The [large output test](../../Test/Test/test_xml_document.cpp) caps allocation during this staging. Separate the final output copy and native I/O calls from earlier serialization failure.

| ID | Independent test |
|---|---|
| XIO-01 | Let raw-string serialization succeed and deny the final allocation of the caller-owned C buffer. Use the CMA backend controller to distinguish the final malloc request from staging reallocations; require null, exact diagnostic, and no retained temporary. |
| XIO-02 | Let staged serialization succeed and deny growth only when assigning into a preseeded initialized output string. Require exact status and old output retained. Use a scoped commit-stage override or a verified reallocation ordinal with controller-owned output storage. |
| XIO-03 | Write to a previously destroyed `ft_string` and require successful move of the serialized buffer into a live string. The large writer body covers an uninitialized output. |
| XIO-04 | Force metadata size lookup to fail on a normal valid temporary file and allow seek positioning, length lookup, rewind, and read to succeed. Require valid root through the fallback path. |
| XIO-05 | Select the same size-metadata fallback, then fail seek to end. Require the exact mapped error, closed file and prior document root retained. |
| XIO-06 | Let seek to end succeed, then make the fallback length lookup fail. Require exact error handling, file closure and unchanged root. Review the current invalid-argument fallback when the native routine reports an error. |
| XIO-07 | Let fallback length lookup succeed for valid XML, then fail rewind. Require the exact mapped status and file closure before any content buffer is published. |
| XIO-08 | Let file-size lookup and content allocation succeed, then fail the native read. Require exact mapped error, buffer release and old root retained. |
| XIO-09 | Let serialization and native open succeed, then inject a short file write with an explicit system error. Require that exact map, a close attempt, and no success reported. |
| XIO-10 | Let serialization, open, and full native write succeed. Inject only the close error and require that exact status. The writer may already have written the file bytes. |
| XIO-11 | Seed a class error, then query `is_thread_safe()` on a live XML document. Require the correct boolean and reset success diagnostic per the current repository contract. |
| XIO-12 | Seed a class error, then disable safety on a live XML document that has no mutex. Require success status and stored diagnostic. Existing repeated-disable cases verify return/state; add this diagnostic check to XMLL-31B. |

Use temporary test files and a scoped native test-build call seam for XIO-04–10. Have recording callbacks perform or close real resources as needed, and keep errno setup within the matching injected call. The [platform error mapping](../../Modules/Compatebility/compatebility_internal.hpp) supplies status expectations. Native file failures are distinct from the existing destination open case and the Linux-specific device write check. XML load still clears an old root after entering the parser. Keep those data-retention semantics visible for implementation review.

**Count.** 11 additional cases, including one output lifecycle case. XIO-12 extends the planned XMLL-31B case and adds no registration.
