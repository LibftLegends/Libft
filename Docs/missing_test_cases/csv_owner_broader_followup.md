# CSV ownership follow-up: destructor diagnostic preservation

## Scope and evidence

This note adds one CSV owner-state case absent from `csv_document.md`. It covers a destructor side effect beyond resource release and state transitions: `ft_csv_document::~ft_csv_document()` temporarily calls `destroy()`, which writes the class thread-local diagnostic, then restores the diagnostic value it observed on entry. The existing CSV ledger inventories destructor resource cleanup (`CSVL-07..09`) and destroyed-state diagnostic queries (`CSVG-040/042`), but not this preservation behavior. No code, tests, builds, or runs were changed.

Reviewed `Libft/AGENTS.md`, `Libft/full_libft_manifest.txt` (`Modules/CSV/csv.hpp`), `Libft/Modules/CSV/csv.hpp`, `Libft/Modules/CSV/csv.cpp`, `Libft/Test/Test/test_csv.cpp`, and `Libft/Docs/missing_test_cases/csv_document.md`. Native Windows-compatible FT_TEST fixture; no subprocess, fault injection, or nonportable allocation assumption is needed.

## Candidate independently runnable case

| ID | Status | Callable/state behavior | Fixture and assertion | Source/test audit |
|---|---|---|---|---|
| CSVO-01 | MISSING | Destruction of a separate initialized CSV owner preserves the class thread-local diagnostic | Initialize the persistent document, then initialize the second document in a nested scope. After both successful initializations, call `persistent_document.initialize("x", '\n', FT_FALSE)` and require `FT_ERR_INVALID_ARGUMENT`. Confirm that diagnostic before the scope ends and let the second document's destructor run. After the scope, query the persistent document immediately and require the same diagnostic. | Destructor saves `_last_error`, invokes `destroy()`, and restores the saved value. A successful initialization changes the class-wide diagnostic, so the error must be induced after initializing the second document. Invalid delimiter is rejected before the existing persistent document can be destroyed, keeping its diagnostic query legal. |

This test is independent of allocator/free accounting: the observable under test is the class-level diagnostic surviving a peer object's scope exit. It remains meaningful even when inline field storage means no native allocation is released. It should not be merged into `CSVL-07..09`, which assert resource cleanup by lifecycle state; nor into `CSVG-040/042`, which assert legal diagnostic reads after explicit `destroy()`.

## Holds / exclusions

- No separate case for destruction of an uninitialized or already-destroyed peer is proposed: the same destructor save/restore code covers both, while `destroy()` is a no-op in those states, so they add no distinct diagnostic-preservation contract beyond CSVO-01.
- No CSV module-manifest/count update is proposed; this is a supplemental case ledger and adds no test case implementation.
