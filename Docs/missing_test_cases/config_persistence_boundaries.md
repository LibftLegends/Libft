# Config writer failure stages and ownership cases

[Verified Config results and case index](config_implementation_batch.md) cover all 119 planned additions. The original review findings below describe the pre-test state.

Reviewed [Config writer](../../Modules/Config/config_write.cpp), [parser](../../Modules/Config/config_parse.cpp), [entry safety helpers](../../Modules/Config/config_entry_thread_safety.cpp), [File replacement](../../Modules/File/file_security.cpp), [descriptor writes](../../Modules/File/file_read_write.cpp) and existing bodies in [Config tests](../../Test/Test/test_config.cpp) and [File replacement tests](../../Test/Test/test_file_replace_safe.cpp). Each ID denotes one test registration. The existing tests cover normal round trips, interleaved JSON groups, one LF-in-key rejection and selected factory and lock outcomes.

Writer cases should use a unique isolated directory and inspect both target bytes and remaining siblings before cleanup. Initial target data should differ visibly from the new serialization. Synthetic write and close tests need exact stage-only hooks or observers with call counts. In particular, Config writes through direct cmp_write; the existing su_write hook cannot prove this path. Scope a test-only callback to the staged-file helper and keep no-hook behavior a straight call through the existing primitives. Failing close after successfully releasing the fixture descriptor verifies Config's error propagation. An OS failure leaving a descriptor open requires its own platform contract and is still provisional.

## Writer preflight, validation and commit

| Case | Action | Expected result |
| --- | --- | --- |
| CFP-W01 | Null config pointer | Call with a path to an existing file. Returns FT_ERR_INVALID_ARGUMENT and preserves its bytes. |
| CFP-W02 | Null path | Call with a real initialized config. Returns FT_ERR_INVALID_ARGUMENT without modifying config or taking its lock. |
| CFP-W03 | Nonzero count with null entry array | Use a real empty config and temporarily give it a count of one. Returns FT_ERR_INVALID_STATE and does not change the existing destination. Restore the fixture before cleanup. |
| CFP-W04 | Writer config lock failure | Inject the plain mutex error on a live config. The writer returns that status and the destination is unchanged. Restore the override before cleanup and check a normal retry. |
| CFP-W05 | Empty path with valid config | Returns FT_ERR_INVALID_PATH through the staged file writer after encoding a valid entry. |
| CFP-W06 | Missing destination parent | Use a valid config and a path under a verified missing parent. Writer fails during staging and leaves the parent absent. |
| CFP-W07 | INI section with closing bracket | Return FT_ERR_INVALID_ARGUMENT and preserve old bytes. |
| CFP-W08 | INI key containing equals | Return FT_ERR_INVALID_ARGUMENT and preserve old bytes. |
| CFP-W09 | INI key starting with semicolon | Return FT_ERR_INVALID_ARGUMENT and preserve old bytes. |
| CFP-W10 | INI key starting with hash | Return FT_ERR_INVALID_ARGUMENT and preserve old bytes. |
| CFP-W11 | INI value starting with ASCII whitespace | Return FT_ERR_INVALID_ARGUMENT and preserve old bytes. |
| CFP-W12 | INI value ending with ASCII whitespace | Return FT_ERR_INVALID_ARGUMENT and preserve old bytes. |
| CFP-W13 | INI value containing embedded carriage return | Return FT_ERR_INVALID_ARGUMENT and preserve old bytes. The existing rejected-key fixture uses LF instead. |
| CFP-W14 | INI empty nonnull value | Return FT_ERR_INVALID_ARGUMENT and preserve old bytes. Existing missing-value coverage uses a null pointer. |
| CFP-W15 | JSON null key and nonnull value | Return FT_ERR_INVALID_ARGUMENT with the old target untouched. CFG-01 covers nonnull key and null value. |
| CFP-W16 | JSON staged-file sync failure | Use a valid nonempty JSON config and the existing file-sync hook. Reports injected FT_ERR_IO before commit and leaves old bytes intact. CFG-O-01 covers INI. |
| CFP-W17 | INI directory-sync failure after replacement | Inject FT_ERR_IO with the directory-sync hook. The error is returned but the target now holds the complete new INI. No temporary sibling remains. |
| CFP-W18 | JSON directory-sync failure after replacement | Use the same directory-sync seam on the separate JSON serialization route. Assert the error and the complete new JSON at the target. |
| CFP-W19 | Replacement rejected by a directory target | Choose an existing directory with a sentinel file and a path ending in .ini. Prove staging completed using the stage trace, then verify the native rename rejection preserves the directory and removes the sibling. |
| CFP-W20 | Staged INI write fails at first attempt | Use a test-build seam at the direct cmp_write call, returning a chosen FT_ERR_IO with zero bytes. Confirm one attempt on the stage, preservation of old target and staged-file removal. |
| CFP-W21 | Staged INI write fails after a real prefix | Write a short prefix to the stage using native cmp_write, then inject failure on the remaining call. Verify the second call's offset/size, exact returned error, original target and stage cleanup. |
| CFP-W22 | Staged INI close reports an error after sync | Use a stage-close seam that closes the real fixture descriptor exactly once before returning an injected FT_ERR_IO. Verify the write and sync succeeded, the error is propagated, the original target stays intact and the temporary file is gone. |
| CFP-W23 | Write failure and later staged close error | Inject one write failure code and a different error at the stage closing boundary. The first write error remains the public result and the old target remains unchanged. |

## Owner and synchronization failure cases

| Case | Action | Expected result |
| --- | --- | --- |
| CFP-L01 | Config owner object allocation denied | Use a cap that denies sizeof(config_data) at the initial adv_calloc. Check the precise CMA record and no new live allocation. Clear the cap and create successfully. |
| CFP-L02 | Config owner's native mutex allocation denied | Arm the one-shot plain mutex native allocation flag before config_data_create. Verify it was consumed, the configured object was not returned, live allocations return to baseline and retry succeeds. |
| CFP-L03 | Prepare config safety for null owner | Returns FT_ERR_INVALID_ARGUMENT before allocation. |
| CFP-L04 | Repeat prepare on owner with safety enabled | Succeeds and preserves the exact mutex pointer. |
| CFP-L05 | Entry safety outer mutex allocation denied | Use an initialized config_entry fixture with the mutex field empty. Deny only the outer mutex request, verify the CMA record and FT_ERR_NO_MEMORY with no mutex published, then retry. |
| CFP-L06 | Entry safety native allocation denied | Arm the one-shot plain mutex native flag immediately before entry prepare, confirm consumption and FT_ERR_NO_MEMORY, no published mutex and successful retry. |
| CFP-L07 | Repeat prepare on already prepared entry | Succeeds and preserves the exact mutex pointer. |
| CFP-L08 | Repeat entry safety teardown | Two teardowns under exclusive ownership leave the field null. Other entry fields remain unchanged. |
| CFP-L09 | Lock entry while underlying lock fails | Use a prepared entry and valid acquired output initially true. Return the injected status, clear the acquired flag and allow a normal lock after resetting the override. |
| CFP-L10 | Unlock entry with false acquired flag | Hold its prepared mutex, call config_entry_unlock with false and confirm the acquisition remains owned until explicit cleanup. |

## Parser boundary cases

| Case | Action | Expected result |
| --- | --- | --- |
| CFP-P01 | Unclosed section after one valid entry | The parse returns null after reaching the broken header. Verify prior heap entries and mutex ownership are released before retrying with a corrected file. |
| CFP-P02 | Short final line without newline after a section | Verify the final key/value and section association. Existing no-newline coverage is a long unsectioned line. |
| CFP-P03 | Whitespace and comment-only file | Spaces, blank lines, semicolon comments and hash comments produce a valid empty config. |
| CFP-P04 | CRLF section and assignments | Use native binary fixture writes. Check exact section, key and value without carriage returns. |
| CFP-P05 | Empty section resets grouping | In one input, an entry after [] has no section and an earlier entry retains its original named section. |

## Existing evidence that needs repair

**CFP-S01. Verified on Windows.** The test wildcard used to link duplicate definitions from Test/Test/link_shims.cpp before the production archive. The duplicate file was removed. The linker trace now shows references from test_config.o and definitions from verified.a(config_runtime.o) for all three functions in [config_runtime.cpp](../../Modules/Config/config_runtime.cpp). The [existing tests](../../Test/Test/test_config.cpp) exercised save, reload and watcher creation in the production-linked run, which passed **21/21**. The final test object list matches the traced list. See config_link_proof.log and config_proof.log under build/regression_20261219. This repairs evidence for three registrations and adds no new case.

## Open findings

- A parser mutex failure injected before the public parse is consumed by the config owner's native mutex rather than the entry's mutex. CFP-L06 reaches the entry helper directly. A parser integration failure after an existing entry requires an entry-specific stage hook and should prove all prior entries and the just-built fields are freed.
- Partial read failure is distinct from EOF. `config_parse` checks std::ferror after the loop. A fake ft_fgets null return alone would not raise that stream flag. FS-O-28 stays provisional pending an exact stream error seam.
- `config_data_free` takes an early path for a lock error other than same-thread ownership that frees only the outer object. Review that path against the documented exclusive-owner contract before fixing it. The audit has not exercised that path.

## Count

38 new missing cases (10 ownership/lifecycle and 28 ordinary). CFP-W20–23 replace the residual FS-O-27 write/close entry. File sync remains under CFG-O-01 and CFP-W16. The Config alias and watcher shim issue adds one shared evidence repair.
