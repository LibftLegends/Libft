# Parser schema and report lifecycle atomic cases

[Parser schemas and reports draft registrations](parser_schema_drafts.md) are awaiting compilation and execution. The original audit follows.

Static source/test-body inventory only. Reviewed `Libft/AGENTS.md`, `dom.hpp`, `parser_dom_schema.cpp`, `parser_dom_validation_report.cpp`, `test_parser_dom.cpp`, and existing Parser missing-test ledgers. No source, tests, or rollups changed; no builds/tests run. Cases are bounded supported lifecycle/value-record checks. Lifecycle state shorthand: U = uninitialised, D = destroyed, I = initialised.

## Missing atomic cases

| ID | Owner / method | State or transition | Exact uncovered assertion | Evidence / fixture |
|---|---|---|---|---|
| PSRL-01 | `ft_dom_schema::initialize()` | D → I | After successful init of a destroyed schema, rules start empty and thread safety is off. | Implementation initializes `_rules` and sets I; existing tests initialize fresh U schemas only. Init, add one short rule, destroy, initialize again, assert empty rules and no mutex. |
| PSRL-02 | `ft_dom_validation_report::initialize()` | D → I | After successful init of a destroyed report, it is valid, has no diagnostics, and thread safety is off. | Implementation resets `_valid`, initializes `_errors`, sets I; existing tests use fresh U reports. Add one short diagnostic, destroy, initialize again, assert valid/empty/no mutex. |
| PSRL-03 | `ft_dom_schema::initialize()` | I → abort | A second initialize terminates with the schema initialize diagnostic and already-initialized reason. | Use the [native lifecycle child fixture](errno_diagnostic_cases.md) with one initialized rule. |
| PSRL-04 | `ft_dom_validation_report::initialize()` | I → abort | A second initialize terminates with the report initialize diagnostic and already-initialized reason. | Use the same child fixture with an initialized invalid report containing one diagnostic. |
| PSRL-05 | `ft_dom_schema::destroy()` | U no-op | Destroying a default schema returns success and leaves it U with no mutex. | `destroy()` returns success unless state I. No schema body destroys a default local. |
| PSRL-06 | `ft_dom_schema::destroy()` | D no-op | Repeated destroy returns success and leaves state D with no mutex. | Same implementation guard. Existing destroy calls in schema tests are once after I. |
| PSRL-07 | `ft_dom_validation_report::destroy()` | U no-op | Destroying a default report returns success and leaves it U with no mutex. | `destroy()` returns success unless state I. |
| PSRL-08 | `ft_dom_validation_report::destroy()` | D no-op | Repeated destroy returns success and leaves state D with no mutex. | Same implementation guard; no body repeats report destruction. |
| PSRL-09 | `ft_dom_schema::disable_thread_safety()` | U, absent mutex | Direct call returns success and leaves state U and safety false. | Method tests only `_mutex`; no public test calls it directly. |
| PSRL-10 | `ft_dom_schema::disable_thread_safety()` | I, absent mutex | Direct call returns success and leaves state I and safety false. | Same supported no-mutex branch; independent from U because lifecycle state must remain I. |
| PSRL-11 | `ft_dom_validation_report::disable_thread_safety()` | U, absent mutex | Direct call returns success and leaves state U and safety false. | Method tests only `_mutex`; no direct test. |
| PSRL-12 | `ft_dom_validation_report::disable_thread_safety()` | I, absent mutex | Direct call returns success and leaves state I and safety false. | Same no-mutex branch, in a distinct valid lifecycle state. |
| PSRL-13 | `ft_dom_schema::enable_thread_safety()` | I, mutex already present | A second enable succeeds and retains the same live mutex/safety state without allocating a replacement. | Implementation returns success when `_mutex` is non-null; no schema test enables safety. Enable once, capture `_mutex`, enable again, assert identity and enabled state, then disable/destroy. |
| PSRL-14 | `ft_dom_validation_report::enable_thread_safety()` | I, mutex already present | A second enable succeeds and retains the same live mutex/safety state without allocating a replacement. | Same branch in report implementation; no report test enables safety. |
| PSRL-15 | `ft_dom_schema_rule::initialize(const&)` | U destination, initialized source | Direct value initialization copies path, type, and required flag. | Public record API is only reached indirectly through `add_rule`; initialize source path and rule, then initialize destination and assert all fields. |
| PSRL-16 | `ft_dom_schema_rule::initialize(&&)` | U destination, initialized source | Direct move initialization transfers path and copies type and required into destination. | Populate a source record and move into a default destination. Assert destination fields and limit moved-from checks to the documented `ft_string` contract. |
| PSRL-17 | `ft_dom_schema_rule::destroy()` | Initialized value record | Destroy returns success, resets type and required, and releases path storage. | Check scalar reset, inactive path via `is_initialised()`, and release of its allocation. |
| PSRL-18 | `ft_dom_validation_error::initialize(const&)` | U destination, initialized source | Direct value initialization copies path and message. | Report tests inspect stored errors but do not call the record initializer. Initialize short source fields, initialize destination, assert both fields. |
| PSRL-19 | `ft_dom_validation_error::destroy()` | Initialized value record | Destroy returns success and releases both field allocations. | Initialize both short fields and destroy the record. Check both fields are inactive through `is_initialised()` and the allocation baseline is restored. |

## Covered outcomes and deduplication

- Fresh U → I for schema/report is exercised throughout `test_parser_dom.cpp`; do not count it again. Schema/report successful destruction after population is present in `test_dom_schema_reports_missing_required_nodes`.
- `reset()` clearing old errors and restoring valid state is already asserted by `test_dom_schema_reuses_report_and_validates_existing_rules_without_allocating`; schema validation success, required-missing and type-mismatch reporting, diagnostic allocation failure, and retry are also covered.
- `valid()`, `errors()`, and `mark_invalid()` outcomes appear in required-missing/type-mismatch bodies; `mark_valid()` is evidenced through successful validation/reset. No isolated duplicate setter rows.
- PSR-01 and PSR-02 in [the schema validation branch ledger](parser_schema_report_broader_followup.md) cover optional absent rule and rootless validation independently. The older aggregate drafts PSR-03 and PSR-04 resolve to PSRL-15 through PSRL-19.
- PR-F30/31/36/37, PR-TS24/25, and PR-L08–11 cover mutex setup failures, explicit I-state destruction and post-destroy error queries. Operation-lock failures are in [schema method cases](parser_schema_method_cases.md).
- Deleted lifecycle-class copy/move constructors and assignment operators are not test cases. The two record structs have separate explicit `initialize` APIs and remain in scope.

## Counts

**Lifecycle cases: 14** (PSRL-01..14). **Ordinary value-record method cases: 5** (PSRL-15..19). **Total new atomic rows: 19.** The two already-accepted validation branch rows PSR-01/02 from the existing ledger are unchanged and excluded from these new-row counts.
