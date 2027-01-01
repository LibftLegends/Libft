# AI/Memory

Give each observer a zeroed ft_ai_memory array through ft_ai_memories. Use monotonic ticks. ai_remember replaces a subject/event observation or reuses expired space. Older reports cannot overwrite newer sightings. ai_recall returns the remembered position and timing until the exclusive expiry tick.

See [memory.hpp](memory.hpp) for signatures. Build with `make AI/Memory` and run `make test-AI-Memory`.
