# Development/Inspector

Use [inspector.hpp](inspector.hpp) to read a local gameplay property
between simulation ticks. The [example](../../../Examples/development_inspector/main.cpp)
awards ten points and queries the resulting score.

```sh
make -j1 Development/Inspector
g++ -std=c++17 Examples/development_inspector/main.cpp build/features/Development/Inspector.a -pthread -o build/inspect
./build/inspect
make -j1 test-Development-Inspector
```

Call `development_inspect(simulation, source, query, output)` on the
simulation thread. It checks the clock with `capture` before reading the
game. The call allocates nothing and retains no references.

- `ft_inspection_source` pairs a synchronous `noexcept` reader with a
  borrowed const game context. Keep that state stable for the call.
  The reader must only observe state. Route gameplay changes through
  the game's normal input and simulation callbacks.
- `ft_inspection_query` names an entity and property using nonempty,
  null-terminated strings. The game defines their meanings. Return
  `FT_ERR_NOT_FOUND` for names the game does not expose.
- Fill the supplied `ft_inspection_value` and set its `ft_inspection_kind`.
  Use `FT_INSPECTION_SIGNED` with `signed_value`, `FT_INSPECTION_UNSIGNED`
  with `unsigned_value`, `FT_INSPECTION_REAL` with `real_value`, or
  `FT_INSPECTION_BOOLEAN` with `boolean_value`. The two integer fields
  preserve all 64 bits. Only the selected field is meaningful.
- On success, `ft_inspection_sample` contains `FT_INSPECTION_VERSION`,
  the number of completed ticks, simulation configuration and value.
  Zero completed ticks describes initial state. Pausing and queued
  actions do not advance the count.

A missing reader or name returns `FT_ERR_INVALID_ARGUMENT`. Unset or
unknown kinds, nonfinite real values and invalid booleans return
`FT_ERR_INVALID_STATE`. Clock and reader failures propagate unchanged.
Queries during a tick fail before calling the reader. A failed clock
must be restored before inspection. Errors preserve the previous output.
