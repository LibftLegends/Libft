# Application broader review

**Writing progress**  All 269 cases have registrations. These and the seven existing-body corrections (ASF-48, AR22, CRED-C01/C02, TX11, TX37, TX38) await compilation and execution. Split registrations are excluded from the missing-case total.

[Application login and signal transactions draft registrations](application_transactions_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application scratch cleanup draft registrations](application_scratch_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application session and audit queries draft registrations](application_queries_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application accounts and approvals draft registrations](application_accounts_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application service resource boundaries draft registrations](application_service_resources_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application service transitions draft registrations](application_service_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application service receiver guards draft registrations](application_service_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application settings transitions draft registrations](application_settings_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application settings receiver guards draft registrations](application_settings_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

The public settings and auth-service entry points were compared with the registered Windows test bodies. Each missing case specifies an independent test and selects a concrete lifecycle state, input, or failure stage.

| Checklist | Additional missing cases | Existing registrations to correct |
|---|---:|---:|
| [Settings lifecycle, arguments and replacement failures](application_settings_followup.md) | 48 | 1 |
| [Auth service lifecycle](application_auth_lifecycle_followup.md) | 95 | 0 |
| [Auth service nested resources and outputs](application_auth_resource_followup.md) | 21 | 1 |
| [Sessions, signals and audit queries](application_session_followup.md) | 35 | 3 |
| [Accounts and approvals](application_accounts_followup.md) | 21 | 0 |
| [Credential and token cleanup](application_credential_followup.md) | 3 | 2 |
| **Broader review additions** | **223** | **7** |

The accepted [baseline](application_lifecycle.md) was 46, consistent with the numeric module row and atomic census. An older detailed status row showed 72 without matching accepted cases. The final Application tally is **269 missing cases**, including **192 lifecycle or ownership cases**. The previously provisional APP-SET-I01 is included in the settings addition above.

## Fixes and test evidence

- Several failed initialization paths return before setting the parent state to destroyed. Copy initialization from a destroyed source can also leave a fresh destination uninitialized. Verify parent state, nested cleanup and reuse through the public entry points. [Settings](application_settings_followup.md), [service lifecycle](application_auth_lifecycle_followup.md), [nested cleanup](application_auth_resource_followup.md)
- Stage replacement of settings strings and address-query results. Several paths destroy the live value before the incoming copy can succeed. Use exact allocation observations and verify unchanged prior output on failure. [Settings replacement](application_settings_followup.md), [session and audit queries](application_session_followup.md)
- Distinguish a precommit storage failure from a post-commit notification failure. The cached global approval setting can differ from persisted state after a listener error. Session and signal cleanup must also account for operations the store already committed. [Approval behavior](application_accounts_followup.md), [session and signal failures](application_session_followup.md)
- Observe scratch cleanup before local buffer lifetime ends. Fold cleanup assertions into the matching allocation and I/O cases so one simulated failure does not count twice. [Credential and token cleanup](application_credential_followup.md)

The ownership contract for an internal borrowed string across concurrent store changes, and restoration policy for previously committed audit data after notification failure, remain separate design questions. Production fixes and native Windows verification follow the complete inventory.
