# Parser schema validation branch cases

[Parser schemas and reports draft registrations](parser_schema_drafts.md) are awaiting compilation and execution. The original audit follows.

These two ordinary cases use [the schema implementation](../../Modules/Parser/parser_dom_schema.cpp) and existing [DOM fixtures](../../Test/Test/test_parser_dom.cpp). Existing tests cover required absence, a mismatched type, report reuse and validation success.

| ID | Independent test | Expected result |
|---|---|---|
| PSR-01 | Validate a document with a live root and an optional rule for an absent path. | `FT_ERR_SUCCESS`, a valid report and no diagnostics. |
| PSR-02 | Validate an initialized document with no root. | `FT_ERR_SUCCESS`, an invalid report and exactly one diagnostic with path `<root>` and message `Document has no root node`. |

Direct value record cases are listed independently in [schema and report lifecycle cases](parser_schema_lifecycle_atomic_cases.md). Record fault cases and public receiver guards are in [schema method cases](parser_schema_method_cases.md).

**Count.** Two ordinary cases.
