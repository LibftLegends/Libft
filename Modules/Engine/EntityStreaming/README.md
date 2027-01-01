# Engine/EntityStreaming

Give ft_actor_set a fixed roster of ft_world_actor records with unique nonzero IDs and game callbacks. Update region keys as actors move. Call actor_sync with restore false before stream_step and true after publication. A null target retires all actors. Property zero stores a compact state or a stable key into a larger game snapshot.

A spawn ft_actor_transfer receives saved state by reference or the initial actor state. A retire callback exports the live value and removes the live object. Callbacks must leave the live world unchanged on error and must not mutate the journal or roster. Successful actors remain committed on later failure. Retry skips committed actors. Use disjoint storage on one owner thread.

See [entity_streaming.hpp](entity_streaming.hpp) for signatures. Build with `make Engine/EntityStreaming` and run `make test-Engine-EntityStreaming`.
