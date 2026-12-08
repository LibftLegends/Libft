# XML document operation lock failures

The [implementation](../../Modules/XML/xml_document.cpp) obtains the document lock before publishing a root or traversing its tree. Load wrappers can acquire input before taking that lock. The node lock inside the writer is a distinct failure stage. The following cases isolate those paths with an ordinary valid document and the existing recursive-mutex override.

| ID | Independent test |
|---|---|
| XLK-01 | Inject document-lock failure during `load_from_string` with valid replacement text. Require the exact status, unchanged root, and successful replacement after hook reset. |
| XLK-02 | Inject document-lock failure during a file load using a known valid temporary file. Confirm read-buffer allocation and release, unchanged existing root, and exact error on the attempted commit. |
| XLK-03 | Use an initialized source that reads valid counted bytes before the document lock fails. Verify one completed source read, release of the temporary string, and unchanged root. Configure the fixture so its own operations do not use the injected mutex. |
| XLK-04 | Inject document-lock failure in the allocated-string writer with a valid root. Require null and the exact diagnostic with no retained output allocation. |
| XLK-05 | Inject document-lock failure in the caller-string writer with an initialized sentinel destination. Require unchanged destination and exact status. |
| XLK-06 | Inject document-lock failure in the file writer with a pre-existing temporary file. Require unchanged file bytes because serialization fails before opening it. |
| XLK-07 | Inject document-lock failure in the backend writer with a counting sink. Require exact propagated status and no sink call. |
| XLK-08 | Inject lock failure in `get_root` while the document remains initialized with its tree. Require null and exact diagnostic, then clear the hook and verify the same root identity. |
| XLK-09 | Keep document safety disabled, retain the parser-created root mutex, and inject the root node lock failure during direct serialization. Require unchanged output and propagation of the exact lock error after correction. The current writer maps it to invalid state. |
| XLK-10 | Keep the document lock disabled while copying an initialized source whose parsed root has a mutex. Select the root node lock failure and verify the staged node/container release and source ownership on retry. |
| XLK-11 | Use a fully constructed source DOM and initialized XML destination. Inject only the destination document lock after the temporary tree has been imported. Require `FT_ERR_INTERNAL` at the public bridge, the precise destination diagnostic, no temporary roots retained, and old destination unchanged. Use a stage-scoped fault so source and temporary node locks can succeed. |

Use the [recursive lock override](../../Modules/PThread/pthread_recursive_lock_mutex.cpp) for first-lock cases. For later locks, confirm that no unrelated lock can consume the assertion, or use a scoped test-build stage seam. Assert the diagnostic before calling an accessor that records success. Read-back and retry are checks on the same one-case result. This matrix keeps the two copy-lock levels distinct from allocation failures and the generic output allocation coverage.

**Count.** 11 ordinary cases, including the two post-setup locking stages XLK-10 and XLK-11.
