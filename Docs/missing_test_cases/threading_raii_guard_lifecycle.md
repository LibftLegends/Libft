# Explicit lifecycle of resource-owning lock guards

[Threading RAII guard lifecycle draft registrations](threading_raii_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

The [lock guard header](../../Modules/Threading/lock_guard.hpp) provides generic plain and recursive guards, a dedicated recursive guard, and a recursive pair guard. They acquire a real lock and release it at destruction. The [shared lifecycle contract](../../AGENTS.md) therefore requires fallible acquisition to happen through explicit initialization, with a default uninitialized object and an explicit destroy operation. The [ownership and argument cases](threading_guard_contract_followup.md) define acquisition, rollback and mutex-argument state checks. The cases below cover the guard owner's own transitions once the header and lifecycle API are usable.

Use the [native lifecycle fixture](errno_diagnostic_cases.md) for all abort assertions. D fixtures explicitly destroy the guard before the call. For recursive mutexes establish one external acquisition and verify its survival independently of guard ownership. Retain the paired invalid-argument tests in TH-GA-11–14.

| ID | Independent case and expected result |
|---|---|
| TH-RG-01 | Default construct the generic plain guard. Require U and no native lock attempt. |
| TH-RG-02 | Default construct the generic recursive guard. Require U and no native lock attempt. |
| TH-RG-03 | Default construct the dedicated recursive guard. Require U and no native lock attempt. |
| TH-RG-04 | Default construct the recursive pair guard. Require U and no native lock attempt. |
| TH-RG-05 | Call duplicate initialize on a holding generic plain guard, using another valid mutex. Require abort before releasing the original owner or attempting the second mutex. |
| TH-RG-06 | Call duplicate initialize on a holding generic recursive guard. Require abort before obtaining another depth. |
| TH-RG-07 | Call duplicate initialize on a holding dedicated recursive guard. Require abort before obtaining another depth. |
| TH-RG-08 | Call duplicate initialize on a holding pair guard with two other valid mutexes. Require abort before releasing either original mutex or acquiring either supplied mutex. |
| TH-RG-09 | Destroy the generic plain guard on U. Require success, retained U and no unlock. |
| TH-RG-10 | Destroy the generic recursive guard on U. Require success, retained U and no unlock. |
| TH-RG-11 | Destroy the dedicated recursive guard on U. Require success, retained U and no unlock. |
| TH-RG-12 | Destroy the recursive pair guard on U. Require success, retained U and no unlock. |
| TH-RG-13 | Destroy a generic plain guard already in D. Require success without releasing a newly acquired external lock. |
| TH-RG-14 | Destroy a generic recursive guard already in D. Require success without changing caller depth. |
| TH-RG-15 | Destroy a dedicated recursive guard already in D. Require success without changing caller depth. |
| TH-RG-16 | Destroy a recursive pair guard already in D. Require no release of either valid underlying mutex. |
| TH-RG-17 | Reinitialize a generic plain guard after D against a different mutex. Require acquisition only on the replacement mutex. |
| TH-RG-18 | Reinitialize a generic recursive guard after D. Require a single new acquisition and preserved external depth. |
| TH-RG-19 | Reinitialize a dedicated recursive guard after D. Require a single new acquisition and preserved external depth. |
| TH-RG-20 | Reinitialize a recursive pair guard after D with a different pair. Require acquisition and cleanup only of the new pair. |
| TH-RG-21 | Leave scope with a U generic plain guard. Require no abort and no unlock. |
| TH-RG-22 | Leave scope with a U generic recursive guard. Require no abort and no unlock. |
| TH-RG-23 | Leave scope with a U dedicated recursive guard. Require no abort and no unlock. |
| TH-RG-24 | Leave scope with a U pair guard. Require no abort and no unlock. |
| TH-RG-25 | Leave scope with a D generic plain guard after a successful explicit destroy. Require no second release. |
| TH-RG-26 | Leave scope with a D generic recursive guard after a successful explicit destroy. Require no additional decrement of caller depth. |
| TH-RG-27 | Leave scope with a D dedicated recursive guard after successful explicit destroy. Require no additional decrement of caller depth. |
| TH-RG-28 | Leave scope with a D pair guard after successful explicit destroy. Require no second release of either mutex. |
| TH-RG-29 | Deny the plain guard's native release and retain the acquisition. Explicit destroy reports the precise status and the ownership information needed for retry. |
| TH-RG-30 | Deny the generic recursive guard's native release and retain the acquisition. Explicit destroy reports the precise error without invalidating the caller's ownership accounting. |
| TH-RG-31 | Deny the dedicated recursive guard's native release and retain the acquisition. Explicit destroy reports the precise error and retry releases exactly one depth. |
| TH-RG-32 | During pair destroy report a synthetic failure after real cleanup of the first release, then allow the second release. Require both releases observed and the first status returned. |
| TH-RG-33 | During pair destroy allow the first release and report a failure after the second has released. Require the second status returned with both locks cleaned up. |
| TH-RG-34 | During pair destroy report two distinct synthetic errors after each real release. Require both releases observed and the first error retained. |

Use instance-specific observation when verifying that cleanup has actually run. GR-X02–12 retain their independent successful acquisition, failed acquisition rollback and destructor-ownership tests. `pt_errno_guard` is separate. It borrows independent guard objects and does not create an acquisition of its own.

**Count.** 34 additional lifecycle cases. Native execution and the explicit lifecycle implementation are pending.
