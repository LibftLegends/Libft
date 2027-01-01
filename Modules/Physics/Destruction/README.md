# Physics/Destruction

damage_terrain reduces durability of an ft_breakable. On the final hit use ft_break_action to remove collision and update terrain in one operation. Keep the record alive and leave the scene unchanged on failure so the final hit can be retried. Zero durability marks an absent tile.

See [destruction.hpp](destruction.hpp) for signatures. Build with `make Physics/Destruction` and run `make test-Physics-Destruction`.
