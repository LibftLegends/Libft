# ft_string mutation lifecycle guards

Windows verification on 2026-12-19 covered 27 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#cpp_string_mutation_guards-27) lists their IDs and registrations and supersedes their original missing labels below.

Match the exact call against [the implementation](../../Modules/CPP_class/cpp_class_string_methods.cpp), [existing abort bodies](../../Test/Test/test_cpp_class_string_lifecycle_abort.cpp) and the existing [copy/move matrix](cpp_string_lifecycle.md). Each row is one public call on a real object or a real pair of objects. U is default-constructed. D is explicitly initialized and destroyed before the target call. The other object, when present, stays live. Reuse the native child abort harness and check that the target guard produces SIGABRT and a string method diagnostic. Do not construct an object by casting zeroed storage.

| ID | Invalid state | Target operation and fixture |
|---|---|---|
| CSG-01 | D | `append('x')`. The current U body invokes this overload and remains covered. |
| CSG-02 | U | `append("x")` through the C-string overload. |
| CSG-03 | D | `append("x")` through the C-string overload. |
| CSG-04 | U | `append(static_cast<const char *>(ft_nullptr))`. The current overload rejects null before checking lifecycle. The inactive owner must abort first. |
| CSG-05 | D | `append(static_cast<const char *>(ft_nullptr))`. The inactive owner must abort first. |
| CSG-06 | U | `append("x", 1)` through the counted overload. |
| CSG-07 | D | `append("x", 1)` through the counted overload. |
| CSG-08 | U | `append(const ft_string &)` on the receiver, with a live source. |
| CSG-09 | D | `append(const ft_string &)` on the receiver, with a live source. |
| CSG-10 | U | `append(const ft_string &)` with this source state and a live receiver. |
| CSG-11 | D | `append(const ft_string &)` with this source state and a live receiver. |
| CSG-12 | U | `assign(3, 'x')` through the fill overload. |
| CSG-13 | D | `assign(3, 'x')` through the fill overload. |
| CSG-14 | U | `assign("x", 1)` through the counted overload. |
| CSG-15 | D | `assign("x", 1)` through the counted overload. |
| CSG-16 | U | `assign(const ft_string &)` on the receiver, with a live source. |
| CSG-17 | D | `assign(const ft_string &)` on the receiver, with a live source. |
| CSG-18 | U | `assign(const ft_string &)` with this source state and a live receiver. |
| CSG-19 | D | `assign(const ft_string &)` with this source state and a live receiver. |
| CSG-20 | U | `clear()` on the receiver. |
| CSG-21 | D | `clear()` on the receiver. |
| CSG-22 | U | `erase(0, 1)` on the receiver. |
| CSG-23 | D | `erase(0, 1)` on the receiver. |
| CSG-24 | U | `resize_length(2)` on the receiver. |
| CSG-25 | D | `resize_length(2)` on the receiver. |
| CSG-26 | U | `push_back('x')` on the receiver. This public wrapper delegates to append. |
| CSG-27 | D | `push_back('x')` on the receiver. This public wrapper delegates to append. |

The invalid-source tests cover append and assign operations, which require live values. Explicit copy and move initialization separately allow a destroyed source to propagate a destroyed result.

**27 missing lifecycle registrations.**
