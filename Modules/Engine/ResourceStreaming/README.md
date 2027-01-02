# Engine/ResourceStreaming

Use one stationary ft_asset_request per in-flight asset. Call asset_request on the owner and signal a host worker to call asset_work. Only asset_work may run concurrently. Supply nonthrowing ft_resource_provider callbacks that decode on a worker without touching a renderer. Dependencies are null. Return null or a releasable payload even on failure.

asset_collect transfers success into a null pointer. The caller must release it through the provider. Failure releases partial output on the owner. asset_discard cancels unclaimed work or releases completed results. Join workers before final discard and destruction. Never mutate the request in callbacks.

See [resource_streaming.hpp](resource_streaming.hpp) for signatures. Build with `make Engine/ResourceStreaming` and run `make test-Engine-ResourceStreaming`.

## Automatic residency

Initialize an ft_asset_stream with zeroed stationary ft_asset_slot records, slot count, provider and byte budget. On the owner thread call `asset_stream_step(stream, needs, count, starts, complete)` each frame with the entire desired set, including prefetched assets. Each ft_asset_need pairs a unique nonzero ID with a fixed nonzero upper bound on its payload bytes. The provider must honor this bound. The budget includes queued, loading and resident reservations. It excludes decoder scratch and driver overhead. Invalid lists, changed sizes and sets that cannot fit fail before eviction.

Signal host workers to loop on `asset_stream_work_one(stream)` until false. Only that function may run concurrently. Keep slots, capacity, budget, provider and context fixed. The next step collects results, drops stale requests and queues up to starts missing assets in list order. Retry after provider errors. Completed loads remain cached until space is needed, with least recently requested assets evicted first. An empty set drains everything. Complete means every requested payload is resident and stale work has finished.

Use `asset_stream_borrow(stream, id, payload)` between steps. A missing or pending ID returns FT_ERR_NOT_FOUND without modifying payload. Never release borrowed data. End all borrows before the next step. Callbacks must not reenter the owner API. For shutdown stop and join workers and call the step function with nullptr, zero count and zero starts. Check complete and used == 0 before reclaiming storage.

## Cache storage

Rebuild all consumers after the slot layout change. Each slot contains four
additional ft_size_t fields (32 bytes here). Size the storage with
`sizeof(ft_asset_slot)`. These fields belong to the owner. Leave them zero
at initialization and never move or edit slots while the stream is live.
The payload budget excludes the slot array.

The owner uses separate hash chains to look up reservations and reject
duplicate input IDs. After validation it reuses the temporary links for a
free list and a heap ordered by last request time. It builds these only
when a new request can start. Borrowing takes expected constant time.
A settled step scans the slot array and the desired set, with additional
work for hash collisions. Evicting a cached payload costs a heap removal
and a hash unlink. The index and heap require no additional allocation.

Each worker remembers a scan position per thread and wraps around the
array. Workers claim pending requests atomically. Dispatch follows the
desired list, while callbacks can start and finish in any order. Provider
callbacks must support simultaneous loads when using multiple workers.
See the [cache stress test](../../../Test/Reference/test_engine_resource_streaming.cpp).
