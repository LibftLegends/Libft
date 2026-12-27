# System_utils environment snapshot and sandbox follow-up

[Verified cases and platform coverage](system_utils_implementation_batch.md) are recorded separately from this original audit.

This review adds **20 MISSING cases** (five lifecycle, 15 ordinary) and **two existing-body corrections**, with no historical MISSING retirements. The [environment implementation](../../Modules/System_utils/System_utils_env.cpp) was matched to the [snapshot and sandbox tests](../../Test/Test/test_system_utils_env_sandbox.cpp), [environment wrapper tests](../../Test/Test/test_system_utils_env.cpp), and [additional direct bodies](../../Test/Test/test_system_utils_additional_coverage_2.cpp). Existing home, putenv, and null-disposal cases remain with the [process and environment audit](system_utils_process_env.md).

Use an isolated child or a scoped fake environment with fixture-owned names. Mutation scripts should record only the fixture inputs and compare before/after state in memory. With allocation failures, verify which allocation actually failed and allow all previous stages to succeed.

## Snapshot lifecycle

| ID | Test and assertion |
|---|---|
| SEN-01 | Capture a fixture environment that enumerates no entries into a fresh snapshot. Assert the vector is initialized and empty and no string is allocated. |
| SEN-02 | Fail reserving the replacement vector after it initializes during a changed recapture. Assert the previous snapshot stays initialized with the same entries and the temporary vector is released. |
| SEN-03 | Let recapture reserve storage and copy at least one entry, then fail allocation for a later string copy. Assert partial storage is released, the old snapshot remains intact, and a later capture succeeds. |
| SEN-04 | Dispose a populated snapshot directly. Assert the public vector state is destroyed and direct restore returns invalid state before native mutation. |
| SEN-05 | Repeat direct disposal after a successful disposal. Assert no second release of the snapshot's former allocation. |

The existing failed-recapture body sets a one-byte CMA cap. **SEN-S01** adds evidence of the exact first allocation denied and verifies the unchanged capture path without assuming the later reserve and string-copy stages were exercised. Keep the existing test for the snapshot with opt-in thread safety and no environment changes.

## Restore planning and commit

The parser prepares a list of removals and assignments before applying any native changes. The current retry body fails the removal of one extra entry before any change has succeeded. It does not show behavior once restoration has already modified some entries.

| ID | Test and assertion |
|---|---|
| SEN-06 | Supply identical initialized saved and current entries. Assert restore returns success with no native set or unset call. The existing reuse test checks status and state but does not count native edits. |
| SEN-07 | Give restore an empty saved entry. Assert invalid argument and no mutations. The current malformed-entry test uses an embedded NUL. |
| SEN-08 | On POSIX, supply a saved entry with an empty name and an assignment. Assert invalid argument and no mutations. Windows treats leading equals as a drive record. |
| SEN-09 | Supply one valid changed entry followed by an invalid entry. Assert failure before any of the valid earlier entries are applied. |
| SEN-10 | On Windows, include an ordinary fixture drive record in the saved and current data with distinct values. Assert the adapter leaves that record alone and restores the ordinary entries. |
| SEN-11 | Restore one saved bare name with no assignment separator. Assert it is interpreted as a removal and the current value is removed. |
| SEN-12 | On POSIX, restore a saved name with an explicitly empty value. Assert it remains present with an empty string after the restore. |
| SEN-13 | On Windows, restore a saved name with an explicitly empty value. Assert it is treated as an unset in the native mutation plan. |
| SEN-14 | Fail allocation of the parsed-entry plan after validating the first entry. Assert no-memory and no mutations with the same initialized snapshot available for retry. |
| SEN-15 | Build the parsed-entry list, then fail allocation for a pending native change. Assert no-memory and no mutations. Verify that construction of the change plan was actually reached. |
| SEN-16 | Complete one planned environment change, then fail the native assignment for a later entry. Assert the returned error and no later native mutation. Verify the retained snapshot can drive a retry that reaches the intended saved state. |
| SEN-17 | On Windows, make an unset shim return failure with a known native last error distinct from ambient errno. Assert the native mapping is used and the snapshot remains initialized. |

**SEN-S02** makes the existing invalid-first-entry body prove allocation order by observing the planned C++ allocation rather than only limiting CMA. Its current malformed-input and environment-preservation assertions should stay. The wrapper catches exceptions while building the plan. Native failures during the commit leave earlier operations applied, with the snapshot retained by sandbox end. Confirm whether the public restore contract promises retry from partial state or requires rollback.

## Native environment mutex

| ID | Test and assertion |
|---|---|
| SEN-18 | Fail the native environment mutex lock during recapture of an initialized snapshot. Assert the mapped lock error, no environment enumeration, and unchanged snapshot. |
| SEN-19 | Fail the native environment mutex lock during restore. Assert the mapped error and no environment enumeration or native change. |
| SEN-20 | Let capture finish and report a native unlock error. Assert the unlock error is returned and check that the completed snapshot is still present. The shim may release the fixture mutex before returning a synthetic error to prevent fixture deadlock. |

The mutex covers the getenv call but is released before the borrowed environment pointer is returned. Confirm the lifetime promised to callers when another thread mutates the environment. The capture lock protects the enumerated source during a single call, and callers should keep their own saved entries alive and stable during restoration.
