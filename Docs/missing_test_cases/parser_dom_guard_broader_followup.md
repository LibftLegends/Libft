# Parser DOM public lifecycle cases

[Parser DOM operations draft registrations](parser_dom_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#parser_dom_guard_broader_followup-70) lists 70 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Source and body evidence comes from [node implementation](../../Modules/Parser/parser_dom_node.cpp), [document implementation](../../Modules/Parser/parser_dom_document.cpp), [DOM tests](../../Test/Test/test_parser_dom.cpp), and [YAML tests using the DOM](../../Test/Test/test_yaml.cpp). U means constructed and uninitialized, D means explicitly destroyed with the C++ owner still alive, and I means initialized. Each ID is one independently registered case.

## Guarded entry points

Use a real owner in the [native lifecycle child fixture](errno_diagnostic_cases.md). For D, initialize and explicitly destroy it, then call the method in the row. Prepare valid initialized string arguments and heap-owned node arguments before invoking a guard. Unexpected return must be distinguishable from the expected termination. Check the lifecycle state and exact diagnostic method. For a forwarding entry point, expect the method named by its implementation guard.

| ID | Receiver state | Public call under test | Diagnostic method |
|---|---|---|---|
| PDN-G01U | U | `ft_dom_node::enable_thread_safety()` | `ft_dom_node::enable_thread_safety` |
| PDN-G01D | D | `ft_dom_node::enable_thread_safety()` | `ft_dom_node::enable_thread_safety` |
| PDN-G02U | U | `ft_dom_node::lock(&lock_acquired)` | `ft_dom_node::lock` |
| PDN-G02D | D | `ft_dom_node::lock(&lock_acquired)` | `ft_dom_node::lock` |
| PDN-G03U | U | `ft_dom_node::unlock(FT_FALSE)` | `ft_dom_node::unlock` |
| PDN-G03D | D | `ft_dom_node::unlock(FT_FALSE)` | `ft_dom_node::unlock` |
| PDN-G04U | U | `ft_dom_node::set_type(FT_DOM_NODE_NULL)` | `ft_dom_node::set_type` |
| PDN-G04D | D | `ft_dom_node::set_type(FT_DOM_NODE_NULL)` | `ft_dom_node::set_type` |
| PDN-G05U | U | `ft_dom_node::set_name(name_string)` | `ft_dom_node::set_name(ft_string)` |
| PDN-G05D | D | `ft_dom_node::set_name(name_string)` | `ft_dom_node::set_name(ft_string)` |
| PDN-G06U | U | `ft_dom_node::set_name("node")` | `ft_dom_node::set_name(const char *)` |
| PDN-G06D | D | `ft_dom_node::set_name("node")` | `ft_dom_node::set_name(const char *)` |
| PDN-G07U | U | `ft_dom_node::get_name()` | `ft_dom_node::get_name` |
| PDN-G07D | D | `ft_dom_node::get_name()` | `ft_dom_node::get_name` |
| PDN-G08U | U | `ft_dom_node::set_value(value_string)` | `ft_dom_node::set_value(ft_string)` |
| PDN-G08D | D | `ft_dom_node::set_value(value_string)` | `ft_dom_node::set_value(ft_string)` |
| PDN-G09U | U | `ft_dom_node::set_value("value")` | `ft_dom_node::set_value(const char *)` |
| PDN-G09D | D | `ft_dom_node::set_value("value")` | `ft_dom_node::set_value(const char *)` |
| PDN-G10U | U | `ft_dom_node::get_value()` | `ft_dom_node::get_value` |
| PDN-G10D | D | `ft_dom_node::get_value()` | `ft_dom_node::get_value` |
| PDN-G11U | U | `ft_dom_node::add_child(child)` | `ft_dom_node::add_child` |
| PDN-G11D | D | `ft_dom_node::add_child(child)` | `ft_dom_node::add_child` |
| PDN-G12U | U | `ft_dom_node::get_children()` | `ft_dom_node::get_children` |
| PDN-G12D | D | `ft_dom_node::get_children()` | `ft_dom_node::get_children` |
| PDN-G13U | U | `ft_dom_node::add_attribute(key_string, value_string)` | `ft_dom_node::add_attribute(ft_string,ft_string)` |
| PDN-G13D | D | `ft_dom_node::add_attribute(key_string, value_string)` | `ft_dom_node::add_attribute(ft_string,ft_string)` |
| PDN-G14U | U | `ft_dom_node::add_attribute("name", "value")` | `ft_dom_node::add_attribute(const char *,const char *)` |
| PDN-G14D | D | `ft_dom_node::add_attribute("name", "value")` | `ft_dom_node::add_attribute(const char *,const char *)` |
| PDN-G15U | U | `ft_dom_node::has_attribute(key_string)` | `ft_dom_node::has_attribute` |
| PDN-G15D | D | `ft_dom_node::has_attribute(key_string)` | `ft_dom_node::has_attribute` |
| PDN-G16U | U | `ft_dom_node::get_attribute(key_string)` | `ft_dom_node::get_attribute` |
| PDN-G16D | D | `ft_dom_node::get_attribute(key_string)` | `ft_dom_node::get_attribute` |
| PDN-G17U | U | `ft_dom_node::get_attribute_keys()` | `ft_dom_node::get_attribute_keys` |
| PDN-G17D | D | `ft_dom_node::get_attribute_keys()` | `ft_dom_node::get_attribute_keys` |
| PDN-G18U | U | `ft_dom_node::get_attribute_values()` | `ft_dom_node::get_attribute_values` |
| PDN-G18D | D | `ft_dom_node::get_attribute_values()` | `ft_dom_node::get_attribute_values` |
| PDN-G19U | U | `ft_dom_node::find_child(name_string)` | `ft_dom_node::find_child` |
| PDN-G19D | D | `ft_dom_node::find_child(name_string)` | `ft_dom_node::find_child` |
| PDN-G20U | U | `ft_dom_node::find_child("node", 4)` | `ft_dom_node::find_child` |
| PDN-G20D | D | `ft_dom_node::find_child("node", 4)` | `ft_dom_node::find_child` |
| PDD-G01U | U | `ft_dom_document::enable_thread_safety()` | `ft_dom_document::enable_thread_safety` |
| PDD-G01D | D | `ft_dom_document::enable_thread_safety()` | `ft_dom_document::enable_thread_safety` |
| PDD-G02U | U | `ft_dom_document::lock(&lock_acquired)` | `ft_dom_document::lock` |
| PDD-G02D | D | `ft_dom_document::lock(&lock_acquired)` | `ft_dom_document::lock` |
| PDD-G03U | U | `ft_dom_document::unlock(FT_FALSE)` | `ft_dom_document::unlock` |
| PDD-G03D | D | `ft_dom_document::unlock(FT_FALSE)` | `ft_dom_document::unlock` |
| PDD-G04U | U | `ft_dom_document::replace_root(root)` | `ft_dom_document::replace_root` |
| PDD-G04D | D | `ft_dom_document::replace_root(root)` | `ft_dom_document::replace_root` |
| PDD-G05U | U | `ft_dom_document::set_root(root)` | `ft_dom_document::replace_root` |
| PDD-G05D | D | `ft_dom_document::set_root(root)` | `ft_dom_document::replace_root` |
| PDD-G06U | U | `ft_dom_document::clear()` | `ft_dom_document::replace_root` |
| PDD-G06D | D | `ft_dom_document::clear()` | `ft_dom_document::replace_root` |

Node `get_type()` in U and D already has PR-L01 and PF-G01. Document `get_root()` in U and D already has PF-G02 and PF-G03.

## Initialization and cleanup

Use the native child fixture for I-state initialization guards. For the other rows, assert observable state through the existing test visibility. For repeated enable, capture mutex identity after the first success. For repeated disable, assert the first disable also succeeds. For populated destructors, track allocations from before owner setup and through scope exit. Observe owned payload storage released and the mutex disposal using existing test seams before ending the fixture. The explicit populated teardown rows PR-TS22/23 and the explicit child-adoption cleanup row PDOM-OWN-02 remain independent. Document U destructor coverage stays in PR-L07.

| ID | Receiver state | Independent outcome |
|---|---|---|
| PDN-L01I | I | Node duplicate `initialize()` aborts with the class-qualified initialize diagnostic and the already-initialized reason. |
| PDN-L02U | U | Node `destroy()` returns success, retains the receiver state and leaves no mutex. |
| PDN-L02D | D | Node `destroy()` returns success, retains the receiver state and leaves no mutex. |
| PDN-L03U | U | Node `disable_thread_safety()` returns success, retains the receiver state and leaves no mutex. |
| PDN-L03D | D | Node `disable_thread_safety()` returns success, retains the receiver state and leaves no mutex. |
| PDN-L04U | U | Node `is_thread_safe()` returns false. |
| PDN-L04D | D | Node `is_thread_safe()` returns false. |
| PDN-L05I | I | Node second `enable_thread_safety()` returns success and retains the original mutex identity. |
| PDN-L06I | I | Node second `disable_thread_safety()` returns success and keeps the owner initialized with no mutex. |
| PDN-L07U | U | Default node reaches destructor completion without abort. |
| PDN-L07D | D | Explicitly destroyed node reaches destructor completion without abort or a second release. |
| PDN-L08I | I | Scope exit alone releases a populated thread-safe node with one adopted child. |
| PDD-L01I | I | Document duplicate `initialize()` aborts with the class-qualified initialize diagnostic and the already-initialized reason. |
| PDD-L02U | U | Document `destroy()` returns success, retains the receiver state and leaves no mutex. |
| PDD-L02D | D | Document `destroy()` returns success, retains the receiver state and leaves no mutex. |
| PDD-L03U | U | Document `disable_thread_safety()` returns success, retains the receiver state and leaves no mutex. |
| PDD-L03D | D | Document `disable_thread_safety()` returns success, retains the receiver state and leaves no mutex. |
| PDD-L04U | U | Document `is_thread_safe()` returns false. |
| PDD-L04D | D | Document `is_thread_safe()` returns false. |
| PDD-L05I | I | Document second `enable_thread_safety()` returns success and retains the original mutex identity. |
| PDD-L06I | I | Document second `disable_thread_safety()` returns success and keeps the owner initialized with no mutex. |
| PDD-L07D | D | Explicitly destroyed document reaches destructor completion without abort or a second release. |
| PDD-L08I | I | Scope exit alone releases a populated thread-safe document with one adopted root. |

**Count.** 52 method guard cases and 23 initialization or cleanup cases. All 75 are lifecycle cases. Source and registered test bodies were checked. Native execution is pending.

