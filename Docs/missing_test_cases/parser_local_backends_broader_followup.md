# Parser local memory/file backend follow-up

[Parser local backends draft registrations](parser_local_drafts.md) are awaiting compilation and execution. The original audit follows.

Static native Windows inventory only. Reviewed `Libft/AGENTS.md`, `document_backend.hpp`, `parser_document_backend.cpp`, `cpp_class_string_methods.cpp`, `test_parser_document_backend.cpp`, `parser_module.md`, `parser_followup.md`, and `parser_allocation_and_io_cases.md`. No builds or tests were run and no source or test files were changed. Scope is limited to memory and file document backends; HTTP/network behavior is excluded.

## Independently runnable candidates

| ID | Status | Case | Evidence and bounded fixture |
|---|---|---|---|
| PLB-M01 | MISSING (additive) | Memory source assignment allocation failure preserves a preexisting output string. | `ft_memory_document_source::read_all` delegates to `output.assign(data, length)` and returns its status (`Modules/Parser/parser_document_backend.cpp`). Existing memory tests cover successful binary assignment and null/nonzero rejection, but not allocation failure. Initialize the output with `"old"`; point an initialized source at a short valid payload longer than the output's current capacity. Set `cma_set_alloc_limit(1)` only around `read_all`, then reset to 0 immediately. `ft_string::assign_buffer` must grow and requests `new_capacity + 1` bytes (with `new_capacity = 2 * payload_length` for a small payload), so this deterministic cap rejects that growth request. Assert `FT_ERR_NO_MEMORY` and unchanged output; retry uncapped and assert exact payload bytes and length. |
| PLB-M02 | MISSING (additive) | Memory sink assignment allocation failure preserves its borrowed storage string. | `ft_memory_document_sink::write_all` delegates to `_storage_pointer->assign(data, length)` and returns its status (`parser_document_backend.cpp`). Existing tests cover binary success and invalid null/nonzero input with storage preservation, but not allocation failure. Initialize storage to `"old"`, attach it to an initialized sink, and write a short valid payload longer than storage capacity. Set `cma_set_alloc_limit(1)` only around `write_all`, reset immediately. The assignment growth requests `2 * payload_length + 1` bytes for a small payload and is rejected by the cap. Assert `FT_ERR_NO_MEMORY` plus unchanged storage, then retry uncapped and assert exact bytes and length. |
| PLB-M03 | MISSING (additive) | Empty memory source input clears a nonempty output successfully. | The `read_all` branch accepts `(nullptr, 0)` and calls `output.assign(nullptr, 0)`. Existing memory coverage tests null with nonzero length only; the empty-file case does not exercise this backend. Use an initialized source and output initialized to `"old"`, call `set_data(nullptr, 0)`, then assert successful read and zero output length. |
| PLB-M04 | MISSING (additive) | Empty memory sink write clears its attached storage successfully. | `write_all` accepts `(nullptr, 0)` when storage is attached and delegates to `assign(nullptr, 0)`. Existing memory tests do not cover the zero-length branch. Initialize storage to `"old"`, attach it, call `write_all(nullptr, 0)`, and assert success and zero storage length. |
| PLB-M05 | MISSING (additive) | Memory sink with no attached storage returns `FT_ERR_INVALID_STATE`. | `write_all` checks `_storage_pointer` before validating data and returns `FT_ERR_INVALID_STATE` if it is null. No backend FT_TEST asserts this concrete branch. Initialize the sink without calling `set_storage`, write a small valid payload, and assert the status; no file or network resource is needed. |

## Exact local backend state-guard cases

Every row is one test for a single method and receiver state. Use the [native lifecycle child fixture](errno_diagnostic_cases.md) with a default owner for U or an owner initialized and explicitly destroyed for D. Check the exact method and state diagnostic. The [backend test bodies](../../Test/Test/test_parser_document_backend.cpp) do not assert these guard outcomes. Concrete overrides execute the same guard when called through a base reference.

| ID | Status | Exact method/state expected to abort |
|---|---|---|
| PLB-G01 | MISSING | `ft_file_document_source::initialize()` in I (duplicate initialize). |
| PLB-G02 | MISSING | `ft_file_document_source::set_path()` in U. |
| PLB-G03 | MISSING | `ft_file_document_source::set_path()` in D. |
| PLB-G04 | MISSING | `ft_file_document_source::get_path()` in U. |
| PLB-G05 | MISSING | `ft_file_document_source::get_path()` in D. |
| PLB-G06 | MISSING | `ft_file_document_source::read_all()` in U. |
| PLB-G07 | MISSING | `ft_file_document_source::read_all()` in D. |
| PLB-G08 | MISSING | `ft_file_document_sink::initialize()` in I (duplicate initialize). |
| PLB-G09 | MISSING | `ft_file_document_sink::set_path()` in U. |
| PLB-G10 | MISSING | `ft_file_document_sink::set_path()` in D. |
| PLB-G11 | MISSING | `ft_file_document_sink::get_path()` in U. |
| PLB-G12 | MISSING | `ft_file_document_sink::get_path()` in D. |
| PLB-G13 | MISSING | `ft_file_document_sink::write_all()` in U. |
| PLB-G14 | MISSING | `ft_file_document_sink::write_all()` in D. |
| PLB-G15 | MISSING | `ft_memory_document_source::set_data()` in U. |
| PLB-G16 | MISSING | `ft_memory_document_source::set_data()` in D. |
| PLB-G17 | MISSING | `ft_memory_document_source::get_data()` in U. |
| PLB-G18 | MISSING | `ft_memory_document_source::get_data()` in D. |
| PLB-G19 | MISSING | `ft_memory_document_source::get_length()` in U. |
| PLB-G20 | MISSING | `ft_memory_document_source::get_length()` in D. |
| PLB-G21 | MISSING | `ft_memory_document_source::read_all()` in U. |
| PLB-G22 | MISSING | `ft_memory_document_source::read_all()` in D. |
| PLB-G24 | MISSING | `ft_memory_document_sink::set_storage()` in U. |
| PLB-G25 | MISSING | `ft_memory_document_sink::set_storage()` in D. |
| PLB-G26 | MISSING | `ft_memory_document_sink::get_storage()` in U. |
| PLB-G27 | MISSING | `ft_memory_document_sink::get_storage()` in D. |
| PLB-G28 | MISSING | `ft_memory_document_sink::write_all()` in U. |
| PLB-G29 | MISSING | `ft_memory_document_sink::write_all()` in D. |

## Base source/sink lifecycle guard and no-op cases

These are distinct base implementations and state outcomes. Use a minimal test subclass implementing the pure virtual transfer operation; initialize/destroy through the base API and do not involve I/O. There are no direct base-class tests in the current Parser backend test file.

| ID | Status | Exact case and expected outcome |
|---|---|---|
| PLB-BASE-01 | MISSING | `ft_document_source::initialize()` in I aborts on a second initialize. |
| PLB-BASE-02 | MISSING | `ft_document_sink::initialize()` in I aborts on a second initialize. |
| PLB-BASE-03 | MISSING | `ft_document_source::enable_thread_safety()` in U aborts. |
| PLB-BASE-04 | MISSING | `ft_document_source::enable_thread_safety()` in D aborts. |
| PLB-BASE-05 | MISSING | `ft_document_sink::enable_thread_safety()` in U aborts. |
| PLB-BASE-06 | MISSING | `ft_document_sink::enable_thread_safety()` in D aborts. |
| PLB-BASE-07 | MISSING | `ft_document_source::lock()` in U aborts. |
| PLB-BASE-08 | MISSING | `ft_document_source::lock()` in D aborts. |
| PLB-BASE-09 | MISSING | `ft_document_sink::lock()` in U aborts. |
| PLB-BASE-10 | MISSING | `ft_document_sink::lock()` in D aborts. |
| PLB-BASE-11 | MISSING | `ft_document_source::unlock()` in U aborts, including `unlock(FT_FALSE)`. |
| PLB-BASE-12 | MISSING | `ft_document_source::unlock()` in D aborts, including `unlock(FT_FALSE)`. |
| PLB-BASE-13 | MISSING | `ft_document_sink::unlock()` in U aborts, including `unlock(FT_FALSE)`. |
| PLB-BASE-14 | MISSING | `ft_document_sink::unlock()` in D aborts, including `unlock(FT_FALSE)`. |
| PLB-BASE-15 | MISSING | `ft_document_source::destroy()` in U is a successful no-op and retains U. |
| PLB-BASE-16 | MISSING | `ft_document_source::destroy()` in D is a successful no-op and retains D. |
| PLB-BASE-17 | MISSING | `ft_document_sink::destroy()` in U is a successful no-op and retains U. |
| PLB-BASE-18 | MISSING | `ft_document_sink::destroy()` in D is a successful no-op and retains D. |
| PLB-BASE-19 | MISSING | `ft_document_source::disable_thread_safety()` on an initialized base with no mutex succeeds and stays not thread-safe. |
| PLB-BASE-20 | MISSING | `ft_document_sink::disable_thread_safety()` on an initialized base with no mutex succeeds and stays not thread-safe. |

The paired source/sink no-op rows are separate because they are separate implementations. Do not add a second no-op row for memory-derived `destroy()` or for file-derived `destroy()`; those already have the PR-B lifecycle rows. `is_thread_safe()` has no state guard and returns false with a null mutex, so it is not counted as a guard case.

The allocation and memory branch outcomes above are additive local-backend cases. PAR-88 remains retained as its broad unresolved allocation census, so these rows do not retire it. The allocation and I/O ledger already covers file-source read-buffer allocation failure and file-sink syscall partial-write behavior; neither is repeated here.

## Aliases and holds

- `ft_file_document_source::set_path(nullptr)` and `ft_file_document_sink::set_path(nullptr)` clear the owned path through `_path.clear()`. This is a setter alias of setting an empty path, not a separate read/write contract. A compact optional assertion can cover both getters returning an empty string after a prior nonempty path. Do not separately count both as backend I/O failures; current tests already assert the initial empty path and ordinary missing-file read error.
- `ft_memory_document_source::set_data(nullptr, 0)` and `ft_memory_document_sink::write_all(nullptr, 0)` represent empty input. PLB-M03 and PLB-M04 specify their separate empty-memory outcomes; existing file empty transfer remains separate coverage.
- Hold memory-source pointer lifetime tests, dangling storage pointers, concurrent mutation, and aliasing source data with the output string. Both memory backends explicitly borrow caller-owned pointers and the public contract does not promise lifetime tracking or synchronization of external storage.
- Native file read and close faults are specified in [local I/O fault cases](parser_io_fault_cases.md), including the test-build seams they require.
- Hold file size overflow and resource-stress cases. The size guard requires an unattainable file size in an ordinary bounded fixture; the existing allocation test already covers a reachable read-buffer failure.

## Count treatment

**Count.** 53 missing cases, including 48 lifecycle and five ordinary. PLB-M01 and PLB-M02 are counted individually. PAR-88 retains the rest of the broad allocation sweep.
