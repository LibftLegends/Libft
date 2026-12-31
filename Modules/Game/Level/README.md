# Game/Level

Build a typed room graph with nonzero level ID and revision. Give every
room unique IDs for its own exits and spawn points, and optional tilemap
layers. Use `level_load` to validate all rooms, map cells and door targets
before committing the entry spawn. Bounds are half-open in world pixels.
`level_current` returns the active room or null. Use `level_transition`
with a door ID or `level_enter` with an explicit destination. Failed
transitions preserve the previous location. The session borrows immutable
arrays and maps until replaced or discarded. Zero the session to unload.

Build with `make Game/Level` and run `make test-Game-Level`.
