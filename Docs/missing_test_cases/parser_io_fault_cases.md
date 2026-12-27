# Parser local I/O and assignment fault cases

[Parser I/O and assignment draft registrations](parser_io_drafts.md) are awaiting compilation and execution. The original audit follows.

The [document backend source](../../Modules/Parser/parser_document_backend.cpp) and [DOM node](../../Modules/Parser/parser_dom_node.cpp) provide the case-specific branches. Existing [backend tests](../../Test/Test/test_parser_document_backend.cpp) cover ordinary transfer, failure before adopting read data, and memory input errors, and [allocation and I/O cases](parser_allocation_and_io_cases.md) already cover the file sink's short or interrupted write paths and other attribute allocation sites.

For lock faults, scope the existing recursive mutex override to the selected call, with the owner and all companions initialized. For the file faults, add narrowly scoped test-build seams at the actual calls to open, descriptor size, seek, read and close. Retain the native test-owned temporary file, count calls and descriptor identity, and use real positive read bytes for any returned progress. Close the real descriptor once when reporting an injected close error. Reset configuration before a normal retry. Use the CMA test controller to identify the exact allocation attempt and inspect live allocations before cleaning up the test fixture.

| ID | Independent case | Expected outcome |
|---|---|---|
| PIO-01 | File source set_path lock failure | Retain the seeded path on a failed lock, reset injection and check normal replacement. |
| PIO-02 | File sink set_path lock failure | Retain the seeded path on a failed lock, reset injection and check normal replacement. |
| PIO-03 | File source read lock failure | With a valid temporary path and seeded output, return the injected lock status. Verify no open and unchanged output. |
| PIO-04 | File sink write lock failure | With a valid temporary file and nonempty input, return the injected lock status before open or truncation. Verify original file bytes. |
| PIO-05 | Memory source set_data lock failure | With two live buffers, retain the original pointer and length. |
| PIO-06 | Memory source read lock failure | Return the exact lock status and retain the seeded output. |
| PIO-07 | Memory sink set_storage lock failure | With two live initialized strings, retain the original storage pointer. |
| PIO-08 | Memory sink write lock failure | Return the exact lock status without touching attached storage. |
| PIO-09 | File source base lock failure | With the inherited mutex enabled, return the exact status and reset a seeded acquisition flag. |
| PIO-10 | File sink base lock failure | With the inherited mutex enabled, return the exact status and reset a seeded acquisition flag. |
| PIO-11 | File source size-query fallback | Fail only the size query for a small nonempty file. Permit both seeks and assert all original bytes are returned. |
| PIO-12 | File source end-seek failure | After entering the size fallback, fail SEEK_END. Require one close, no allocation/read, FT_ERR_IO and unchanged output. |
| PIO-13 | File source rewind failure | Let SEEK_END report the real length, then fail SEEK_SET. Require one close, no allocation/read, FT_ERR_IO and unchanged output. |
| PIO-14 | File source complete short reads | Use short positive read chunks until the requested length completes. Check byte offsets, remaining lengths, and exact adopted payload. |
| PIO-15 | File source initial zero progress | Return zero on the initial read after a positive size. Require one close, released buffer, FT_ERR_IO and unchanged output. |
| PIO-16 | File source initial read error | Return a hard I/O failure on the initial read after a positive size. Require one close, released buffer, FT_ERR_IO and unchanged output. |
| PIO-17 | File source zero progress after a short read | Return a real short prefix then zero. Require exact remaining length, one close, released partial buffer, FT_ERR_IO and unchanged output. |
| PIO-18 | File source error after a short read | Return a real prefix then a hard I/O failure. Require exact remaining length, one close, released partial buffer, FT_ERR_IO and unchanged output. |
| PIO-19 | File source close error after success | Complete all reads and close the real descriptor through the fixture, then return a synthetic close error. Require FT_ERR_IO, released buffer, and unchanged output. |
| PIO-20 | File source close error after allocation denial | Deny only the read-buffer allocation and report a synthetic close error after closing the real descriptor. Require FT_ERR_NO_MEMORY precedence and unchanged output. |
| PIO-21 | File sink close error after success | Write the small regular-file payload normally. Have the seam close the descriptor and report a synthetic error. Require FT_ERR_IO even though the bytes were written. |
| PIO-22 | File sink open error with valid data | Inject a failed open for a test-owned path. Require FT_ERR_IO, no write and no close of an invalid descriptor. |
| PIO-23 | File source path set failure | Deny destination growth from an existing short path to a longer valid path. Verify the old path is retained and a normal retry replaces it. |
| PIO-24 | File sink path set failure | Deny destination growth from an existing short path to a longer valid path. Verify the old path is retained and a normal retry replaces it. |
| PIO-25 | Counted attribute replacement failure | Seed one existing attribute and prepare an initialized ft_string replacement. Deny only the replacement backing-buffer request. Require FT_ERR_NO_MEMORY, both vectors and old value preserved, confirmed allocation attempt and successful retry. The ft_string copy-assignment path currently destroys the old value before replacing it, so the preservation check requires a correction. |

**Count.** 25 ordinary cases. File source read cases specify the concrete Parser boundary under PAR-89. The size/depth and any transport-level behavior beyond Parser's complete-response interface retain their historical scope.
