# JSON schema broader follow-up

[JSON schema and migrations draft registrations](json_schema_drafts.md) are awaiting compilation and execution. The original audit follows.

## Scope and evidence

Static Windows checkout inventory only. Read `Libft/AGENTS.md`, `Modules/JSon/json_schema.cpp`, `json_schema_evolution.cpp` and their headers, all JSON schema test bodies, and the JSON-specific audit notes (`json_document.md` and `json_owner_broader_followup.md`). The registered schema coverage in the checkout is the six `FT_TEST` bodies in `Test/Test/test_json_validate.cpp` (3) and `Test/Test/test_json_schema_evolution.cpp` (3). The test sources are in the test inventory; no build or test run was performed.

Existing validation coverage: ordinary required string/number success and a required missing field (`test_json_validate_schema_success`, `..._missing_field`); the 80-entry indexed path, first duplicate selection, optional missing lookup, allocation denial fallback, and number type rejection (`..._large_schema_preserves_first_duplicate_and_falls_back`). Existing evolution coverage: out-of-order registration and route gap/recovery, duplicate `from_version`, latest version, reentrant latest-version lookup from callback, a 96-step route after registry growth, and one registry CMA allocation failure with retry (`test_json_schema_migrations_index_versions_and_validate_the_route`, `..._keep_order_after_registry_growth`, `..._retries_after_allocation_failure`). The current audit docs discuss JSON document/owner behavior but contain no schema-specific test ledger; rows below concern schema validation/evolution only and do not duplicate document lifecycle rows.

## Missing independently runnable cases

| ID | Case and bounded oracle | Source evidence |
|---|---|---|
| JSC-01a | A 63-field valid schema validates through the linear path. | With the group already synchronized, observe no snapshot allocation on this boundary. |
| JSC-01b | A 64-field valid schema validates through the snapshot path. | Observe the schema snapshot allocation. Current indexed tests use 80. |
| JSC-02 | Short schema with a null field key returns false and records `FT_ERR_INVALID_ARGUMENT` on that field and schema without dereferencing the key. | Per-field default error is invalid argument and lookup is skipped for null key (`json_schema.cpp:203–205,217–227`); no such test assertion found. |
| JSC-03 | Null group returns false without changing a pre-seeded schema diagnostic. | Immediate null guard precedes schema mutex/error updates (`json_schema.cpp:164–167`); no null-group schema test found. |
| JSC-04 | Strengthen the existing required-missing body with field, schema, and group `FT_ERR_NOT_FOUND` assertions before cleanup. | The current body checks false only. |
| JSC-05 | Optional field absent in a short (linear) group returns true, leaves field/group at not found, and records schema success. | Linear lookup writes group error (`json_schema.cpp:141–161`); validation suppresses only an optional missing field (`:217–219`). Existing optional-missing assertions are on the indexed/fallback fixture. |
| JSC-06 | For an indexed schema whose snapshot allocation is denied, a required-missing field still returns the ordinary validation failure and diagnostics through linear fallback. | Snapshot returns null when `cma_malloc` fails (`json_schema.cpp:78–89`), then validation falls back to linear lookup (`:175–216`). Existing fault test checks successful optional-field fallback only. |
| JSC-07 | For an indexed schema whose snapshot allocation is denied, a present wrong-type field still returns the ordinary validation failure and diagnostics through linear fallback. | Same fallback path (`json_schema.cpp:78–89,175–216`); existing fault test does not combine fallback with type mismatch. |
| JSC-08 | Held: whether `JSON_STRING` is intended to mean no extra field-type validation. | Ordinary string input is already covered. The value representation does not establish a separate number-versus-string success contract. |
| JSE-01 | `json_get_latest_schema_version` with null output returns `FT_ERR_INVALID_POINTER`; keep an initialized name as the other input. | Null output guard (`json_schema_evolution.cpp:292–295`); no test found. |
| JSE-02a | Registration rejects an empty schema name with `FT_ERR_INVALID_ARGUMENT`. | Identifier rejects zero length (`json_schema_evolution.cpp:99–102`); no invalid-name test found. |
| JSE-02b | Apply rejects a schema identifier containing a disallowed ordinary character with `FT_ERR_INVALID_ARGUMENT` before callbacks run. | Identifier accepts only ASCII alphanumeric, `_`, `-`, `.` (`json_schema_evolution.cpp:103–115`); no invalid-name test found. |
| JSE-02c | Latest-version query rejects a schema identifier containing a disallowed ordinary character with `FT_ERR_INVALID_ARGUMENT` and preserves the output sentinel. | Same identifier validation precedes registry lookup/write (`json_schema_evolution.cpp:96–115,292–300`); no invalid-name test found. |
| JSE-03a | Registration rejects negative `from_version`; assert no latest version becomes visible. | Registration guard (`json_schema_evolution.cpp:209–210`); no argument-validation cases found. |
| JSE-03b | Registration rejects equal `from_version` and `to_version`; assert no latest version becomes visible. | Same guard (`json_schema_evolution.cpp:209–210`). |
| JSE-03c | Registration rejects decreasing `to_version`; assert no latest version becomes visible. | Same guard (`json_schema_evolution.cpp:209–210`). |
| JSE-04a | Apply with negative current version and an otherwise valid target. Require invalid argument before any callback. | First version guard. |
| JSE-04b | Apply with nonnegative current version and a smaller target. Require invalid argument before any callback. | Second version guard. |
| JSE-05 | Applying from an unregistered schema to a strictly higher version returns not found and leaves the document/callback state unchanged. | Planning reports not found when schema is absent (`json_schema_evolution.cpp:225–230`); existing missing-schema test covers latest query only. |
| JSE-06 | Apply with equal current and target versions under a unique unregistered valid schema name. Require success and zero callbacks. | Equality early return precedes registry access, after validating the identifier. |
| JSE-07 | One callback returns a chosen ordinary nonzero error; apply returns that exact error and stops before invoking the next step. | Callback loop returns immediately on non-success (`json_schema_evolution.cpp:281–288`); current callbacks all return success. |
| JSE-08a | Route ending at an intermediate registered version succeeds and invokes only the steps up to that target. | Planner follows version edges until target (`json_schema_evolution.cpp:231–242`); existing tests cover full route, not successful prefix. |
| JSE-08b | Target beyond the registered latest version returns not found without partial execution. | Planner checks target against latest before traversing. |
| JSE-09 | Register valid increasing versions with an empty callback. Require invalid argument and no visible registration. | Separate callback predicate in the registration guard. |
| JSE-10 | Register a valid nine-step route, warm registry lock ownership, then deny growth of the local migration plan on the ninth planned step. Require no callbacks, exact no-memory status, and valid retry. | Only plan-vector growth allocates before callback copies once the registry and fixtures are prepared. Confirm the request is for 16 plan entries. |
| JSE-11 | Warm the registry with a valid name, then inject failure when the latest-version query tries to lock its mutex. Require the exact injected status, unchanged output sentinel, and valid retry. | Uses the existing recursive-mutex lock override on the already-published registry mutex. |

Prepare mutexes for the schema, all fields, and the group before observing the JSC-01a/b allocation distinction. For JSC-06/07, prepare the same mutexes, verify that the group is nonempty, and fail only the snapshot allocation so later field checks cannot be masked by a failed mutex allocation. Verify the selected request and the field/schema diagnostics immediately after validation.

**Count.** 24 ordinary cases, one existing-body correction (JSC-04), and one held string-type policy (JSC-08).

## Holds

- Registry mutex first-time initialization is held and the latest-version lock failure is JSE-11: source has native nothrow mutex-object allocation and mutex initialization/lock branches (`json_schema_evolution.cpp:72–94`), but this static inventory did not establish a deterministic test seam for those failures.
- Migration callback-copy allocation failure and each deeper vector-growth allocation point are not counted. The existing CMA test proves one registry allocation failure/retry, and the 96-step test proves successful growth; exact distinct failure injection sites need a separately established deterministic mechanism before proposing more cases.
- No concurrency stress/race case is proposed. Registry locking and the immutable-after-registration callback source are implementation details; deterministic scheduling and a bounded observable contract were not established here.
- Do not use malformed/oversized hostile buffers or exploit-style inputs. The cases above use small valid groups, bounded field/version counts, ordinary invalid arguments, and one controlled CMA allocation denial.
