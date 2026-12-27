# Parser DOM operation lock failures

[Parser DOM operations draft registrations](parser_dom_drafts.md) are awaiting compilation and execution. The original audit follows.

The [node](../../Modules/Parser/parser_dom_node.cpp) and [document](../../Modules/Parser/parser_dom_document.cpp) implementations acquire their optional recursive mutex before the calls below. The registered Parser [DOM tests](../../Test/Test/test_parser_dom.cpp) cover ordinary operations and selected allocation failures. None forces these operation locks to fail.

Use an initialized node or document with safety enabled and real valid contents. Set `pt_recursive_mutex_lock_override_error_code` around one operation. Restore it before checking retained state, releasing resources, or retrying. Where an unadopted node would transfer on success, keep its owning fixture until that success is verified.

| ID | Independent test |
|---|---|
| PDL-01 | Node `lock()` returns the exact error with its caller's seeded acquisition flag reset to false. |
| PDL-02 | Node `get_type()` returns the null-kind fallback while the original live type survives. |
| PDL-03 | Node `set_type()` makes no update. Verify old and later retried types. |
| PDL-04 | Node `set_name(ft_string)` returns the lock error without replacing the name. |
| PDL-05 | Node `set_name(const char *)` receives a valid name, reaches the lock, and preserves the existing name on failure. |
| PDL-06 | Node `set_value(ft_string)` returns the lock error and retains the old value. |
| PDL-07 | Node `set_value(const char *)` receives valid text and retains the old value when the lock fails. |
| PDL-08 | Node `add_child()` fails the lock before adoption. Verify the child's caller ownership and unchanged children, then retry. |
| PDL-09 | Node `add_attribute(ft_string, ft_string)` fails the lock before touching either attribute vector. |
| PDL-10 | Node `add_attribute(const char *, const char *)` fails the lock with valid arguments and leaves key and value storage unchanged. |
| PDL-11 | Node `has_attribute()` reports the false fallback for an existing key during the scoped failure, then reports true after reset. |
| PDL-12 | Node `get_attribute()` returns null before allocating a copy of the value. Confirm successful lookup and release of the returned copy after reset. |
| PDL-13 | Node `find_child(ft_string)` returns null on lock failure, then resolves the same live child on retry. |
| PDL-14 | Node `find_child(const char *, length)` selects the same failure through the counted overload and verifies healthy retry. |
| PDL-15 | Document `lock()` returns the exact injected error and clears a seeded acquisition flag. |
| PDL-16 | Document `get_root()` returns null on lock failure, then exposes the original root on retry. |
| PDL-17 | Document `replace_root()` returns the injected error without taking ownership of a detached root or disposing of the current root. |
| PDL-18 | Document `set_root()` preserves the old root and leaves the candidate caller-owned when its delegated lock fails. Check the void wrapper independently of PDL-17. |
| PDL-19 | Document `clear()` retains the root when the delegated lock fails, then clears and releases it after reset. |

Reference getters for name, value, children, and attribute vectors do not take a lock. Their borrowed access needs a lifetime and synchronization boundary across subsequent mutations. The above cases establish single-operation outcomes using valid singly owned nodes.

**Count.** 19 ordinary cases.
