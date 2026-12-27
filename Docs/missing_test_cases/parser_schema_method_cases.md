# Parser schema and report method guards and fault paths

[Parser schemas and reports draft registrations](parser_schema_drafts.md) are awaiting compilation and execution. The original audit follows.

Direct source evidence comes from [schema](../../Modules/Parser/parser_dom_schema.cpp) and [validation report](../../Modules/Parser/parser_dom_validation_report.cpp). The [DOM tests](../../Test/Test/test_parser_dom.cpp) exercise valid schemas and reports but have no direct owner lifecycle abort tests here. Each row is an independent case. U means default uninitialized, D explicitly destroyed, and I initialized.

## Method guards

Use the [native lifecycle child fixture](errno_diagnostic_cases.md) and valid companion path, message, document and report objects. Assert the named Parser receiver method and exact state. The guard corrections replace the uninitialized-only helper with the U/D guard for the flagged methods. Preserve the existing D behavior of the two error getters per [AGENTS.md](../../AGENTS.md), with getter cases already tracked by PR-L08–11 and PF-G04–07. For U use the helper reason matching the corrected implementation.

| ID | Receiver state | Call | Source finding |
|---|---|---|---|
| PSS-G01U | U | `ft_dom_schema::enable_thread_safety()` | Source guard present |
| PSS-G01D | D | `ft_dom_schema::enable_thread_safety()` | Guard correction required |
| PSS-G02U | U | `ft_dom_schema::lock(&lock_acquired)` | Source guard present |
| PSS-G02D | D | `ft_dom_schema::lock(&lock_acquired)` | Source guard present |
| PSS-G03U | U | `ft_dom_schema::unlock(FT_FALSE)` | Source guard present |
| PSS-G03D | D | `ft_dom_schema::unlock(FT_FALSE)` | Guard correction required |
| PSS-G04U | U | `ft_dom_schema::add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE)` | Source guard present |
| PSS-G04D | D | `ft_dom_schema::add_rule(path, FT_DOM_NODE_VALUE, FT_TRUE)` | Guard correction required |
| PSS-G05U | U | `ft_dom_schema::validate(document, report)` | Source guard present |
| PSS-G05D | D | `ft_dom_schema::validate(document, report)` | Guard correction required |
| PSV-G01U | U | `ft_dom_validation_report::enable_thread_safety()` | Source guard present |
| PSV-G01D | D | `ft_dom_validation_report::enable_thread_safety()` | Guard correction required |
| PSV-G02U | U | `ft_dom_validation_report::lock(&lock_acquired)` | Source guard present |
| PSV-G02D | D | `ft_dom_validation_report::lock(&lock_acquired)` | Source guard present |
| PSV-G03U | U | `ft_dom_validation_report::unlock(FT_FALSE)` | Source guard present |
| PSV-G03D | D | `ft_dom_validation_report::unlock(FT_FALSE)` | Guard correction required |
| PSV-G04U | U | `ft_dom_validation_report::reset()` | Source guard present |
| PSV-G04D | D | `ft_dom_validation_report::reset()` | Source guard present |
| PSV-G05U | U | `ft_dom_validation_report::mark_valid()` | Source guard present |
| PSV-G05D | D | `ft_dom_validation_report::mark_valid()` | Guard correction required |
| PSV-G06U | U | `ft_dom_validation_report::mark_invalid()` | Source guard present |
| PSV-G06D | D | `ft_dom_validation_report::mark_invalid()` | Source guard present |
| PSV-G07U | U | `ft_dom_validation_report::valid()` | Source guard present |
| PSV-G07D | D | `ft_dom_validation_report::valid()` | Source guard present |
| PSV-G08U | U | `ft_dom_validation_report::add_error(path, message)` | Source guard present |
| PSV-G08D | D | `ft_dom_validation_report::add_error(path, message)` | Guard correction required |
| PSV-G09U | U | `ft_dom_validation_report::errors()` | Source guard present |
| PSV-G09D | D | `ft_dom_validation_report::errors()` | Source guard present |

## Other lifecycle transitions

| ID | Outcome |
|---|---|
| PSS-L01D | ft_dom_schema `disable_thread_safety()` returns success in D without creating a mutex or changing lifecycle state. |
| PSS-L02U | ft_dom_schema `is_thread_safe()` returns false in U. |
| PSS-L02D | ft_dom_schema `is_thread_safe()` returns false in D. |
| PSS-L03U | ft_dom_schema destructor completes for a default U owner. |
| PSS-L03D | ft_dom_schema destructor completes after explicit destroy with no second release. |
| PSS-L03I | ft_dom_schema destructor releases the live mutex and owned rule storage on scope exit, using allocation and mutex counters where available. |
| PSV-L01D | ft_dom_validation_report `disable_thread_safety()` returns success in D without creating a mutex or changing lifecycle state. |
| PSV-L02U | ft_dom_validation_report `is_thread_safe()` returns false in U. |
| PSV-L02D | ft_dom_validation_report `is_thread_safe()` returns false in D. |
| PSV-L03U | ft_dom_validation_report destructor completes for a default U owner. |
| PSV-L03D | ft_dom_validation_report destructor completes after explicit destroy with no second release. |
| PSV-L03I | ft_dom_validation_report destructor releases the live mutex and owned diagnostic storage on scope exit, using allocation and mutex counters where available. |

## Scoped lock and record faults

Use the existing recursive mutex override with exactly the target owner mutex enabled, and reset it before reading preserved state or retrying. Capture `get_error()` before queries such as `valid()`, `errors()`, or `is_thread_safe()` can reset it. For the last two rows, use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) to observe the separate field requests at the selected ordinal and compare live slots before ending the fixture. The direct record cases inspect the failed destination before destruction, unlike PF-88-10/11 which observe the outer report after its temporary goes out of scope.

| ID | Case | Expected outcome |
|---|---|---|
| PSF-01 | Schema public lock | Assert the exact injected status, a false acquisition flag, and matching `get_error()`. |
| PSF-02 | Schema add_rule | Let the temporary path copy succeed, then fail the enabled schema lock. Require the exact status, unchanged rules and released staged path. |
| PSF-03 | Schema validate with schema lock failure | Use an initialized nonsynchronized report and document with a valid root. The report resets successfully before the schema lock fails. Assert the exact status and no rule diagnostics. |
| PSF-04 | Schema validate with report reset failure | Enable the report mutex only. Seed a diagnostic, then fail its reset lock. Assert the returned schema status and unchanged report. |
| PSF-05 | Report public lock | Assert the exact injected status, a false acquisition flag, and matching `get_error()`. |
| PSF-06 | Report reset | Seed an invalid report and existing diagnostic. Assert the exact injected status, old validity and unchanged diagnostics. |
| PSF-07 | Report mark_valid | Start invalid, then fail the lock and capture `get_error()` before reading validity. Require the injected error and unchanged validity. |
| PSF-08 | Report mark_invalid | Start valid, then fail the lock and capture `get_error()` before reading validity. Require the injected error and unchanged validity. |
| PSF-09 | Report valid | Start valid, then fail the lock. Assert false and the exact `get_error()` status before clearing injection and confirming true. |
| PSF-10 | Report add_error | Allow both temporary copies before the scoped lock failure. Assert the exact error, no append, released temporary strings, and successful retry. |
| PSF-11 | Validation error record first copy failure | With live short path/message source fields and an empty destination, fail only the first nonempty string growth. Assert exact error and no live destination field or allocation. |
| PSF-12 | Validation error record second copy failure | Let the destination path allocation succeed and deny only the message request. Require `FT_ERR_NO_MEMORY`, both destination strings inactive, immediate release of the acquired path before object destruction, and a clean retry. The record's current initializer returns at the failed message copy without undoing the path. This assertion requires a rollback correction. |

**Count.** 40 lifecycle cases and 12 ordinary cases. Two of the ordinary cases exercise the direct value record copy under failure.
