# Template public header review index

The broader documentation review covers all 36 headers under `Modules/Template`. The linked reviews record direct test-body evidence, missing registrations, and unresolved source or fixture questions. Compile-only evidence is recorded separately from runtime assertions. This index adds no cases of its own.

| Headers | Review evidence |
|---|---|
| `algorithm.hpp`, `constructor.hpp`, `invoke.hpp`, `math.hpp`, `move.hpp`, `pair.hpp`, `static_cast.hpp`, `swap.hpp`, `template_concepts.hpp` | [Utility headers](template_utility_headers.md) |
| `pointer_allocation.hpp`, `shared_ptr.hpp`, `unique_ptr.hpp` | [Shared ownership](template_sharedptr_followup.md), [unique ownership](template_unique_ptr.md) and [internal allocation helpers](template_utility_headers.md#compile-only-checks) |
| `vector.hpp` | [Vector declarations and guards](template_vector.md), [fault seams](vector_remaining.md), [element construction](template_vector_followup.md) and [query and bounds reconciliation](template_container_reconciliation.md) |
| `map.hpp` | [Map declarations and guards](template_map.md) and [allocation and ownership](template_map_followup.md) |
| `unordered_map.hpp` | [Unordered map declarations](template_unordered_map.md), [lifecycle and capacity](template_unordered_map_followup.md), [lock and error reconciliation](template_container_reconciliation.md) and [nested iterators and proxy](template_unordered_map_nested_types.md) |
| `set.hpp`, `trie.hpp` | [Set](template_set.md) and [trie](template_trie.md) |
| `circular_buffer.hpp`, `deque.hpp`, `priority_queue.hpp`, `queue.hpp`, `stack.hpp` | [Circular buffer](template_circular_buffer.md), [deque](template_deque.md), [priority queue](template_priority_queue.md), [queue](template_queue.md) and [stack](template_stack.md) |
| `graph.hpp`, `matrix.hpp`, `pool.hpp` | [Graph](template_graph.md), [matrix](template_matrix.md) and [pool](template_pool.md) |
| `iterator.hpp`, `string_view.hpp` | [Standalone iterator](template_iterator.md) and [string view](template_string_view.md) |
| `optional.hpp`, `result.hpp`, `tuple.hpp`, `variant.hpp` | [Optional](template_optional.md), [result](template_result.md), [tuple](template_tuple.md) and [variant](template_variant.md) |
| `container_serialization.hpp`, `event_emitter.hpp`, `function.hpp` | [Serialization](template_container_serialization.md), [event emitter](template_event_emitter.md) and [callable wrapper](template_function.md) |
| `future.hpp`, `promise.hpp` | [Value future](template_future_value.md), [void future](template_future_void.md), [value promise](template_promise_value.md) and [void promise](template_promise_void.md) |

During implementation, resolve the documented contract mismatches and add targeted failure seams where identified. The build, child-process fixtures and native Windows execution remain pending. The broad review and case counts do not claim that open provisional outcomes have been settled.
