# Graphics/Batching

batch_visible culls ft_batch_item bounds and merges consecutive visible instances sharing an atlas. Preserve painter order. Supply disjoint scratch storage, a cursor initially zero and a synchronous ft_batch_submit callback such as a wrapper around render2d_batch. A failed submission leaves the cursor at the first uncommitted group.

See [batching.hpp](batching.hpp) for signatures. Build with `make Graphics/Batching` and run `make test-Graphics-Batching`.
