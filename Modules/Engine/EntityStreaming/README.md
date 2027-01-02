# Engine/EntityStreaming

Give ft_actor_set a fixed roster of ft_world_actor records with unique nonzero IDs and game callbacks. Update region keys as actors move. Call actor_sync with restore false before stream_step and true after publication. A null target retires all actors. Property zero stores a compact state or a stable key into a larger game snapshot.

A spawn ft_actor_transfer receives saved state by reference or the initial actor state. A retire callback exports the live value and removes the live object. Callbacks must leave the live world unchanged on error and must not mutate the journal or roster. Successful actors remain committed on later failure. Retry skips committed actors. Use disjoint storage on one owner thread.

See [entity_streaming.hpp](entity_streaming.hpp) for signatures. Build with `make Engine/EntityStreaming` and run `make test-Engine-EntityStreaming`.

## Large populations

Call `actor_index(actors, links, capacity)` once with a separate ft_actor_link array of at least one entry per actor. It builds ID and region hash chains and a dense list of active actors. This lets world_step visit resident buckets on arrival and only active actors on departure. Hash collisions compare full keys. Transfer order can differ from roster order. Keep the roster, IDs, count and storage fixed. Only actor_sync changes active flags. Use `actor_relocate(actors, id, region)` for movement and `actor_find(actors, id, index)` to look up a roster position. Both work without the index too. Missing IDs return FT_ERR_NOT_FOUND and leave outputs untouched.

Use a separate local variable for the position returned by `actor_find`.
An output inside the actor set, roster or attached index returns
`FT_ERR_INVALID_ARGUMENT`. Passing index storage that overlaps the set
or roster also fails before detaching an existing index.

During synchronization, an active count larger than the roster returns
`FT_ERR_INVALID_ARGUMENT`. An out-of-range active position during retirement
or a full active list when spawning returns `FT_ERR_INVALID_STATE` before
the affected callback. Rebuild the index from the roster before retrying.
Keep index contents private to the engine.

A short buffer returns FT_ERR_FULL before changing the set. Invalid records or duplicate IDs during construction leave indexing disabled. Correct the records and retry. Detach with `actor_index(actors, nullptr, 0)` before changing the roster or freeing links. Combine with world_index on large journals. Rebuild consumers when upgrading because the aggregate sizes changed.
