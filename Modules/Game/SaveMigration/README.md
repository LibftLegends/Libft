# Game/SaveMigration

Pass an initialized `ft_save_buffer`, a target version and a separate
scratch buffer to `game_migrate`. The scratch buffer must hold the original
payload and every intermediate result. The final result must fit the save.

For an upgrade, the full capacities of both buffers and the
`ft_save_buffer` object must be disjoint. Adjacent ranges are allowed.
Partial overlap returns `FT_ERR_INVALID_ARGUMENT` before copying data or
calling the upgrade function. A target equal to the current version needs
no callback or scratch storage. Downgrades are rejected.

The `ft_save_upgrade` callback receives the source version, scratch bytes,
capacity and current size. Validate the source, rewrite only the scratch
bytes within capacity and update the size. Return `FT_ERR_SUCCESS` to
advance one version. A failed step preserves the original save and version.
Scratch contents can change on failure. Validate the original checksum and
use atomic file replacement when persisting a successful result.

See [save_migration.hpp](save_migration.hpp) for signatures. Build with `make Game/SaveMigration` and run `make test-Game-SaveMigration`.
