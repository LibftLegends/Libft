# Atomic lifecycle checklist: file streams

Scope: public API declarations, lifecycle operations, and lifecycle guards for `ft_fd_istream` and `ft_ofstream`. Each obligation below is independently runnable as an `FT_TEST` (one method/receiver-source state/failure site). Assertions for the same outcome may stay together. The checklist names actual existing test bodies; a listed `FT_TEST` counts only for the behavior stated. “Pending injection” marks an implementation branch whose failure is not currently injectable through a demonstrated deterministic seam.

Production reviewed: `Libft/Modules/CPP_class/class_fd_istream.hpp`, `cpp_class_fd_istream.cpp`, `class_ofstream.hpp`, `cpp_class_ofstream.cpp`, and base `class_istream.hpp` / `cpp_class_istream.cpp` for inherited public calls. Test bodies reviewed: `test_cpp_class_fd_istream_lifecycle.cpp`, `test_cpp_class_ofstream_lifecycle.cpp`, `test_cpp_class_istream_copy_move.cpp`, `test_cpp_class_istream_thread_safety.cpp`, and `test_cpp_class_ofstream_thread_safety.cpp`.

Cross-prefix guard evidence was also reviewed in `Libft/Test/Test/test_cpp_class_uninitialized_abort_methods.cpp`.

## Countable checklist totals

Each ID labels one independently runnable case. A prior FT_TEST body that explicitly asserts the same outcome counts as **COVERED**, even if that body groups several assertions. The one-case rule applies to tests to be added; it does not require splitting already covered historical tests. `DRAFTED` rows retain the baseline status for those specifically drafted tests.

| Class | COVERED | DRAFTED | UNCOVERED | PENDING INJECTION | Total |
|---|---:|---:|---:|---:|---:|
| `ft_fd_istream` | 32 | 3 | 15 | 13 | 63 |
| `ft_ofstream` | 25 | 3 | 20 | 12 | 60 |
| **Combined** | **57** | **6** | **35** | **25** | **123** |

## `ft_fd_istream`

Public declared API: constructor/destructor; `initialize`, `destroy`, `set_file_descriptor`, `move`, `get_file_descriptor`, `enable_thread_safety`, `disable_thread_safety`, `is_thread_safe`; inherited `read`, `gcount`, `is_valid`, `get_error`, `get_error_str`. Copy/move constructors and assignment are explicitly deleted, so they have no runtime cases. `do_read` is protected, but its derived-state guard/failure path is included because it is the read implementation.

### Lifecycle and move

| ID | Obligation | Evidence / status |
|---|---|---|
| FD-L01 | Default construction: derived state UNINITIALISED, descriptor `-1`, derived mutex null (base also uninitialized). | **COVERED** — `test_cpp_class_fd_istream_default_constructor_sets_uninitialised_state` |
| FD-L02 | `initialize` from UNINITIALISED sets derived/base state INITIALISED, descriptor `-1`, mutex null. | **COVERED** — `test_cpp_class_fd_istream_initialize_sets_initialised_state_and_default_descriptor` |
| FD-L03 | `initialize` from DESTROYED resets to a fresh initialized stream. | **COVERED** — `test_cpp_class_fd_istream_reinitialize_after_thread_safe_destroy_resets_members` |
| FD-L04 | `initialize` from INITIALISED aborts and leaves the object initialized. | **DRAFTED** — `test_cpp_class_fd_istream_initialize_twice_aborts` (existing body; baseline CPP-L20c; do not duplicate) |
| FD-L05 | Parent `ft_istream::initialize` failure marks derived stream DESTROYED. | **PENDING INJECTION** — branch in `ft_fd_istream::initialize`; no deterministic base initialize failure seam/body found. |
| FD-L06 | `destroy` from UNINITIALISED is success/no-op and leaves both base/derived states UNINITIALISED. | **COVERED** — `test_cpp_class_fd_istream_destroy_uninitialised_is_no_op` |
| FD-L07 | `destroy` from DESTROYED is success/no-op. | **COVERED** — `test_cpp_class_fd_istream_destroy_is_no_op_for_destroyed_state` |
| FD-L08 | `destroy` from INITIALISED clears descriptor/mutex, marks derived DESTROYED, and base destroy resets its state. | **COVERED** — `test_cpp_class_fd_istream_destroy_clears_mutex_and_descriptor` |
| FD-L09 | `destroy` with descriptor-mutex destroy error still clears descriptor/state and returns the error. | **PENDING INJECTION** — `disable_thread_safety` error return is propagated after cleanup; no deterministic mutex destroy failure test seam identified. |
| FD-L10 | Destructor on UNINITIALISED receiver completes safely. | **UNCOVERED** — no destructor-specific assertion; default construction followed by scope exit is not explicit test evidence. |
| FD-L11 | Destructor on DESTROYED receiver completes safely and does not alter descriptor ownership. | **UNCOVERED** — no destructor-specific assertion. |
| FD-L12 | Destructor on INITIALISED receiver releases owned mutex/state but leaves caller-owned descriptor open. | **UNCOVERED** — no destructor-specific assertion; assert descriptor remains usable after stream scope exits. |
| FD-L13 | `move` from UNINITIALISED source aborts. | **COVERED** — `test_cpp_class_fd_istream_move_uninitialised_self_aborts` |
| FD-L14 | `move` from INITIALISED source into self is success/no-op with state intact. | **DRAFTED** — `test_cpp_class_fd_istream_move_initialised_self_is_no_op` (baseline CPP-L20a; do not duplicate) |
| FD-L15 | `move` from DESTROYED source into fresh destination propagates DESTROYED state and error. | **COVERED** — `test_cpp_class_fd_istream_move_destroyed_source_to_fresh_destination` |
| FD-L16 | `move` from DESTROYED source replaces INITIALISED destination with DESTROYED state. | **DRAFTED** — `test_cpp_class_fd_istream_move_destroyed_source_replaces_initialised_destination` (baseline CPP-L20b; do not duplicate) |
| FD-L17 | `move` from INITIALISED source into fresh destination transfers descriptor, both mutexes, and readable state; source becomes DESTROYED. | **COVERED** — `test_cpp_class_fd_istream_move_constructor_preserves_readability` (also asserts both mutex pointers move and source pointers clear) |
| FD-L18 | `move` from INITIALISED source replaces an INITIALISED destination, cleaning its prior descriptor/mutex state. | **UNCOVERED** — existing transfer test uses an initialized but otherwise empty destination; it does not assert release/replacement of populated destination resources. |
| FD-L19 | `move` source base-mutex lock failure leaves source intact and receiver DESTROYED for retry. | **PENDING INJECTION** — first lock site in `ft_fd_istream::move`; existing failed-descriptor test has no base mutex on source, so it only reaches the second lock site. |
| FD-L20 | `move` source descriptor-mutex lock failure leaves source intact and receiver DESTROYED for retry. | **COVERED** — `test_cpp_class_fd_istream_failed_descriptor_lock_keeps_source_for_retry` (source has descriptor mutex only; first/base lock is bypassed) |
| FD-L21 | `move` nested `ft_istream::move` failure after both locks preserves source and allows retry. | **PENDING INJECTION** — distinct base move error branch after lock acquisition; no direct seam found. |

### Public guards and operations

Lifecycle abort contract for the derived accessors below is UNINITIALISED **and** DESTROYED. Existing tests use signal-abort helpers; the exact existing grouped body is called out rather than counted as separate atomic tests.

| ID | Public method / state or outcome | Evidence / status |
|---|---|---|
| FD-G01 | `set_file_descriptor` on UNINITIALISED aborts. | **COVERED** — `test_ft_fd_istream_set_fd_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| FD-G02 | `set_file_descriptor` on DESTROYED aborts. | **UNCOVERED** — same guard; not named by `test_cpp_class_fd_istream_destroy_is_no_op_for_destroyed_state`. |
| FD-G03 | `set_file_descriptor` on INITIALISED stores descriptor; supplied descriptor remains caller-owned. | **COVERED** — used and read back/used in `test_cpp_class_fd_istream_lifecycle_read_destroy_reinitialize`, `..._native_read_error_can_be_retried`, and move/read bodies. No independent direct getter assertion at set call beyond those usages. |
| FD-G04 | `set_file_descriptor` mutex lock failure leaves descriptor unchanged. | **PENDING INJECTION** — setter silently returns on lock failure; no descriptor-specific assertion. |
| FD-G05 | `get_file_descriptor` on UNINITIALISED aborts. | **COVERED** — `test_ft_fd_istream_get_fd_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| FD-G06 | `get_file_descriptor` on DESTROYED aborts. | **UNCOVERED** |
| FD-G07 | `get_file_descriptor` on INITIALISED returns default `-1` and then assigned descriptor. | **COVERED** — default assertion in `test_cpp_class_fd_istream_initialize_sets_initialised_state_and_default_descriptor`; transfer/read tests assert assigned value. |
| FD-G08 | `get_file_descriptor` mutex lock failure returns `-1`. | **PENDING INJECTION** — no test sets the descriptor mutex lock override and checks sentinel. |
| FD-G09 | `enable_thread_safety` on UNINITIALISED aborts. | **COVERED** — `test_ft_fd_istream_enable_thread_safety_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| FD-G10 | `enable_thread_safety` on DESTROYED aborts. | **UNCOVERED** |
| FD-G11 | `enable_thread_safety` on INITIALISED installs mutex. | **COVERED** — `test_cpp_class_fd_istream_thread_safety_toggle_is_explicit`. |
| FD-G12 | Repeated `enable_thread_safety` on INITIALISED with mutex succeeds and retains same mutex. | **UNCOVERED** — idempotent branch in production is not asserted. |
| FD-G13 | `enable_thread_safety` allocation failure leaves mutex null; retry succeeds. | **PENDING INJECTION** — `new (nothrow)` failure branch; no targeted allocator hook/body found. |
| FD-G14 | `enable_thread_safety` nested mutex `initialize` failure deletes candidate and leaves mutex null; retry succeeds. | **PENDING INJECTION** — distinct failure site after allocation; no targeted mutex init hook/body found. |
| FD-G15 | `disable_thread_safety` on UNINITIALISED aborts. | **COVERED** — `test_ft_fd_istream_disable_thread_safety_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| FD-G16 | `disable_thread_safety` on DESTROYED aborts. | **UNCOVERED** |
| FD-G17 | `disable_thread_safety` on INITIALISED with null mutex succeeds/idempotently stays disabled. | **COVERED** — `test_cpp_class_fd_istream_thread_safety_toggle_is_explicit` checks disable after enable; add a separate never-enabled case only if this null branch is intended as an explicit obligation. |
| FD-G18 | `disable_thread_safety` destroys/deletes installed mutex and clears pointer. | **COVERED** — same toggle body, plus destroy-clears-mutex body. |
| FD-G19 | `disable_thread_safety` mutex destroy failure still deletes/clears pointer and returns error. | **PENDING INJECTION** — no deterministic destroy-error test seam identified. |
| FD-G20 | `is_thread_safe` on UNINITIALISED aborts. | **COVERED** — `test_ft_fd_istream_is_thread_safe_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| FD-G21 | `is_thread_safe` on DESTROYED aborts. | **UNCOVERED** |
| FD-G22 | `is_thread_safe` on INITIALISED reports disabled then enabled then disabled. | **COVERED** — `test_cpp_class_fd_istream_thread_safety_toggle_is_explicit` |
| FD-G23 | `read` inherited guard on UNINITIALISED aborts before read work. | **COVERED** — `test_ft_fd_istream_read_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| FD-G24 | `read` inherited guard on DESTROYED aborts before read work. | **UNCOVERED** |
| FD-G25 | `read` with valid descriptor reads bytes and updates `gcount`/valid/error. | **COVERED** — lifecycle read/reinitialize and move readability tests. |
| FD-G26 | `read` with invalid descriptor reports `FT_ERR_INVALID_HANDLE`, zero count, invalid state; after descriptor correction read succeeds. | **COVERED** — `test_cpp_class_fd_istream_native_read_error_can_be_retried` |
| FD-G27 | `read` lock failure at base stream mutex. | **PENDING INJECTION** — inherited `ft_istream::read` lock site; no fd test targets this distinct mutex. |
| FD-G28 | `read` lock failure at descriptor mutex in `do_read`. | **PENDING INJECTION** — do_read has another lock site after base read lock; no separate assertion identified. |
| FD-G29 | `read(nullptr, positive_count)` returns invalid-argument error and clears count/valid state as specified. | **UNCOVERED** — branch in inherited `ft_istream::read`. |
| FD-G30 | `read` count greater than `ssize_t` maximum returns out-of-range and clears count/valid state as specified. | **UNCOVERED** — distinct range-validation branch in inherited `ft_istream::read`. |
| FD-G31 | `gcount` guard on UNINITIALISED aborts. | **COVERED** — `test_ft_fd_istream_gcount_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| FD-G32 | `gcount` guard on DESTROYED aborts. | **UNCOVERED** |
| FD-G33 | `gcount` reports bytes read after success and zero after read error. | **COVERED** — the fd native read retry body checks both. |
| FD-G34 | `gcount` base mutex lock failure returns zero/error. | **PENDING INJECTION** |
| FD-G35 | `is_valid` guard on UNINITIALISED aborts. | **COVERED** — `test_ft_fd_istream_is_valid_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| FD-G36 | `is_valid` guard on DESTROYED aborts. | **UNCOVERED** |
| FD-G37 | `is_valid` reports false after read error and true after retry. | **COVERED** — `test_cpp_class_fd_istream_native_read_error_can_be_retried` |
| FD-G38 | `is_valid` base mutex lock failure returns false/error. | **PENDING INJECTION** |
| FD-G39 | `get_error` on UNINITIALISED aborts. | **COVERED** — `test_cpp_class_fd_istream_error_queries_follow_lifecycle_contract`. |
| FD-G40 | `get_error` on DESTROYED succeeds and reports error state. | **COVERED** — same test. |
| FD-G41 | `get_error_str` on UNINITIALISED aborts. | **COVERED** — same test. |
| FD-G42 | `get_error_str` on DESTROYED returns the matching error string. | **COVERED** — same test. |

## `ft_ofstream`

Public declared API: constructor/destructor; `initialize`, `destroy`, `move`, `enable_thread_safety`, `disable_thread_safety`, `is_thread_safe`, `get_error`, `get_error_str`, `open`, `write`, `close`. Copy/move constructors and assignment are deleted. Its owned `ft_file` is private; internal lifecycle delegation is included where it creates a distinct state/failure outcome.

### Lifecycle and move

| ID | Obligation | Evidence / status |
|---|---|---|
| OF-L01 | Default construction leaves state UNINITIALISED, mutex null, nested `ft_file` ready/uninitialized. | **UNCOVERED** — no default-state assertion found. |
| OF-L02 | `initialize` from UNINITIALISED succeeds. | **COVERED** — multiple lifecycle bodies assert `initialize()` returns success; nested `_file` state is not separately asserted on this transition. |
| OF-L03 | `initialize` from DESTROYED succeeds. | **COVERED** — `test_ft_ofstream_destroyed_error_queries_and_reinitialize` checks reinitialize result; nested file reset details remain independently unchecked. |
| OF-L04 | `initialize` from INITIALISED aborts. | **COVERED** — `test_ft_ofstream_initialize_twice_aborts` |
| OF-L05 | Nested `_file.initialize` failure marks ofstream DESTROYED and propagates exact error. | **PENDING INJECTION** — explicit branch in `ft_ofstream::initialize`; no deterministic nested file init failure injection found. |
| OF-L06 | `destroy` from UNINITIALISED succeeds/no-op and state stays UNINITIALISED. | **COVERED** — `test_ft_ofstream_destroy_uninitialised_is_no_op` |
| OF-L07 | `destroy` from DESTROYED succeeds/no-op. | **COVERED** — `test_ft_ofstream_destroyed_error_queries_and_reinitialize` calls destroy twice. |
| OF-L08 | `destroy` from INITIALISED destroys thread mutex and sets ofstream DESTROYED. | **COVERED** — `test_ft_ofstream_destroy_disables_thread_safety_and_allows_restart` asserts outer state and mutex clear. |
| OF-L09 | `destroy` from INITIALISED destroys nested `ft_file` and sets nested state DESTROYED. | **UNCOVERED** — current destroy test does not assert nested `_file` state. |
| OF-L10 | Thread mutex destroy error still destroys nested file/sets DESTROYED and returns mutex error. | **PENDING INJECTION** — no mutex destroy failure injection test. |
| OF-L11 | Nested file destroy error is returned when mutex destroy succeeds. | **PENDING INJECTION** — no nested-file destroy failure seam established. |
| OF-L12 | Destructor on UNINITIALISED receiver completes safely. | **UNCOVERED** — no destructor-specific assertion found. |
| OF-L13 | Destructor on DESTROYED receiver completes safely and idempotently. | **UNCOVERED** — no destructor-specific assertion found. |
| OF-L14 | Destructor on INITIALISED receiver closes open file and releases mutex. | **UNCOVERED** — no destructor-specific assertion found; explicit `destroy` tests do not establish destructor behavior. |
| OF-L15 | `move` from UNINITIALISED source aborts. | **COVERED** — `test_ft_ofstream_move_uninitialised_self_aborts` (tests self as uninitialized source). |
| OF-L16 | `move` from INITIALISED source into self is success/no-op. | **DRAFTED** — `test_ft_ofstream_move_initialised_self_is_no_op` (baseline CPP-L16a; do not duplicate) |
| OF-L17 | `move` from DESTROYED source into fresh destination yields DESTROYED receiver/nested file. | **DRAFTED** — `test_ft_ofstream_move_destroyed_source_to_fresh_destination` (baseline CPP-L16c; do not duplicate) |
| OF-L18 | `move` from DESTROYED source replaces INITIALISED destination with DESTROYED receiver/nested file. | **DRAFTED** — `test_ft_ofstream_move_destroyed_source_replaces_initialised_destination` (baseline CPP-L16b; do not duplicate) |
| OF-L19 | `move` from INITIALISED source into fresh destination transfers nested file and mutex; source becomes DESTROYED. | **UNCOVERED** — no successful non-self `ft_ofstream::move` test body found. |
| OF-L20 | `move` from INITIALISED source replaces INITIALISED destination and releases previous file/mutex. | **UNCOVERED** — no successful move body found. |
| OF-L21 | `move` source mutex lock failure leaves source intact and receiver DESTROYED/retryable. | **PENDING INJECTION** — lock site in `ft_ofstream::move`; no owner-specific lock failure test found. |
| OF-L22 | Nested `_file.move` failure leaves source intact and receiver in documented retry state. | **PENDING INJECTION** — branch is separate from mutex lock; no nested file move failure seam/body found. |

### Public guards and operations

`open`, `write`, `close`, thread-safety controls and `is_thread_safe` use the common abort guard for UNINITIALISED and DESTROYED. `get_error` and `get_error_str` abort only in UNINITIALISED; they are valid in DESTROYED.

| ID | Public method / state or outcome | Evidence / status |
|---|---|---|
| OF-G01 | `open` on UNINITIALISED aborts. | **COVERED** — `test_ft_ofstream_open_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| OF-G02 | `open` on DESTROYED aborts. | **COVERED** — one assertion within `test_ft_ofstream_destroyed_operations_abort`; prior grouped FT_TEST explicitly asserts this behavior. |
| OF-G03 | `open(nullptr)` on INITIALISED returns `FT_ERR_INVALID_ARGUMENT`. | **COVERED** — `test_ft_ofstream_destroyed_error_queries_and_reinitialize` calls it before destroy and checks error. |
| OF-G04 | `open` valid path creates/truncates and opens for writing. | **UNCOVERED** — no open/write functional test body found in listed suite. |
| OF-G05 | `open` native failure returns/records nested file error; a later valid open can succeed. | **UNCOVERED** — no body found. |
| OF-G06 | `open` mutex lock failure returns/records lock error. | **PENDING INJECTION** — owner mutex path not covered by generic recursive mutex tests. |
| OF-G07 | `write` on UNINITIALISED aborts. | **COVERED** — `test_ft_ofstream_write_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| OF-G08 | `write` on DESTROYED aborts. | **COVERED** — one assertion within `test_ft_ofstream_destroyed_operations_abort`; prior grouped FT_TEST explicitly asserts this behavior. |
| OF-G09 | `write(nullptr)` on INITIALISED returns `-1`, error `FT_ERR_INVALID_ARGUMENT`. | **UNCOVERED** |
| OF-G10 | `write` valid string writes exact bytes and returns byte count. | **UNCOVERED** |
| OF-G11 | `write` nested file failure returns `-1` and copies nested file error. | **UNCOVERED** — native write failure needs deterministic seam or reliably invalid descriptor scenario. |
| OF-G12 | `write` mutex lock failure returns `-1` with lock error. | **PENDING INJECTION** |
| OF-G13 | `close` on UNINITIALISED aborts. | **COVERED** — `test_ft_ofstream_close_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| OF-G14 | `close` on DESTROYED aborts. | **COVERED** — one assertion within `test_ft_ofstream_destroyed_operations_abort`; prior grouped FT_TEST explicitly asserts this behavior. |
| OF-G15 | `close` on initialized unopened file reports nested close result. | **UNCOVERED** |
| OF-G16 | `close` on initialized open file flushes/closes successfully. | **UNCOVERED** |
| OF-G17 | `close` native failure is reported through nested file error. | **PENDING INJECTION** |
| OF-G18 | `close` mutex lock failure returns/records lock error. | **PENDING INJECTION** |
| OF-G19 | `enable_thread_safety` on UNINITIALISED aborts. | **COVERED** — `test_ft_ofstream_enable_thread_safety_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| OF-G20 | `enable_thread_safety` on DESTROYED aborts. | **COVERED** — one assertion within `test_ft_ofstream_destroyed_operations_abort`; prior grouped FT_TEST explicitly asserts this behavior. |
| OF-G21 | `enable_thread_safety` on INITIALISED installs mutex. | **COVERED** — `test_ft_ofstream_destroy_disables_thread_safety_and_allows_restart` checks successful enable and nonnull mutex. |
| OF-G22 | Repeated `enable_thread_safety` on INITIALISED with mutex succeeds and retains same mutex. | **UNCOVERED** — idempotent branch not asserted. |
| OF-G23 | `enable_thread_safety` allocation failure returns NO_MEMORY and leaves mutex null. | **PENDING INJECTION** — no targeted allocation injection test found. |
| OF-G24 | `enable_thread_safety` nested mutex initialize failure cleans candidate and permits retry. | **PENDING INJECTION** — distinct setup failure site; no seam found. |
| OF-G25 | `disable_thread_safety` on UNINITIALISED aborts. | **COVERED** — `test_ft_ofstream_disable_thread_safety_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| OF-G26 | `disable_thread_safety` on DESTROYED aborts. | **COVERED** — one assertion within `test_ft_ofstream_destroyed_operations_abort`; prior grouped FT_TEST explicitly asserts this behavior. |
| OF-G27 | `disable_thread_safety` on INITIALISED without mutex succeeds. | **UNCOVERED** — destruction test disables an installed mutex. |
| OF-G28 | `disable_thread_safety` with mutex destroys/deletes and clears pointer. | **COVERED** — `test_ft_ofstream_destroy_disables_thread_safety_and_allows_restart` observes it via destroy. Direct disable path not directly called. |
| OF-G29 | `disable_thread_safety` mutex destroy error still clears pointer and returns error. | **PENDING INJECTION** |
| OF-G30 | `is_thread_safe` on UNINITIALISED aborts. | **COVERED** — `test_ft_ofstream_is_thread_safe_uninitialised_aborts` in `test_cpp_class_uninitialized_abort_methods.cpp`. |
| OF-G31 | `is_thread_safe` on DESTROYED aborts. | **COVERED** — one assertion within `test_ft_ofstream_destroyed_operations_abort`; prior grouped FT_TEST explicitly asserts this behavior. |
| OF-G32 | `is_thread_safe` on INITIALISED reports false before enable. | **UNCOVERED** — no ofstream body checks this initial query. |
| OF-G33 | `is_thread_safe` on INITIALISED reports true after enable. | **UNCOVERED** — existing ofstream test checks installed mutex pointer, but not accessor result. |
| OF-G34 | `is_thread_safe` on INITIALISED reports false after disable. | **COVERED** — `test_ft_ofstream_destroy_disables_thread_safety_and_allows_restart` checks false after destroy/reinitialize; it does not directly disable an active object. |
| OF-G35 | `get_error` on UNINITIALISED aborts. | **UNCOVERED** |
| OF-G36 | `get_error_str` on UNINITIALISED aborts. | **UNCOVERED** |
| OF-G37 | `get_error` on DESTROYED succeeds and reflects error state contract. | **COVERED** — `test_ft_ofstream_destroyed_error_queries_and_reinitialize` checks query (after repeated destroy, resulting success). |
| OF-G38 | `get_error_str` on DESTROYED matches `get_error`. | **COVERED** — same test compares success string. |

## Prior grouped IDs and deduplication

| Prior baseline item | Resolution in this checklist |
|---|---|
| CPP-L16a | Same obligation as `test_ft_ofstream_move_initialised_self_is_no_op`; retained once as DRAFTED. |
| CPP-L16b | Same obligation as `test_ft_ofstream_move_destroyed_source_replaces_initialised_destination`; retained once as DRAFTED. |
| CPP-L16c | Same obligation as `test_ft_ofstream_move_destroyed_source_to_fresh_destination`; retained once as DRAFTED. |
| CPP-L20a | Same obligation as `test_cpp_class_fd_istream_move_initialised_self_is_no_op`; retained once as DRAFTED. |
| CPP-L20b | Same obligation as `test_cpp_class_fd_istream_move_destroyed_source_replaces_initialised_destination`; retained once as DRAFTED. |
| CPP-L20c | Same obligation as `test_cpp_class_fd_istream_initialize_twice_aborts`; retained once as DRAFTED. |

## Residual failure sites

The following branches are visible in production but do not yet have a demonstrated deterministic test injection seam: base-stream initialization/destroy failure; ofstream nested-file initialize/destroy/move failure; both stream owners’ mutex allocation and nested mutex initialize/destroy failure; fd stream base and descriptor mutex failures at each independent lock site; ofstream open/write/close native error branches where a stable OS fixture cannot force the result. These remain pending test-seam work, not presumed covered by generic mutex or file tests.

No source, test, or build files were changed, and no tests/builds were run.
