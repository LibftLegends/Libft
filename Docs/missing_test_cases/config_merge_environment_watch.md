# Config merge, environment and watcher cases

Reviewed [merge implementation](../../Modules/Config/config_merge.cpp), [environment import](../../Modules/Config/config_parse.cpp), [array reserve helper](../../Modules/Config/config_entries_internal.hpp), [watcher factory](../../Modules/Config/config_runtime.cpp), and the actual bodies in [Config tests](../../Test/Test/test_config.cpp). Each ID denotes one test registration. The existing merge cases exercise ordinary override, the indexed path with duplicate entries and null versus empty section, and fallback when an optional index allocation is rejected. The watcher body exercises the successful directory path under current test linkage. The Test tree has no direct environment import body.

## Merge behavior and lock errors

| Case | Action | Expected outcome |
| --- | --- | --- |
| CFM-O01 | Both inputs null | Returns null before acquiring a mutex or allocating a result. |
| CFM-O02 | Base only | Returns independent copies of original entries in order. Free base and verify result strings stay valid. |
| CFM-O03 | Override only | Returns independent copies and preserves keys and values. Free override before reading the result. |
| CFM-O04 | Same config as both arguments | Takes its owner lock once, produces an independent merged result and leaves input values intact. |
| CFM-O05 | Case-distinct keys | Merge section and key strings that differ only by ASCII case. They remain distinct entries. |
| CFM-O06 | Identical keys in distinct sections | Merge entries sharing a key but with different nonempty sections. The override updates only the matching section. |
| CFM-O07 | Nullable key on both sides | A matching section and null key is replaced by the override. An empty nonnull key in that section remains distinct. |
| CFM-O08 | Null entries for nonempty base | Use a real empty config and temporarily give it a count of one. Merge returns null. Restore the count before cleanup. |
| CFM-O09 | Null entries for nonempty override | Use a valid base and an override with nonzero count and null entries. Merge returns null without modifying the base. Restore override count before cleanup. |
| CFM-O10 | First owner lock rejects acquire | Hold the owner mutex that sorts first using the same std::less order as merge. Call from the owning thread and expect null. Its existing acquisition is still owned after return. |
| CFM-O11 | Second owner lock rejects acquire | Hold only the owner mutex that sorts second. First is available, so merge attempts both and returns null. The first is released and the caller's second acquisition remains. Prove the first can be reacquired. |
| CFM-O12 | Base entry lock rejects acquire | Hold the mutex on the second base entry. Merge copies the first, fails on the second, unlocks the owner(s), and discards all partial result resources without altering inputs. |
| CFM-O13 | Override entry lock rejects acquire | Hold the mutex on the first override entry. Let the base copy complete. Merge returns null, discards staged copies and preserves the caller acquisition. |

## Merge allocation checkpoints

| Case | Action | Expected outcome |
| --- | --- | --- |
| CFM-L01 | Result owner allocation denied | Set the cap below sizeof(config_data) only around merge after fixture setup. Verify the initial result allocation record, no new live slots and unchanged inputs. Retry after restoring the cap. |
| CFM-L02 | Result owner native mutex allocation denied | Arm the one-shot plain mutex flag before merge. Existing operand locks do not initialize mutexes. Confirm flag consumed by result creation, no live extra resources and successful retry. |
| CFM-L03 | Result entry array allocation denied | Use nine base entries and no override, then set a cap that admits owner and mutex construction but excludes nine times sizeof(config_entry). This exact initial reserve has no smaller retry. Verify denial and discard of the initialized result owner. |
| CFM-L04 | First copied section allocation denied | Use a distinctive long nonempty section and short key/value with one base entry. Admit the initial eight-slot reserve and deny the section allocation. Verify exact recorded size and released partial slot. |
| CFM-L05 | Copied key allocation denied after a prior entry | Use a short first entry and a second with distinctive long key. Verify exact key allocation denial and release of both the completed first copy and partial second copy. |
| CFM-L06 | Copied value allocation denied after key success | Use one nonempty key and distinctive long value. Verify exact denial and cleanup of the newly staged key, owner and array. |
| CFM-L07 | Replacement value allocation denied | Use a compact base with a matching override whose value is uniquely longer than earlier allocations. Verify the replacement request failed, the partial result was discarded, and the original base and override remained intact. |
| CFM-L08 | Mandatory growth allocation denied when adding an override entry | Fill the base reserve with eight short entries and add one distinct override. Deny both the preferred 16-slot allocation and the required nine-slot retry while admitting the initial eight. Verify both attempts and no leaked staged entries. |

## Environment import results

| Case | Action | Expected outcome |
| --- | --- | --- |
| CFE-O01 | Native environment value copy | In an isolated child, install a test-specific variable and load it using config_load_env. Verify null section, exact key/value and an entry mutex, then change the test variable and confirm the config retained its own copy. |
| CFE-O02 | Value contains equals | Provide ONLY a synthetic entry in the form NAME=left=right. Verify its stored value is left=right. |
| CFE-O03 | Empty value | Provide a synthetic NAME= entry and verify the imported key has a null value. |
| CFE-O04 | Bare entry without equals | Provide a synthetic NAME entry. Verify it becomes a key with null value and section. |
| CFE-O05 | Empty environment list | Supply a terminated empty list. The operation returns a valid empty config with the owner mutex initialized. |

## Environment import failure checkpoints

| Case | Action | Expected outcome |
| --- | --- | --- |
| CFE-L01 | Entry table allocation denied | Supply a controlled small list large enough that its table allocation exceeds the owner and mutex sizes. Verify exact count times sizeof(config_entry) denial and no surviving config. |
| CFE-L02 | First key allocation denied | Supply a defined long key with a short value and a small list. Verify its uniquely sized allocation is denied and the empty partial result is cleaned up. |
| CFE-L03 | Later value allocation denied | Supply one short complete entry followed by a short key with a distinctive long value. Verify the exact value allocation denial, prior entry teardown and partial key cleanup. |
| CFE-L04 | Bare key allocation denied | Supply a synthetic bare name with a distinctively long length. Verify failure of the copy in the no-equals branch and no live partial result. |

## Watcher factory argument and native-path cases

| Case | Action | Expected outcome |
| --- | --- | --- |
| CFV-O01 | Null filename with valid callback | Returns null with no owned watcher. |
| CFV-O02 | Null callback with real filename | Returns null before allocation or registration. |
| CFV-O03 | Existing parent with absent leaf file | Watch a real fixture directory through a filename that does not exist. The production factory returns a watcher for the parent. Stop and delete it cleanly. |
| CFV-O04 | Missing parent directory | A valid filename and callback reach directory registration, which fails. Factory returns null and no watcher or directory-name allocation survives. |

## Watcher factory allocation checkpoints

| Case | Action | Expected outcome |
| --- | --- | --- |
| CFV-L01 | Directory-name allocation fails | Verify a stage-specific denial in file_path_dirname, before allocating the watcher. Returns null with no new live allocations. |
| CFV-L02 | Outer watcher allocation fails | Complete directory-name creation, deny the exact watcher object allocation and verify the temporary name is released. |
| CFV-L03 | Backend context allocation fails in watcher initialization | Allow directory name and watcher allocation, then deny the watched backend context allocation. Verify correct request site and that the factory releases both the watcher object and sibling directory string. |

## Exact fixture boundaries

- Merge fixtures should use ordinary small counts and real initialized owners. For lock failure, rely on the same-thread already-held check of the actual plain mutex. Do not leave a global override active during result cleanup. Verify the caller still owns the original acquisition and release it before destroying input fixtures.
- Allocation failures require a cleared CMA failure record and a fresh snapshot after the call. For array growth, use a per-request observer or the CMA reallocation attempt counter to distinguish the preferred and exact-capacity retry. A single last-failure record is evidence only for the last denial. Verify live slots before controller teardown.
- Give environment parser cases a test-only source fixture returning a bounded static null-terminated vector of synthetic entries in a known order. Do not inspect or log host environment contents. The native integration fixture should read only the dedicated synthetic value and use an isolated child, or restore its variable and serialize the test with other environment mutators. Windows environment setters may remove a variable when given an empty value, so the portable empty-value case uses a synthetic entry.
- Confirm that watcher cases bind to the production runtime symbol before counting runtime results. CFP-S01 already tracks the duplicate test shim. Native watcher tests need a real supported directory and complete shutdown. Watcher allocation sites require observation or exact ordinal tracing, especially where directory-string helpers allocate earlier. Use known short fixture paths and verify which stage was reached.

## Existing test to strengthen

**CFM-S01.** The optional-index fallback test checks the final merged result after setting a cap but does not check the actual allocation failure record. In the existing 17-plus-17 fixture, the index grows to 128 slots. Assert that the recorded denial is 128 times sizeof(ft_size_t), verify the mandatory entry array was allowed and retain the current fallback assertions.

## Remaining contract or fixture work

- Config environment import initializes the owner mutex before entry mutexes. A native mutex failure armed before import therefore cannot prove failure of a later entry mutex. A future entry-scoped observer must identify the target and prove no previous entry leaks.
- Test the equal-size reserve fallback separately if an exact successful retry allocation is verified. Allocation-stage visibility and shadowed watcher tests remain implementation prerequisites. The audit has not verified availability of native directory notifications on the current host.

## Count

37 individual missing cases (15 ownership/lifecycle and 22 ordinary) and one existing test improvement. No historical MISSING parent is retired.
