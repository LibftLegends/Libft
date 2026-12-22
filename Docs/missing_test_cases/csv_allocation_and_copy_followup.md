# CSV allocation and copy lifecycle cases

The [implementation](../../Modules/CSV/csv.cpp), [vector lifecycle and storage](../../Modules/Template/vector.hpp), [string lifecycle](../../Modules/CPP_class/cpp_class_string_constructors.cpp), and [registered CSV tests](../../Test/Test/test_csv.cpp) ground these cases. The scope includes exact allocation stages and copy or move failure contracts.

## Copy and move lifecycle

The copy initializer currently initializes the document and its member vectors before invoking each vector's copy initializer. That repeats initialization of a live vector. Its destroyed-source branch also leaves initialized member vectors inside a destroyed document. The shared lifecycle rules and the public copy API specify the intended behavior below. Count these as regressions requiring a source fix, using real objects and the shared lifecycle fixture. [Libft lifecycle rules](../../AGENTS.md).

| ID | Independent test |
|---|---|
| CSVL-31 | Copy an initialized source into a default destination. Require equivalent rows, delimiter and header state, independent field storage, and source intact. |
| CSVL-32 | Copy that source into an explicitly destroyed, reusable destination. Require initialized state and callable field access. |
| CSVL-33 | Copy that source into an initialized destination holding different content. Require replacement and cleanup of the prior destination fields. |
| CSVL-35 | Copy a destroyed source into a default destination, then initialize the destination with fresh content. Assert D immediately after copy and no stale initialized member state that prevents reuse. |
| CVC-01 | Copy a destroyed source into an explicitly destroyed destination. Assert successful D propagation and a later successful reinitialization. |
| CVC-02 | Copy a destroyed source into an initialized destination with live data. Verify prior data was released, D propagates, and reinitialization succeeds. |
| CSVL-36 | After the copy path is corrected, fail the first field-string copy allocation into a fresh destination. Use one nonempty field, keep both owner fixtures outside the failure scope, confirm one exact allocation attempt, then require D destination, unchanged source, and valid retry. |
| CSVL-37 | Fail the same field-string copy allocation when replacing an initialized destination. Track retirement of the old destination, D after failure and unchanged source before retry. |
| CVC-03 | Copy a nine-row document and fail allocation of the copied row-offset vector after fields have been copied. Confirm that the staged field data is cleaned up and the live source remains intact. |
| CVC-04 | Copy a nine-row document and fail allocation of the copied row-length vector after the offset copy succeeds. Confirm cleanup of both prior destination allocations and source preservation. |
| CVC-05 | Inject allocation failure while the named move copies an inline field string. An initialized source with one nonempty field selects the vector inline migration path. Require error, D destination, untouched source contents, and successful retry. |
| CVC-06 | Select the same inline migration failure through rvalue initialization. Assert return status and source preservation through this public entry point. |
| CVC-07 | Copy an initialized source after seeding its class diagnostic with an out-of-range field lookup. Read the destination diagnostic before inspecting rows. Require propagation of the source diagnostic observed at entry and a live copied document. |
| CVC-08 | Repeat the diagnostic transfer through named `move`, using a separate initialized source and fresh destination. Require a live destination and destroyed source independently of the stored diagnostic. |
| CVC-09 | Repeat the diagnostic transfer through rvalue initialization as a distinct public entry point. |

For CVC-03/04 use nine empty records in an otherwise fresh source so field strings carry no dynamically allocated character buffers. The copied field vector allocation asks for `16 * sizeof(ft_string)`; the row offsets and lengths each ask for `16 * sizeof(ft_size_t)`. Scope the [CMA backend controller](../../Test/Test/test_cma_failure_injection.hpp) around the copy, choose the second or third allocation after a source-level or instrumented successful trace, and verify both the ordinal and the failed request size. A cap cannot distinguish two equal-size requests. Hold a later move-member failure assertion until an independently reachable failure seam is established. The source moves member vectors sequentially, so a later member failure would also require reviewing how source data remains intact until the last fallible step.

## Parse allocations

The existing CSVL-21 selects the initial unquoted field-buffer growth. Keep it separate from stored-field copy failure and from the three vector-growth operations. New rows below are ordinary failure cases. Keep caller-visible state and ownership assertions in each one-case test.

| ID | Independent case and exact stage |
|---|---|
| CVP-01 | Parse a single one-character field. Allow the local field's character growth and fail the next allocation, the stored field copy. Confirm one reallocation attempt for the local buffer and the second allocation attempt for the copied characters. Require allocation error, destroyed document with no retained allocations, and successful retry. |
| CVP-02 | Parse a valid quoted field with a nonempty ordinary span and deny the first growth through the closing-quote span append. Confirm selected growth and clean rollback. This is separate from the unquoted branch in CSVL-21. |
| CVP-03 | Parse a valid quoted field containing a doubled quote and deny growth for the decoded span that includes that first escaped quote. Require exact reached stage, clean rollback and successful normal parsing. |
| CVP-04 | Parse nine empty fields in a single row and fail field-vector growth at the ninth. Empty input fields let the controller select the `16 * sizeof(ft_string)` request without prior character allocations. |
| CVP-05 | Parse nine empty records and fail row-offset vector growth after field-vector growth succeeds. Verify the second allocation is denied and the copied field storage is released. |
| CVP-06 | Use nine empty records and fail row-length vector growth after row-offset growth succeeds. Verify the third allocation is denied, both prior allocations are freed, and retry has nine rows. |
| CVP-07 | Isolate the same initial character-buffer failure as CSVL-21 through `csv_split_line` on an initialized vector seeded with old entries. Require the exact status, empty initialized destination, and successful retry. |
| CVP-08 | Split a valid standalone line with nine empty fields and fail output-vector growth. Require an empty initialized destination and no live transient allocation left. |
| CVP-09 | Call `csv_escape_field` for `"plain"` and deny its plain-copy allocation. Assert the exact six-byte request, null return, and later success. |
| CVP-10 | Call `csv_escape_field` for one literal quote character and deny the quoted-output allocation. Assert the exact five-byte request for doubled quote, framing quotes and terminator, null return, and later success. |

Use the existing CMA allocation-failure detail for `cma_malloc` and the backend attempt counters for selected reallocations. Establish the controller after unrelated fixtures have been prepared. Reset it before constructing assertions that may allocate, and verify cleanup before ending the controller. An initialized empty `ft_string` has no backing buffer until a write requires one; clearing it without a buffer does not allocate.

**Count.** 15 lifecycle cases (six promoted from provisional and nine new), plus ten ordinary parse or escape allocation cases. No prior accepted case is retired.
