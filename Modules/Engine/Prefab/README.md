# Engine/Prefab

Use a prefab when several entities share defaults and only a few values
change at spawn. The [patrol example](../../../Examples/engine_prefab/main.cpp)
creates a scout and a captain from one definition, moves both through
the entity registry and replaces the captain with a default recruit.

## Define and spawn

Include [prefab.hpp](prefab.hpp). The game chooses stable nonzero IDs
and an exact, nonzero revision. Each field lists its ID, default value,
inclusive minimum and inclusive maximum. Overrides identify fields by ID.
Omitting a field keeps the default. An explicit zero overrides it.

```cpp
#include "Modules/Engine/Prefab/prefab.hpp"

constexpr uint64_t HEALTH = 1U;
constexpr uint64_t SPEED = 2U;
constexpr ft_prefab_field STATS[] = {{HEALTH, 30, 1, 100}, {SPEED, 3, -10, 10}};
constexpr ft_prefab_definition SCOUT = {41U, 1U, 0U, STATS, 2U};

int32_t spawn_guard(ft_entity_registry &entities, ft_prefab_instance &guard) noexcept
{
    const ft_prefab_value stationary = {SPEED, 0};

    return (engine_spawn_prefab(entities, SCOUT, {101U, 1U, &stationary, 1U}, guard));
}
```

The caller initialises the registry and checks the result before calling
`spawn_guard`. Check the spawn result before reading the output. Use
`engine_prefab_value(guard, SPEED, speed)` with an `int64_t` output for
lookup by ID. Values also appear in definition order. Bump the revision
when changing the schema or the meaning of its defaults. The game selects
the definition and owns migrations.

## Lifetime and failure

- The definition and request borrow arrays only during the call. A definition
  can contain zero to 32 signed 64-bit fields. Use `engine_validate_prefab`
  to check definitions at startup. Spawning also validates each definition.
- The instance contains a copy of the resolved values. It owns no resources.
  Keep mutable gameplay state in the game. Overwriting or discarding an
  instance does not remove its entity. Use the registry's deferred removal
  and commit operations. Resolve a cached entity handle before indexing
  game data after removals.
- Asset ID zero skips the cache. For a required asset, load it into an
  initialised `ft_resource_cache` first and pass its address as the last
  spawn argument. Spawning uses `find` and never loads, pins or releases an
  asset. Use `borrow` to validate the handle before access. Release dependent
  game data before unloading. Reload invalidates the old asset handle, so
  look up the stable asset ID again if the game wants the replacement.
- Spawn on the owning thread, outside registry visits and resource callbacks.
  All validation and asset lookup precede entity creation. On failure,
  the previous output, pending removals and live entities stay unchanged.
  A successful spawn does not commit other work. Allocate game storage
  before spawning when populating it could otherwise fail.
- Reserved IDs, missing arrays, missing required cache and reversed ranges
  return `FT_ERR_INVALID_ARGUMENT`. A revision mismatch returns
  `FT_ERR_CONFIGURATION`. Unknown fields or unloaded assets return
  `FT_ERR_NOT_FOUND`. Repeated fields, duplicate overrides and live entity
  IDs return `FT_ERR_ALREADY_EXISTS`. Invalid counts or values outside
  the inclusive bounds return `FT_ERR_OUT_OF_RANGE`. Registry and cache
  errors propagate. Instance lookup leaves its output unchanged on error.

## Build and verify

Run from the repository root on Linux. Only the Prefab archive is needed
for the example. It includes Entity and Resource.

```bash
make Engine/Prefab
g++ -std=c++17 -Wall -Wextra -Werror Examples/engine_prefab/main.cpp \
    build/features/Engine/Prefab.a -pthread -o build/prefab-example
./build/prefab-example
g++ -std=c++17 -Wall -Wextra -Werror -O2 Test/Reference/test_engine_prefab_spawn.cpp \
    build/features/Engine/Prefab.a -pthread -o build/prefab-reference
./build/prefab-reference
make test-Engine-Prefab
```

The [reference check](../../../Test/Reference/test_engine_prefab_spawn.cpp)
compares 100,000 shuffled override requests against a field map. Each trial
rejects an invalid request, retries the corrected request and reuses the
same entity slot. The registered tests cover validation, rollback, lifecycle
guards, asset replacement, ownership transfers and allocation limits.
