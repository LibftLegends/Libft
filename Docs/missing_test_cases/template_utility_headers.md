# Template utility header audit

[Template utility headers draft registrations](template_utility_headers_drafts.md) are awaiting compilation and execution. The original audit follows.

This pass adds 33 individual runtime cases, one existing-body correction, and six compile-only checks. The runtime cases are ordinary behavior. TPL-O14 and TPL-O24 were already credited for their covered portions, so neither changes the historical MISSING count.

## Algorithms

| ID | Independent test case |
|---|---|
| TAL-O01 | Sort an empty range with a counting comparator. Verify zero comparator calls. |
| TAL-O02 | Sort one element and verify it retains its original value. |
| TAL-O03 | Sort through an iterator with the original dereference, increment, offset and inequality operations but no `iterator_category`. Verify sorted output so the compatibility path is exercised. |
| TAL-O04 | Sort an interior subrange. Verify the sorted interior and untouched values on both sides. |
| TAL-O05 | Binary-search for the first element in a range with more than one element. |
| TAL-O06 | Binary-search for the last element in a range with more than one element. |
| TAL-O07 | Binary-search a singleton for its only element. |
| TAL-O08 | Binary-search a singleton for an absent element. |
| TAL-O09 | Shuffle an empty range. Verify the next deterministic RNG draw matches the same seed with no shuffle call. |
| TAL-O10 | Shuffle a singleton. Verify its value and that the next deterministic RNG draw remains unchanged. |
| TAL-O11 | Reverse an empty range. Use equal, dereferenceable interior iterators with adjacent sentinels to verify the operation leaves the backing sequence intact. |
| TAL-O12 | Reverse an even-length subrange. Verify the middle pair crosses and the outside values remain in place. |
| TAL-O13 | Reverse a non-random-access bidirectional range such as `std::list`. Verify the complete output order. |

`test_template_algorithm.cpp` already verifies ordinary and custom sorting, a comparison bound for large random-access input, binary-search midpoint hits and misses under both orderings, empty binary search, seeded multi-element shuffle, and odd-length and singleton reversal. `template_compile_algorithm.cpp` additionally checks constant evaluation of default binary search and reverse. Inverted and unrelated ranges have no public valid-range contract and are excluded from runnable cases.

## Pair

| ID | Independent test case |
|---|---|
| TPR-O01 | Copy-assign a distinct scalar pair into a populated destination. Verify the returned reference is the destination and both fields match the unchanged source. |
| TPR-O02 | Copy-assign a pair to itself through an alias with observable member copy assignment. Verify neither field is assigned and both retain their values. |
| TPR-O03 | Move-assign a pair to itself through an alias with observable move assignment. Verify neither member moves and both retain their values. |
| TPR-O04 | Exercise the lvalue key setter with a probe that distinguishes copy from move assignment. Verify key replacement and an unchanged source. |
| TPR-O05 | Exercise the lvalue value setter with a probe that distinguishes copy from move assignment. Verify value replacement and an unchanged source. |
| TPR-O06 | Exercise the rvalue key setter with a move-only owning probe. Verify transfer and release of the destination's prior key. |
| TPR-O07 | Exercise the rvalue value setter with a move-only owning probe. Verify transfer and release of the destination's prior value. |
| TPR-O08 | Construct a pair from a moved value that has `initialize(T&&)`, deleted copy/move constructors and no member `move`. Verify the initializer dispatch transfers the value. |
| TPR-O09 | Copy-assign two pairs whose mapped members are distinct initialized `ft_sharedptr` owners. Verify the destination's old value is released and both wrappers now share the source's managed value and count. |
| TPR-O10 | Move-assign two pairs whose mapped members are distinct initialized `ft_sharedptr` owners. Verify replacement ownership, release of the original destination and the resulting source state. |

Scalar default construction, key/value access, copy/move construction, and distinct move assignment are covered in `test_template_pair_accessors.cpp` and `test_template_pair_move.cpp`. Member `move` dispatch is exercised with DataBuffer. The scalar setters in the existing accessor test receive literals, selecting the rvalue overload. Pointer and array-decay factory results already have evidence in `test_template_pair.cpp`.

Correct `test_template_pair_make_pair_with_rvalue` in place. It currently passes the named variable `temporary` as an lvalue. Pass an actual rvalue and verify the source state or a move-only transfer. Count this as one existing-body correction. Pair helpers discard element initialization status, and shared-pointer specializations destroy the destination before reconstructing it. Keep the public failure-reporting and replacement contract unresolved until auditing the callers that depend on it.

## Invocation, construction and numeric utilities

| ID | Independent test case |
|---|---|
| TUT-O01 | Invoke a callable with a move-only argument. Verify argument forwarding and the returned value. |
| TUT-O02 | Invoke a member function through a raw object pointer with a forwarded argument. Verify it updates the same object. |
| TUT-O03 | Invoke a member-object pointer on a const object. Verify the returned const reference identifies the original member. |
| TUT-O04 | Construct a move-only object in aligned raw storage with `construct_at`. Verify exact address, forwarded state and balanced lifetime. |
| TUT-O05 | Value-initialize a scalar in aligned raw storage with `construct_default_at`. Verify the returned address and zero initial value. |
| TUT-O06 | Destroy one constructed nontrivial object via `destroy_at`. Verify the destructor fires once. Dispose of the backing raw storage without another object destruction. |
| TUT-O07 | Swap two distinct move-only owners with `ft_swap`. Verify ownership exchanges with neither object destroyed during the swap. |
| TUT-O08 | Use `static_cast_or_construct` with unoccupied aligned storage passed as `void*` and a default-only target. Verify construction at that address and destroy the new object once. |
| TUT-O09 | For comparator-equivalent but distinguishable values, verify comparator `ft_max` retains the first argument. |
| TUT-O10 | For comparator-equivalent but distinguishable values, verify comparator `ft_min` retains the first argument. |

Current build-time assertions cover reference access through a member object pointer on raw pointers, a member function on an object, and an ordinary callable returning a reference. Template Math bodies cover mixed numeric results and two outcomes per custom comparator. The unrelated Math module's `math_swap` tests do not exercise `ft_swap`.

`static_cast_or_construct` selects its cast branch by testing whether the target **object** is constructible from the source, then casts the source to a target **pointer**. The meaningful pointer-identity versus placement-construction boundary needs a contract decision before counting another runtime case. Its sole repository caller is the template compile exercise. The raw-storage case above exercises the unambiguous placement branch on unoccupied storage.

## Compile-only checks

These six checks do not add `FT_TEST` registrations. Use the existing compile exercises where applicable. Normal module and test Makefile flags specify C++17. A separately enabled C++20 lane is required to exercise the guarded concept definitions.

| ID | Compile-time assertion |
|---|---|
| TUT-C01 | `ft_move` returns an rvalue reference when passed a mutable lvalue. |
| TUT-C02 | `ft_move` preserves const qualification while producing an rvalue reference. |
| TUT-C03 | `ft_make_pair` decays a function lvalue to a function pointer. |
| TUT-C04 | `ft_make_pair` decays a `noexcept` function lvalue to a `noexcept` function pointer. Its handwritten function trait currently does not specialize the C++17 `noexcept` function type. |
| TUT-C05 | In C++20, `ft_constructible_from` rejects a known incompatible construction. |
| TUT-C06 | In C++20, `ft_convertible_to` rejects conversion from a base pointer to a derived pointer. |

`pointer_allocation.hpp` is internal to the shared and unique pointer wrappers. Their owner ledgers cover reachable allocation, size and exception outcomes at the public entry points. Keep the remaining generic factory and platform-specific array-length branch questions tied to those wrappers.
