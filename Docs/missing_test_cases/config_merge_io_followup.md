# Config merge and writer follow-up

[Verified Config results and case index](config_implementation_batch.md) cover all 119 planned additions. The original review findings below describe the pre-test state.

Static Windows-workspace reconciliation of `config_merge.cpp` and `config_write.cpp` with the registered `Test/test_config.cpp` source (`mk/test/test_groups.mk:109`; global wildcard also includes it). No source, test, or build files were changed or run. The current source contains four merge registrations and six writer registrations (including the JSON/INI round trips, alias save, interleaved JSON, and optional-index fallback). Existing merge/persistence ledgers already enumerate broad argument, locking, allocation, representability, and atomic replacement coverage; this note adds only distinct uncovered assertions.

## Incremental cases

| ID | Exact fixture and call | Expected result |
| --- | --- | --- |
| CFM-I01 | Create one-entry base and one-entry override with both `section="s"`, `key="k"`; base `value="old"`, override `value=nullptr`. Call `config_merge(base, override)`. | Non-null result, one entry matching `(s,k)`, and its `value` is null. Inputs retain their original values. Free all three configs. This targets the explicit replacement branch in `config_merge_override`, which allocates a null replacement then frees the prior result value. No errno contract is exposed by this pointer-returning API; failure is a null result. |
| CFP-I01 | Create a valid empty config (`entry_count=0`, `entries=nullptr`), set target to a unique existing `empty.json` file containing `old`, then call `config_write_file(config, target)`. | `FT_ERR_SUCCESS`; target bytes become exactly `"{\n}\n"` (four bytes), with no temporary sibling left. This exercises the JSON path with zero groups: `config_write_json` still serializes `head == nullptr` through `json_write_to_string`, then commits through `file_replace_safe`. |
| CFM-I02 | Use 14 base entries plus one matching override. Observe allocator requests on the public merge call. | The index allocation threshold is not reached below total 16. Verify the linear lookup updates the expected entry and preserves order. |
| CFM-I03 | Use 15 base entries plus one matching override. Observe allocator requests on the public merge call. | Witness one exact 32-slot index allocation and successful replacement. Choose entry counts so the mandatory result array request has a distinct size. |
| CFM-I04 | Build eight short base entries and add one new override. Permit eight and nine entry slots but deny the preferred 16-slot realloc. | Observe the failed 16-slot request and exact successful nine-slot retry. Require all nine output entries in order and preserved inputs. CFM-L08 already covers denial of both requests. |
| CFM-I05 | Clone two ordinary base entries. Deny only the outer mutex request of the second copied entry after its strings are allocated. | Require a null merge result and complete cleanup of both the earlier committed copy and the staged fields of the second. Confirm the attempt origin using the CMA controller and verify input owners remain live. |
| CFM-I06 | Clone a small base and append one nonmatching override. Arm the native plain mutex failure after the new override's mutex object allocation. | Require null, consumption by that new result entry, and complete cleanup. Verify the input mutex state and data are unchanged. |
| CFP-I02 | Write a valid nonempty JSON config to an existing test-owned target. Let serialization finish and have the staging writer report a hard write failure. | Observe the exact stage and status, preserved old target bytes, and removal of the temporary sibling. This is the JSON path through file_replace_safe. |
| CFP-I03 | Write a valid nonempty JSON config. Let the temporary write and sync complete, close the real stage descriptor once, then return an injected close failure. | Assert the exact failure, preserved old target bytes and no staged sibling. Exercise the JSON persistence route independently of the direct INI writer. |

The existing indexed merge test covers a null replacement at its matching first entry. CFM-I01 covers the small linear lookup. For staged faults use the underlying safe replacement seam and observe the native descriptor identity. For entry-native failure, arm the fixture at the selected successful mutex-wrapper allocation, after proving all earlier setup has completed.

## Reconciliation and count

**Count.** Nine incremental cases, including two entry-ownership allocation faults and seven ordinary merge or writer outcomes. No prior accepted case is retired.
