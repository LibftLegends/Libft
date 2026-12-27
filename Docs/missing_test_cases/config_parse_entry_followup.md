# Config parser and entry follow-up

[Verified Config results and case index](config_implementation_batch.md) cover all 119 planned additions. The original review findings below describe the pre-test state.

Static reconciliation of `config_parse.cpp`, `config_entries_internal.hpp`,
`config_entry_thread_safety.cpp`, Config declarations, existing Config case
ledgers, and every registered `FT_TEST` in `Test/Test/test_config.cpp`. No
source, tests, builds, or shared rollups were changed or run. Each row below is
one proposed independent test registration and is incremental to the Config
cases already listed in `config.md`, `config_persistence_boundaries.md`, and
`config_merge_environment_watch.md`.

## Incremental parser and entry cases

| ID | Exact fixture and call | Expected result and checks |
| --- | --- | --- |
| CPE-O01 | Write nine short, newline-terminated INI assignments to a unique file. Configure the CMA maximum single-allocation size to exactly `9 * sizeof(config_entry)`, clear the test failure record, and call `config_parse(path)`. | The initial eight-entry table and all small strings fit. On the ninth entry, `config_reserve_entries` first requests `16 * sizeof(config_entry)`, which is denied, then retries `9 * sizeof(config_entry)`, which is allowed. Assert the captured CMA failure record identifies the 16-slot request and exact cap; assert a non-null config with nine entries in order and normal free. Keep this distinct from CFG-L-01/02: it verifies reserve's successful exact-capacity retry, not parser failure cleanup. `config_parse` returns a pointer and has no direct `errno`/`FT_ERR_*` result; assert the pointer and CMA record, not ambient `errno`. |
| CPE-O02 | Write `[group]\nkey=first\nkey=second\n` to a unique file and call `config_parse(path)`. | Assert two entries, both with section `group`, same key `key`, and values `first` then `second`; the parser appends physical assignment lines and does not deduplicate. Free the config. This is separate from merge duplicate coverage, which does not exercise parsing. Pointer result is the API outcome; no direct errno result is specified. |
| CPE-O04 | Write `=\n` to a unique file and call `config_parse(path)`. | Assert one entry with both key and value null. Free the config. |
| CPE-O05 | Write `key=left=right\n` to a unique file and call `config_parse(path)`. | Assert exactly one entry with key `key` and value `left=right`. This checks INI line parsing independently of environment import. |
| CPE-L01 | Call `config_entry_prepare_thread_safety(nullptr)` with the allocation observer active. | Assert exact return `FT_ERR_INVALID_ARGUMENT`; no mutex is allocated or published. This is the null entry argument guard, distinct from CFP-L03 for a null owner. |
| CPE-L02 | Set `ft_bool lock_acquired = FT_TRUE`, then call `config_entry_lock(nullptr, &lock_acquired)`. | Assert exact return `FT_ERR_INVALID_ARGUMENT` and `lock_acquired == FT_FALSE`. The helper clears the optional output before validating the entry, a distinct contract from CFP-L09's prepared-entry lock failure. No mutex or `errno` result applies. |
| CPE-L03 | In a single-threaded, exclusively owned fixture, create a config with one fully populated entry and initialized owner/entry mutexes. Arm a one-shot test-only owner-mutex lock result of `FT_ERR_SYS_MUTEX_LOCK_FAILED`, then call the void `config_data_free(config)`. Capture CMA live slots and native mutex allocations before cleanup. | The free call has no return value or errno contract. Expected ownership result is complete release of entry strings, entry mutex, entry table, and owner mutex. Current `config_data_free` takes its generic lock-error branch, tears down only the owner mutex, frees the outer config, and returns before releasing entries; this source path leaks the populated table and entry resources. Record as a source defect / test blocked on an implementation fix, not as passing coverage. Do not hold a real mutex or run concurrent access: the injected error and exclusive fixture avoid exercising unsafe concurrent teardown. |

## Existing registrations and non-overlap

`test_config.cpp` registers 21 Config tests. Its parser bodies cover null
filename (the test name mentions errno, but the body only checks null), a
successful one-entry section/key/value parse, missing key/value forms (including an actual `=value` line written by the test), long
physical lines, lengths 511/512/513/4096, and an empty file. Its thread-safety
bodies cover owner create/re-prepare and entry prepare/lock/teardown success,
plus locking an entry with its mutex disabled. No body asserts duplicate INI
preservation, empty-key parsing, exact-capacity reserve retry, null entry
arguments, or the owner-lock-error cleanup path.

The existing ledgers already enumerate CFG-L-01/02 parser allocation failure,
CFP-P01–P05 parser syntax/boundaries, CFP-L05–L10 entry mutex failure/repeat/
teardown/lock/unlock cases, and the historical FS-L-19 provisional entry
mutex allocation case. CPE-L01/02 are argument guards not represented by those
fixtures. CPE-L03 is a distinct owner teardown outcome, not a second version of
entry-mutex allocation failure. No config runtime/environment/watch alias is
added here.

`config_parse` has a pointer return type and does not call an errno setter;
its internal `FT_ERR_*` values are consumed to choose success or null and are
not exposed. Thus parser rows specify pointer result and, where relevant, the
CMA failure record rather than claiming an errno value. The two entry helper
argument guards expose the exact status directly as `FT_ERR_INVALID_ARGUMENT`.

## Count

**Count.** Seven incremental cases, including four parser behaviors, two entry synchronization argument checks, and one teardown regression requiring a source correction.
