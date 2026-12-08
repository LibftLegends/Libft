# YAML DOM bridge broader follow-up inventory

Static native Windows source inventory only. Compared `Libft/AGENTS.md`, the manifest entry for `Modules/YAML/yaml_dom_bridge.hpp`, YAML bridge implementation and declarations, Parser DOM declarations/implementation, and the complete current YAML bridge `FT_TEST` bodies in `test_yaml.cpp` and `test_parser_dom.cpp`. No builds or tests were run and no source/test files were changed. Cases use bounded valid DOM data or ordinary invalid-input/allocation failures; no exploit or vulnerability reproduction is proposed.

## Independently runnable candidates

| ID | Status | Case | Evidence and bounded assertions |
|---|---|---|---|
| YAMLDOM-01 | MISSING | `yaml_value_to_dom(nullptr, initialized_document)` rejects null and preserves the existing root | `yaml_value_to_dom` checks the value pointer before allocation or document mutation (`Modules/YAML/yaml_dom_bridge.cpp`). Existing `test_yaml_dom_reports_failure_without_discarding_the_output` checks preservation after allocation failure, but does not exercise null input. Seed a document with a valid scalar root, call with null, assert `FT_ERR_INVALID_ARGUMENT` and the same root pointer/value. |
| YAMLDOM-02 | MISSING | `yaml_value_from_dom` returns null for an initialized document with no root | `yaml_value_from_dom` locks then passes `dom.get_root()` to `yaml_dom_build_value`; null nodes yield `ft_nullptr` (`yaml_dom_bridge.cpp`). Existing bridge tests only convert documents with roots. Initialize and clear a document, assert the returned pointer is null. |
| YAMLDOM-03a | MISSING | Reject an initialized DOM node with type `FT_DOM_NODE_NULL`. | Require a null YAML result. This public ordinary unsupported type shares the same dispatch guard as DOM elements. |
| YAMLDOM-03b | MISSING | Reject an initialized DOM node with type `FT_DOM_NODE_ELEMENT`. | Require null; this is a distinct source DOM type. |
| YAMLDOM-04 | MISSING | DOM object children with repeated names preserve occurrence order while the final value wins | DOM-to-YAML appends each child name/value through `try_add_map_item`; that API records each key occurrence and replaces/deletes an existing child on a repeated key (`yaml_dom_bridge.cpp`, `yaml_value.cpp`). Existing `test_yaml_dom_preserves_empty_types_and_repeated_key_order` tests YAML-to-DOM repeated keys, while `test_yaml_dom_bridge_round_trip` tests DOM-to-YAML with unique keys only. Build an object with `same: first`, `middle: item`, `same: last`; assert ordered key occurrences and that map lookup for `same` yields `last`. Do not retain the replaced child pointer. |
| YAMLDOM-05 | MISSING | DOM array conversion ignores child names and preserves child order | Array conversion always inserts each child as a YAML list item and does not consult the node name (`yaml_dom_bridge.cpp`). The existing YAML bridge round trip uses default list item names, so it does not distinguish name-ignoring from name-preserving behavior. Use two scalar children with distinct arbitrary names, then assert ordered scalar values and list length. |
| YAMLDOM-06 | MISSING | Deny the first nested YAML child object allocation after constructing the YAML root. | Use a known valid DOM object and the CMA backend controller. Verify the reached child allocation, release of the root, and successful conversion of the unchanged DOM after reset. |
| YAMLDOM-07 | MISSING | Fail the destination DOM replacement lock after a temporary tree was built. | Use a stage-scoped fault and a populated destination. Require exact propagated status, old root still current, and temporary DOM nodes released. |
| YAMLDOM-08 | MISSING | Fail the source DOM document lock before YAML object construction. | Enable safety on the source document, inject the known lock error, and require null with no temporary allocation and a valid retry. |

## Holds

| ID | HOLD | Boundary | Why held |
|---|---|---|---|
| YAMLDOM-H01 | HOLD | Reconstruct DOM object keys that were replaced during YAML-to-DOM conversion | YAML-to-DOM emits one DOM child for each ordered key occurrence, but for duplicate YAML keys `entries.at(key)` resolves to the current (last) mapped value. The existing test observes that repeated DOM children both hold `last`. Do not infer preservation of overwritten historical values; that information is no longer present in the YAML map. |
| YAMLDOM-H02 | HOLD | Preserve nested DOM object/array child names when converting arrays | YAML array conversion intentionally names every child `item`; converting back ignores those names. The bridge contract only promises YAML values, so testing name retention would assert a behavior it does not provide. |

## Existing overlap checked

- `test_yaml_dom_preserves_empty_types_and_repeated_key_order` covers empty YAML list/map conversion and repeated-key order on YAML-to-DOM.
- `test_yaml_dom_reports_failure_without_discarding_the_output` injects a YAML-to-DOM allocation failure and checks that the original DOM root remains intact.
- `test_yaml_dom_bridge_round_trip` covers nested object/list/scalar conversion in both directions with unique object keys and default array item names.
- `test_yaml_dom_node_retains_counted_fields_after_failed_update` tests DOM node setters, not the YAML DOM bridge.
- `yaml_document.md` marks broad DOM conversion and empty aggregates covered; the candidates above isolate bridge branches or mapping details not asserted by those existing bodies.

**Count.** Nine independently specified cases and two ownership holds. No YAML owner, parser lifecycle, or generic DOM document lifecycle cases are included.
