# Engine/Persistence

Give ft_world_journal a caller-owned ft_world_edit array and count zero. world_write upserts a 64-bit property on a nonzero stable object ID. world_read leaves the output unchanged on a miss. Use separate journals per region for small bounded scans.

world_snapshot emits a versioned little-endian record of 24 + 24 * count bytes. Store that prefix with the game's save. world_restore checks length, format, checksum, IDs and duplicates in scratch before committing. Keep buffer, scratch and live storage disjoint. The checksum detects accidental damage. Lookup and writes are linear and duplicate validation during restore is quadratic.

See [persistence.hpp](persistence.hpp) for signatures. Build with `make Engine/Persistence` and run `make test-Engine-Persistence`.
