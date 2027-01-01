# Game/SaveMigration

game_migrate copies ft_save_buffer into disjoint scratch storage. Supply an ft_save_upgrade callback that validates the source version, rewrites bytes within capacity, updates size and advances one format step. A failure at any step preserves the original bytes and version. Validate the original checksum and use an atomic file replacement when persisting the result.

See [save_migration.hpp](save_migration.hpp) for signatures. Build with `make Game/SaveMigration` and run `make test-Game-SaveMigration`.
