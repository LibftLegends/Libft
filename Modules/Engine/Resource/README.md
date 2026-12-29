# Engine/Resource

Use [resource.hpp](resource.hpp) to cache game assets by a stable, nonzero
64-bit ID. The [menu example](../../../Examples/engine_resource/main.cpp)
loads an atlas and a dependent icon. It uses no window or renderer.

From the Libft root on Linux, run the following commands.

```sh
make Engine/Resource
g++ -std=c++17 Examples/engine_resource/main.cpp build/features/Engine/Resource.a -pthread -o build/resource-menu
./build/resource-menu
make test-Engine-Resource
```

## Ownership

Create an `ft_resource_cache`, call `initialize(capacity, provider)` and
check its result. The cache allocates a fixed table with CMA. Zero capacity
or a missing callback returns `FT_ERR_INVALID_ARGUMENT`. An overflowing
table size returns `FT_ERR_OUT_OF_RANGE`. A failed allocation returns
`FT_ERR_NO_MEMORY`. After failed setup, retry initialization or destroy.

The cache copies the `ft_resource_provider` callback table. The caller owns
its context and must keep it alive through the last release, including
after a cache move. Each callback must be synchronous and `noexcept`.

- `load(context, asset_id, dependency, asset)` receives a null output and a
  borrowed dependency pointer, or null for a root. Return `FT_ERR_SUCCESS`
  with a new, uniquely owned asset. For a failed load leave the output null
  or return a partially built asset that is safe to release. The cache
  releases such a partial result and propagates the original status.
- `release(context, asset)` must dispose of the object using the matching
  allocator. Its dependency is still alive. The cache never frees the asset
  itself. A provider returning null or an existing cached pointer on success
  gets `FT_ERR_INVALID_STATE`. It must never share ownership across caches.
- Use one thread per cache or serialize access externally. During either
  callback, nested operations on the active cache return
  `FT_ERR_INVALID_STATE`. The usual lifecycle rules still apply. In
  particular, initializing a live object aborts. Never delete an active
  cache from a callback.

## Handles and dependencies

Persist asset IDs in saves. An `ft_resource_handle` identifies one live
version by slot and generation. A handle is a lookup key and does not
retain the asset. A default handle is empty.

- `load(id, handle)` returns a cached handle or invokes the loader. A hit
  still succeeds when full. Misses at capacity return `FT_ERR_FULL`.
  Use `load(id, handle, parent)` to declare one dependency already loaded
  in this cache. The dependency is fixed while the child is cached.
  A conflicting load returns `FT_ERR_ALREADY_EXISTS`. A dependency can
  have multiple children. New links always point to older live assets.
- `find(id, handle)` performs no loading. `borrow(handle, asset)` returns
  a read-only pointer. Cast it only to the type promised by your provider.
  Unknown IDs and stale or foreign handles return `FT_ERR_NOT_FOUND`.
  Failed calls leave output arguments unchanged.
- `reload(handle)` loads a replacement before releasing the old version.
  On success the passed handle is updated and copies of the old handle
  expire. On failure existing borrows remain valid. `unload(handle)`
  invalidates the handle and releases its asset. Both operations return
  `FT_ERR_INVALID_STATE` while a cached child still needs the asset.
- A borrow expires when its asset is unloaded, successfully reloaded,
  cleared, destroyed or replaced as the destination of a move. Release
  external users, such as live sprites, first. The cache cannot track
  raw pointers held by the game.
- `clear()` releases assets newest first, keeping the table ready for reuse.
  `destroy()` also releases the table and is safe to repeat. The destructor
  calls it automatically. `move(source)` disposes of the destination's
  assets with its original provider and transfers the source table.
  Source handles and borrows follow the table. The source becomes destroyed.
  A destroyed source propagates that state. A fresh source aborts.

This implementation is intended for small resident asset sets. Lookup and
dependency checks scan the table. A full clear takes quadratic time in the
worst case. Call it at scene boundaries, outside the per-frame update.

## Verification

The shared tests exercise lifetime violations, move states, allocation
failure, dependency release order, slot reuse, provider failures and
reentrant callbacks. The [ownership reference](../../../Test/Reference/test_engine_resource_ownership.cpp)
checks 100,000 deterministic operations against expected asset versions
and verifies that every allocation is released.

```sh
g++ -std=c++17 Test/Reference/test_engine_resource_ownership.cpp build/features/Engine/Resource.a -pthread -o build/resource-reference
./build/resource-reference
make test-Engine
```
