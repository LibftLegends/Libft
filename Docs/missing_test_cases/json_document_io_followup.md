# JSON document I/O contracts

[JSON document locks and I/O draft registrations](json_document_io_drafts.md) are awaiting compilation and execution. The original audit follows.

The [document implementation](../../Modules/JSon/json_document.cpp), [reader](../../Modules/JSon/json_reader.cpp), and [serializer](../../Modules/JSon/json_serializer.cpp) use separate error storage. The document readers treat a null group list as failure even when the lower reader reports success for an empty root. Also, the free backend reader currently passes a default-constructed output string to a source that expects an initialized output. These regressions specify supported successful calls and exact ordinary failure propagation.

| ID | Independent test |
|---|---|
| JDI-01 | Read a valid one-group document through `json_read_from_backend` with an initialized memory source. Require a live returned tree and normal caller release. Prepare the backend's output string in the implementation before exercising this valid route. |
| JDI-02 | Read a valid one-group document using `json_document::read_from_backend`. Require success and correct field lookup. The document's wrapper status and ownership transfer are distinct from the free reader's returned tree. |
| JDI-03 | Initialize a document with one live group, then read the valid empty object `{}` using the string wrapper. Require success and empty root. |
| JDI-04 | Read a valid empty object from an existing file using the document file wrapper. Require success and empty root. |
| JDI-05 | Read a valid empty object through the streaming file wrapper with a positive buffer size. Require success and empty root. |
| JDI-06 | Read a valid empty object through an initialized memory source. Require document success and empty root. |
| JDI-07 | Make a source return a chosen ordinary I/O error before emitting bytes. Require the exact status and corresponding document diagnostic. Current code reads a document-local error slot instead of the status set by the reader. |
| JDI-08 | Read through the document file wrapper when the uniquely named file is absent. Require the file-open error from the underlying reader rather than a generic argument error. |
| JDI-09 | Deny the first parser allocation for a tiny valid input passed to the document string wrapper. Verify the reached request, exact no-memory status and success on valid retry. Existing reader allocation coverage uses the standalone function. |
| JDI-10 | Return a chosen error from a backend sink after successful serialization. Require one sink call with exact serialized bytes, propagation of the sink's status, and release of the temporary buffer. |
| JDI-11 | Deny the document backend writer's serialization allocation before its sink call. Require exact allocation error, no sink invocation, and success after disarming the hook. |

Use the typed underlying I/O status or an explicit local status result when distinguishing a successful empty document from failure. The [JSON streaming file fixture](../../Test/Test/test_json_stream_reader.cpp) proves ordinary populated streaming success; the existing free-reader missing-file body does not invoke the document wrapper. For reload failures, the implementation clears the old tree before reading. The retention policy on those failure paths needs a public contract; the error propagation cases above can be asserted independently.

**Count.** 11 ordinary additional cases. The legacy lifecycle guards and the initial mutex failure cases remain separate.
