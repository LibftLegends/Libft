# Parser lifecycle-class argument cases

[Parser argument guards draft registrations](parser_argument_drafts.md) are awaiting compilation and execution. The original audit follows.

The caller initializes lifecycle-class inputs and ordinary output arguments before passing them to Parser. The tests verify the required abort when a live argument is in U (default uninitialized) or D (explicitly destroyed). The receiving object and every other lifecycle argument remain initialized. A guard may be centralized in a delegated operation if it always runs on the target path before side effects. These cases are separate from the receiver checks in [the broader Parser review](parser_module_review.md).

Use the [native lifecycle child fixture](errno_diagnostic_cases.md) with actual C++ objects and ordinary valid data. Check the state and diagnostic for the guard that handles the argument. Use an initialized sibling fixture to check that the method can succeed. For paths that currently do work before checking the invalid argument, verify the corrected ordering with the scoped operation observer as applicable. Ordinary nullable pointers retain their documented null behavior. Copy/move sources follow the separate destroyed-state propagation contract in [AGENTS.md](../../AGENTS.md). For example, an internal string copy initializer allowing D does not by itself validate a path argument to `add_rule`.

| ID | Public entry point | Argument state | Fixture and required result |
|---|---|---|---|
| PAR-ARG-01U | `ft_dom_node::add_child` | `child` in U | Use a detached, live heap node in the selected lifecycle state. Check the guard before adoption into an initialized parent. |
| PAR-ARG-01D | `ft_dom_node::add_child` | `child` in D | Use a detached, live heap node in the selected lifecycle state. Check the guard before adoption into an initialized parent. |
| PAR-ARG-02U | `ft_dom_document::replace_root` | `root` in U | Use a non-null detached root with a different initialized root already installed. Check the guard before transfer or release of the original root. |
| PAR-ARG-02D | `ft_dom_document::replace_root` | `root` in D | Use a non-null detached root with a different initialized root already installed. Check the guard before transfer or release of the original root. |
| PAR-ARG-03U | `ft_dom_document::set_root` | `root` in U | Use the same ownership fixture through the void public wrapper. Check the delegated guard independently. |
| PAR-ARG-03D | `ft_dom_document::set_root` | `root` in D | Use the same ownership fixture through the void public wrapper. Check the delegated guard independently. |
| PAR-ARG-04U | `ft_dom_node::set_name(const ft_string &)` | `name` in U | Use an initialized node with a prior name. The existing strict string assignment can supply the argument guard. |
| PAR-ARG-04D | `ft_dom_node::set_name(const ft_string &)` | `name` in D | Use an initialized node with a prior name. The existing strict string assignment can supply the argument guard. |
| PAR-ARG-05U | `ft_dom_node::set_value(const ft_string &)` | `value` in U | Use an initialized node with a prior value. The existing strict string assignment can supply the argument guard. |
| PAR-ARG-05D | `ft_dom_node::set_value(const ft_string &)` | `value` in D | Use an initialized node with a prior value. The existing strict string assignment can supply the argument guard. |
| PAR-ARG-06U | `ft_dom_node::add_attribute(const ft_string &, const ft_string &)` | `key` in U | Use an initialized value and an empty attribute list. Require a guard even if the lookup has no existing keys to compare. |
| PAR-ARG-06D | `ft_dom_node::add_attribute(const ft_string &, const ft_string &)` | `key` in D | Use an initialized value and an empty attribute list. Require a guard even if the lookup has no existing keys to compare. |
| PAR-ARG-07U | `ft_dom_node::add_attribute(const ft_string &, const ft_string &)` | `value` in U | Use an initialized key and an empty attribute list. Require a guard before copying or appending the pair. |
| PAR-ARG-07D | `ft_dom_node::add_attribute(const ft_string &, const ft_string &)` | `value` in D | Use an initialized key and an empty attribute list. Require a guard before copying or appending the pair. |
| PAR-ARG-08U | `ft_dom_node::has_attribute` | `key` in U | Use an initialized node with no attributes. The missing key search must not bypass argument validation. |
| PAR-ARG-08D | `ft_dom_node::has_attribute` | `key` in D | Use an initialized node with no attributes. The missing key search must not bypass argument validation. |
| PAR-ARG-09U | `ft_dom_node::get_attribute` | `key` in U | Use an initialized node with no attributes. Require abort before returning an allocated empty result. |
| PAR-ARG-09D | `ft_dom_node::get_attribute` | `key` in D | Use an initialized node with no attributes. Require abort before returning an allocated empty result. |
| PAR-ARG-10U | `ft_dom_node::find_child(const ft_string &)` | `name` in U | Use an initialized parent with no children. Require abort even if the comparison loop runs zero times. |
| PAR-ARG-10D | `ft_dom_node::find_child(const ft_string &)` | `name` in D | Use an initialized parent with no children. Require abort even if the comparison loop runs zero times. |
| PAR-ARG-11U | `ft_dom_schema::validate` | `document` in U | Use an initialized schema and a valid populated report. Require rejection of the invalid document before the report is reset. |
| PAR-ARG-11D | `ft_dom_schema::validate` | `document` in D | Use an initialized schema and a valid populated report. Require rejection of the invalid document before the report is reset. |
| PAR-ARG-12U | `ft_dom_schema::validate` | `report` in U | Use an initialized schema and an initialized document with a valid root. The existing report reset guard can supply the required abort. |
| PAR-ARG-12D | `ft_dom_schema::validate` | `report` in D | Use an initialized schema and an initialized document with a valid root. The existing report reset guard can supply the required abort. |
| PAR-ARG-13U | `ft_dom_schema::add_rule` | `path` in U | Use an initialized schema and a valid type. Require a guard for the ordinary path argument before rule construction. |
| PAR-ARG-13D | `ft_dom_schema::add_rule` | `path` in D | Use an initialized schema and a valid type. Require a guard for the ordinary path argument before rule construction. |
| PAR-ARG-14U | `ft_dom_validation_report::add_error` | `path` in U | Use an initialized report and initialized message. Require a guard before copying the path. |
| PAR-ARG-14D | `ft_dom_validation_report::add_error` | `path` in D | Use an initialized report and initialized message. Require a guard before copying the path. |
| PAR-ARG-15U | `ft_dom_validation_report::add_error` | `message` in U | Use an initialized report and initialized path. Require a guard before copying either field for the new diagnostic. |
| PAR-ARG-15D | `ft_dom_validation_report::add_error` | `message` in D | Use an initialized report and initialized path. Require a guard before copying either field for the new diagnostic. |
| PAR-ARG-16U | `ft_dom_find_path` | `root` in U | Pass a live non-null root and an initialized empty path. Require abort even though traversal of an empty path would otherwise return the root directly. |
| PAR-ARG-16D | `ft_dom_find_path` | `root` in D | Pass a live non-null root and an initialized empty path. Require abort even though traversal of an empty path would otherwise return the root directly. |
| PAR-ARG-17U | `ft_dom_find_path` | `path` in U | Pass an initialized root and a valid output address. The existing guarded string access can supply the required abort. |
| PAR-ARG-17D | `ft_dom_find_path` | `path` in D | Pass an initialized root and a valid output address. The existing guarded string access can supply the required abort. |
| PAR-ARG-18U | `ft_file_document_source::read_all` | `output` in U | Use a configured source and a private ordinary regular file. Require abort before opening or implicitly initializing the output. |
| PAR-ARG-18D | `ft_file_document_source::read_all` | `output` in D | Use a configured source and a private ordinary regular file. Require abort before opening or implicitly initializing the output. |
| PAR-ARG-19U | `ft_memory_document_source::read_all` | `output` in U | Use an initialized source with valid nonempty bytes. The existing guarded assignment can supply the required abort. |
| PAR-ARG-19D | `ft_memory_document_source::read_all` | `output` in D | Use an initialized source with valid nonempty bytes. The existing guarded assignment can supply the required abort. |
| PAR-ARG-20U | `ft_http_document_source::read_all` | `output` in U | Use the compile-time fixture transport and valid endpoint. Require abort before transport and implicit output initialization. No live endpoint is involved. |
| PAR-ARG-20D | `ft_http_document_source::read_all` | `output` in D | Use the compile-time fixture transport and valid endpoint. Require abort before transport and implicit output initialization. No live endpoint is involved. |
| PAR-ARG-21U | `ft_memory_document_sink::set_storage` | `storage` in U | Pass a non-null, live string in the selected state. Require abort before borrowing it. Keep the existing meaning of a null storage pointer. |
| PAR-ARG-21D | `ft_memory_document_sink::set_storage` | `storage` in D | Pass a non-null, live string in the selected state. Require abort before borrowing it. Keep the existing meaning of a null storage pointer. |
| PAR-ARG-22D | `ft_memory_document_sink::write_all` | Attached `storage` in D | Attach a live initialized string, then explicitly destroy the string without ending its C++ lifetime. Require abort on a small valid write. The existing guarded assignment can supply the required abort. |

### Source findings

The four `validate` argument cases are separate from the schema receiver checks. PAR-ARG-11U and PAR-ARG-11D require the document guard before `report.reset()`. PAR-ARG-12U and PAR-ARG-12D pass a valid document and isolate the report guard. An existing guard can satisfy a case only when the test reaches it on the target path.

- Ownership functions accept non-null nodes without checking their lifecycle state before storing them. A report can also be reset before `validate` discovers an invalid document. [Document ownership](../../Modules/Parser/parser_dom_document.cpp), [schema validation](../../Modules/Parser/parser_dom_schema.cpp)
- Several name/key lookups only touch the input on a match attempt. The empty-container cases require the guard without depending on data already in the tree. [DOM node operations](../../Modules/Parser/parser_dom_node.cpp)
- Memory reads already reach a strict string assignment. File and HTTP reads use buffer adoption or move and currently accept an inactive output, even though the same backend interface also has stricter implementations. The new cases require consistent validation at the public transfer boundary. General string move and buffer-adoption contracts keep their separate roles. [Document backends](../../Modules/Parser/parser_document_backend.cpp)
- Record copy/move overloads and the routines that intentionally initialize destinations are tracked by the record lifecycle ledgers. Their destination state rules differ from ordinary write-into-initialized-output arguments. [Schema and report lifecycle](parser_schema_lifecycle_atomic_cases.md)

**Count.** 43 additional lifecycle cases. Native execution and the identified guard corrections are pending.
