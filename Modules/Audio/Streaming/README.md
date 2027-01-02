# Audio/Streaming

Use audio_read_pcm as an ft_music_source reader over ft_raw_audio mono or stereo unsigned 8-bit, big-endian signed 16-bit or little-endian signed 24-bit samples. Supply raw bytes at mixer rate. The reader selects the high 16 bits and duplicates mono channels.

## Background decoding

Use two stationary `ft_decode_block` records with separate sample arrays.
Keep the source context and both buffers alive until workers have joined.
The [two-worker example](../../../Test/Reference/test_audio_decode_blocks.cpp)
forces the second block to finish first and verifies every sample in order.

1. On the owner thread, call `audio_queue_decode` with a starting frame,
   writable sample storage, capacity in individual samples and frame count.
   Each stereo frame needs two signed 16-bit samples. The range must fit
   the source and the frame count must be between one and
   `PTRDIFF_MAX / (2 * sizeof(int16_t))` inclusive.
2. Signal a worker to call `audio_decode_work`. Only this entry point can
   run concurrently. A true result means the reader ran, even if it failed.
   Synchronize access to any shared state in the reader.
3. Collect in playback order. A block can finish before an earlier one.
   Wait for `phase.load() == FT_DECODE_READY` before calling
   `audio_collect_decode` if the reader itself can return
   `FT_ERR_INVALID_OPERATION`. A premature collection returns that same
   code and leaves the block occupied.
4. Collecting a ready block frees it for reuse. On success the view borrows
   the samples until the next write. On reader failure the previous view
   is unchanged, but the destination may contain partial writes. Discard
   those samples and queue the same range again if the failure is transient.

See [streaming.hpp](streaming.hpp) for signatures. Build with `make Audio/Streaming` and run `make test-Audio-Streaming`.

## AU and G.711

`audio_open_au(bytes, size, mixer_rate, audio, source)` validates a borrowed Sun AU file and creates a seekable ft_music_source. Supported AU encodings are G.711 µ-law (1), signed 16-bit (3), signed 24-bit (4) and G.711 A-law (27). Both declared sizes and unknown lengths through end of input are supported. The source must have one or two channels at the mixer rate. Invalid headers and unsupported formats return FT_ERR_INVALID_ARGUMENT. Truncated or incomplete frames return FT_ERR_OUT_OF_RANGE. Both outputs are unchanged on failure.

Keep bytes and the ft_raw_audio record stationary and alive through the last worker join. Queue any frame range via audio_queue_decode, run audio_decode_work on a worker and collect stereo signed 16-bit output on the owner. Only requested frames are decoded. Headerless data can also use FT_PCM_MULAW, FT_PCM_ALAW, FT_PCM_S16LE and FT_PCM_S24BE with audio_read_pcm. Use the actual sample width when sizing buffers. Format IDs are identifiers.
