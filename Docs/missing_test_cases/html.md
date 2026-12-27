# HTML test case census (Windows)

[HTML documents draft registrations](html_document_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope is the registered HTML test surface in `Test/Test/test_html.cpp` and `test_html_document_thread_safety.cpp`, against `Modules/HTML` public declarations and bodies. This is a docs-only census; no tests/builds were run.

## Counts

- **Accepted:** 4 lifecycle, 0 ordinary.
- **Historical rows:** HTML-02–05 were four MISSING; all four are retained, with no retirement. HTML-01/06/09/10/13 remain provisional; HTML-07/08/11/12 were covered in the original snapshot and remain covered. This produces no new count beyond those four historical missing rows.

## Accepted lifecycle gaps

| ID | Method/state | Assertion missing | Existing registered assertion / seam |
|---|---|---|---|
| HTML-02 | `html_document::get_error()` on default uninitialized object (state 0) | Must take lifecycle abort path (`su_abort`), per `Libft/AGENTS.md` `_last_error` contract. | Existing HTML tests initialize before use and do not call `get_error` on a fresh instance. Use the existing Windows lifecycle-abort test harness with a concrete `html_document` instance; assert abort outcome, not post-abort state. |
| HTML-03 | `html_document::get_error_str()` on default uninitialized object (state 0) | Same uninitialized query abort contract, distinct public method. | No asserting registered body. Same abort harness; concrete instance. |
| HTML-04 | `html_document::get_error()` after `destroy()` (state 1) | Query is valid and reports the retained thread-local diagnostic rather than aborting. | Current lifecycle tests destroy but do not query diagnostic afterward. Set a known diagnostic through a supported HTML operation/error path, destroy, then assert concrete-instance query. Avoid assuming destroy clears `_last_error`. |
| HTML-05 | `html_document::get_error_str()` after `destroy()` (state 1) | Query is valid and returns the message for retained diagnostic, rather than aborting. | No after-destroy diagnostic assertion. Use stable `ft_strerror` mapping for known diagnostic and assert the resulting message/value after destroy. |

## Held and covered rows

- HTML-01 repeated `destroy()` was provisional historically. Existing test only destroys once; lifecycle contract says uninitialized/already-destroyed destroy is a successful no-op. It is an exact candidate, but it was not part of this accepted-MISSING intake; retain as a separate review item pending direct per-state tests.
- HTML-06 self `move` is still unasserted. Source test covers transfer into another object and replacement/release of initialized destination, not self-move. No accepted row here because historical row remains provisional.
- HTML-09/10 allocation failure within `html_create_node` / `html_create_attr` remain unaccepted until allocation depths and no-leak expectations are established from allocator behavior. Writer allocation failure is not constructor allocation coverage.
- HTML-13 selector null/empty/malformed distinctions: selector tests assert quoted attributes, allocation-free selection, partial nonmatches, and unterminated bracket; do not infer a comprehensive invalid/empty contract from these. Historical row remains provisional.
- Existing bodies directly assert deep copy with failure cleanup/retry, move replacing a populated destination and source root transfer, thread-safety enable/disable, mutex allocation failure with continued usability, selector quoting/malformed matching, removals preserving survivors, writer short-write retry/stall behavior, and deep iterative free. These are credited only to those exact behaviors.

## Evidence

- `Modules/HTML/html_document.hpp/.cpp`: lifecycle/state/query declarations and implementations; `get_error*` abort only in state 0, permitting state 1.
- `Test/Test/test_html_document_thread_safety.cpp`: registered lifecycle, safety, deep-copy, and move bodies listed above.
- `Test/Test/test_html.cpp`: registered node, selector, writer, and removal bodies listed above.
- `mk/modules/HTML.mk`: HTML production sources; no other HTML test registration source was found in the focused inventory.
