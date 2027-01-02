# Engine/Persistence

Give ft_world_journal a caller-owned ft_world_edit array and count zero. world_write upserts a 64-bit property on a nonzero stable object ID. world_read leaves the output unchanged on a miss. Use separate journals per region for small bounded scans.

`world_snapshot` writes a versioned little-endian record of
`24 + 24 * count` bytes. Store that prefix with the game's save. The
checksum detects accidental damage. Before committing, `world_restore`
checks the length, format, checksum, object IDs and duplicate keys.

Keep the journal object, its entire entry array, its optional index,
the serialized bytes and the used scratch entries separate. Use independent
variables for the `world_read` value and `world_snapshot` byte count.
Neither output may point into the journal, entries or index. The byte
count must also lie outside the serialized prefix. For example, passing
`journal.count` as the byte count would replace the number of edits with
the number of bytes. Libft rejects this with `FT_ERR_INVALID_ARGUMENT`.
Storage immediately after the prefix is allowed.

Restore sorts keys in caller-provided scratch in O(n log n) comparisons. It preserves the saved entry order and leaves the live journal unchanged on failure. Scratch contents are unspecified after the call. Lookup and individual writes scan linearly by default.

For large saves, call `world_index(journal, links, capacity)` with a separate array of one ft_edit_link per journal slot. Building the index takes O(capacity) time. Reads and writes then follow a hash bucket, typically constant time. Collisions still compare both keys. Snapshot bytes are unchanged and successful restore rebuilds the index. Keep storage stationary, unique object/property pairs and fixed capacity. Only mutate entries through world_write and world_restore while indexed. Detach with `world_index(journal, nullptr, 0)` before reusing storage. A short array returns FT_ERR_FULL without replacing the current index.

See [persistence.hpp](persistence.hpp) for signatures. Build with `make Engine/Persistence` and run `make test-Engine-Persistence`.
