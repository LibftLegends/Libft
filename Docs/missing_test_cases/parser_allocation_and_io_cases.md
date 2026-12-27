# Parser allocation and partial I/O cases

[Parser allocation and partial writes draft registrations](parser_allocation_drafts.md) are awaiting compilation and execution. The original audit follows.

This specification replaces the selected allocation and file-sink proposals in [parser_followup.md](parser_followup.md). The original PAR-88 and PAR-89 entries retain only their unresolved scope. The existing [DOM tests](../../Test/Test/test_parser_dom.cpp) assert later attribute-value vector growth failure and temporary diagnostic message allocation failure. The [backend tests](../../Test/Test/test_parser_document_backend.cpp) assert real file round-trip and read-buffer allocation failure. The cases below reach separate operations or failure stages.

## Allocation selection and cleanup

Use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) for exact callback ordinals. With its backend active, `cma_realloc(nullptr, size)` routes through the ordinary **allocate** callback. Growing a live CMA-owned string buffer routes through **reallocate**. Create any backing storage targeted by reallocation while the controller is active. Set the one-shot failure after all fixture setup. Record callback counts and live slots before the operation and before controller cleanup. Compare the failure-state slot count with the pre-call baseline, restore injection before retry, and destroy owners before ending the controller.

`ft_string::initialize(const ft_string&)` allocates `source._capacity + 1` directly. `ft_string::assign(const ft_string&)` grows to `source.size() + 1` bytes including the terminator. Character-pointer assignment computes doubled capacity for a small nonempty input that exceeds the existing buffer. Match the specific overload and verify growth is needed. Allocator-limit rejection in `cma_realloc` takes place before the test backend. It cannot provide the controller witness described here.

| ID | Call and exact failing operation | Failure and retry assertions |
|---|---|---|
| PF-88-01 | `get_attribute` on an existing key. Fail the first ordinary allocation, the returned `ft_string` wrapper. | Null result; existing attribute unchanged; ordinary attempt delta 1; uncapped retry returns the saved value. |
| PF-88-02 | `get_attribute` on an existing key with a nonempty value. Fail the second ordinary allocation. The wrapper succeeds and its empty string initialization allocates nothing. Copy assignment then allocates the stored value's capacity plus one. | Null result; ordinary attempt delta 2; partial wrapper released before controller cleanup; retry returns the stored value. |
| PF-88-03 | `set_name(const char*)` with an existing short backing buffer and a longer replacement. Fail the first reallocation. | `FT_ERR_NO_MEMORY`; saved name and its buffer remain; retry stores replacement. |
| PF-88-04 | `set_value(const char*)` with an existing short backing buffer and a longer replacement. Fail the first reallocation. | `FT_ERR_NO_MEMORY`; saved value and its buffer remain; retry stores replacement. |
| PF-88-05 | `add_attribute(const char*, const char*)` with a new nonempty key. Fail the first ordinary allocation while initializing the key buffer. | `FT_ERR_NO_MEMORY`; neither vector changes; retry inserts one pair. |
| PF-88-06 | Same public overload with another new key. Fail the second ordinary allocation while initializing its value buffer. | `FT_ERR_NO_MEMORY`; the temporary key is released and neither vector changes; retry inserts one pair. |
| PF-88-07 | `add_child` when all eight inline slots are used. Assert capacity and size before injection, then fail the first ordinary allocation for sixteen child pointers. | `FT_ERR_NO_MEMORY`; parent retains the original eight children; caller still owns the ninth. Retry and release caller ownership only after successful insertion. Each heap child has one owner throughout. |
| PF-88-08 | `add_rule` with a nonempty `ft_string` path. Fail the first ordinary allocation, the path copy. | `FT_ERR_NO_MEMORY`; rules and original entries unchanged; retry appends one. |
| PF-88-09 | `add_rule` with eight present rules. Fail the second ordinary allocation after the temporary rule path copy. | `FT_ERR_NO_MEMORY`; vector size and capacity unchanged; temporary path released; retry copies the rule and grows the vector. |
| PF-88-10 | `add_error` with a prior diagnostic, a nonempty path, and a nonempty message. Fail the first ordinary allocation, the new path copy. | `FT_ERR_NO_MEMORY`; prior diagnostic remains; retry adds one. |
| PF-88-11 | `add_error` with a prior diagnostic. Fail the second ordinary allocation, after path copy and at message copy. | `FT_ERR_NO_MEMORY`; temporary path released; prior diagnostic remains; retry adds one. Capture `get_error()` before `errors()` resets the diagnostic. |
| PF-88-12 | `add_error` with eight existing diagnostics. Fail the third ordinary allocation, after both staged field copies. | `FT_ERR_NO_MEMORY`; vector size and capacity and all prior entries unchanged; both temporaries released; retry appends one. |
| PF-88-13 | Insert a new nonempty attribute through the character-pointer overload when the key vector is full and the value vector has room. Fail ordinary allocation three, at key-vector growth. | `FT_ERR_NO_MEMORY`; both vectors retain prior paired entries; neither temporary string survives; retry adds one pair. |
| PF-88-14 | `set_name(const ft_string&)` with a longer initialized source string and an owned destination buffer. Fail the first reallocation at the destination backing buffer. | `FT_ERR_NO_MEMORY`; source and saved node name unchanged; retry updates the name. |
| PF-88-15 | `set_value(const ft_string&)` with a longer initialized source string and an owned destination buffer. Fail the first reallocation at the destination backing buffer. | `FT_ERR_NO_MEMORY`; source and saved node value unchanged; retry updates the value. |
| PF-88-16 | `add_attribute(const ft_string&, const ft_string&)` with a new nonempty key. Fail the first ordinary allocation, at key copy. | `FT_ERR_NO_MEMORY`; sources and existing vector pairs unchanged; retry inserts one pair. |
| PF-88-17 | Same `ft_string` overload, with a different unused key. Fail the second ordinary allocation, at value copy. | `FT_ERR_NO_MEMORY`; original fields unchanged; temporary key is released; retry inserts one pair. |
| PF-88-18 | Replace an existing attribute through `add_attribute(const char*, const char*)` with a value that needs a larger backing buffer. Fail the first reallocation. | `FT_ERR_NO_MEMORY`; the original key, value, and vector sizes stay intact; retry updates that value without adding a key. |

For PF-88-03/04/14/15/18, assert one reallocation attempt and zero ordinary allocation attempts in the isolated call. For PF-88-07/09/12/13, assert the selected vector is full before injection and verify the specified ordinary callback count. For all cases, check the exact status before calling a subsequent query that may reset an error field. The operation targets follow [the node implementation](../../Modules/Parser/parser_dom_node.cpp), [schema](../../Modules/Parser/parser_dom_schema.cpp), [validation report](../../Modules/Parser/parser_dom_validation_report.cpp), and [vector growth order](../../Modules/Template/vector.hpp).

The `ft_string` overload of attribute replacement follows a different path. In source, copy assignment destroys an initialized destination's previous value before allocating the replacement. Record preservation on that path as a correctness issue requiring a separate fix and regression specification. The character-pointer case above exercises the assignment path that retains the old buffer when reallocation fails.

## File sink partial writes

[The sink](../../Modules/Parser/parser_document_backend.cpp) opens a real test-owned regular file and calls `su_write`. The hook replaces the underlying write, so exact hook calls and the returned status are the oracles for the injected operation. Use three input bytes and reset the hook before asserting results or running an unhooked retry. A fake positive write return does not imply bytes were stored.

| ID | Hook sequence | Expected outcome |
|---|---|---|
| PF-89-01 | Return one for remaining counts 3, 2, and 1. Capture the input pointer progression. | `FT_ERR_SUCCESS`, three calls with the same descriptor, and advancing byte offsets 0, 1, and 2. |
| PF-89-02 | Return zero on the first write with `errno` clear. | `FT_ERR_IO` and exactly one hook call. An unhooked retry writes the full three bytes. |
| PF-89-03 | Return one on the first write, then return `-1` with `errno = EIO`. | `FT_ERR_IO` after exactly two calls with requested sizes 3 and 2. A normal retry writes all three bytes. The sink opens with truncation, so there is no prior-file preservation assertion. |

These are **21 individual ordinary cases**. PAR-88 stays open for the unresolved allocation paths and the replacement issue. PAR-89 stays open for the read side. This source review exercised neither runtime hooks nor native filesystem operations.
