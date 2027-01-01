# Audio/Streaming

Use audio_read_pcm as an ft_music_source reader over ft_raw_audio mono or stereo unsigned 8-bit, big-endian signed 16-bit or little-endian signed 24-bit samples. Supply raw bytes at mixer rate. The reader selects the high 16 bits and duplicates mono channels.

Use two ft_decode_block records for double buffering. audio_queue_decode borrows a source and storage with capacity measured in individual samples. A host worker calls audio_decode_work. Only that entry may run concurrently. audio_collect_decode publishes an ft_pcm_view or propagates the reader error and permits retry. Consume the view before reusing its samples. Keep buffers and source alive through worker join. Serialize access to stateful readers.

See [streaming.hpp](streaming.hpp) for signatures. Build with `make Audio/Streaming` and run `make test-Audio-Streaming`.
