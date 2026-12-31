# Voxel/Streaming

[voxel_stream_step](streaming.hpp) walks the difference between two square
windows of local chunk coordinates. Null represents no loaded chunks.
Radius zero selects one chunk. Use a game callback to unload or load a
chunk, for example by saving dirty data and reading or generating a chunk.

```cpp
ft_chunk_window next = {4, -2, 1U};
ft_size_t cursor = 0U;
ft_bool complete = FT_FALSE;
int32_t status = voxel_stream_step(nullptr, &next, 4U, transfer, context, cursor, complete);
```

Continue on later ticks with the same window values and cursor until complete.
Then use the target as the previous window and reset the cursor to zero for
the next move. Each budget unit visits one cell, including overlap. Process
old rows before new rows, increasing Z then X within a row. Shared chunks
stay resident. Pass a null target to unload everything.

Invalid inputs leave both outputs unchanged. Each successful transfer
commits. A failed transfer must leave its chunk unchanged. The function
returns the exact error with complete false and the cursor still at that
cell. Resume to retry without repeating earlier transfers. Keep callback
and progress storage separate. The function retains no pointers.

Run `make Voxel/Streaming` and `make test-Voxel-Streaming`.
