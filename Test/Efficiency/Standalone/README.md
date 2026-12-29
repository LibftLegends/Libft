# Standalone performance checks

Fixtures that link the full test archive also need its platform libraries, including OpenSSL when enabled. The native CI workflow shows the complete link commands.

- `check_engine_session.cpp` alternates Beacon Vault routes with pause, save, restart, load, resize, presentation recovery and teardown. See the [mixed sessions](../../../Docs/code_first_game_engine_pilots.md#mixed-sessions).
- `check_engine_frames.cpp` exercises both playable games with fixed inputs, checkpoint images and an optional paced endurance run. See the [build, verification and reporting commands](../../../Docs/code_first_game_engine_pilots.md).
- `check_dumb_render_win32_lifecycle.cpp` measures 1,000 frame presentations at 640 by 480 and checks native window moves, per-window close requests, shutdown, and reopening on a private Windows desktop. Link it with the Windows Libft build and GDI32, and run it from a session that can create a desktop.
- `check_dumb_sound_linux_alsa.cpp` exercises native Linux playback through the public audio device API. Link it with Libft and ALSA, then pass the executable to `Test/tools/verify_dumb_sound_linux_alsa.py`. The verifier configures an ALSA file device that captures and compares two plays of mono and stereo PCM clips with partial final periods.
- `check_linux_x11_backends.cpp` verifies a presented pixel, keyboard and mouse input, and close events in `software` mode. Run that mode with the X11 double-buffer extension enabled and disabled. The `glx` mode checks resize, swap, and context teardown on a private 24-bit Xvfb display. CI runs GLX with Mesa Softpipe.
- `check_networking_posix_poll.cpp` links `networking_select.cpp` directly on Linux. It checks duplicate interests, readiness order, operation under a small allocation limit, and recovery after a larger wait fails to allocate. The Linux job also links the forced poll variant of `networking_event_loop.cpp` and checks timeout, merged readiness, and wakeup.
- On FreeBSD, link the same readiness fixture with `networking_kqueue.cpp` and `check_networking_kqueue_allocator.cpp`. The fixture calls native kqueue and kevent through the production backend and substitutes only allocation failure handling.
- `check_macos_graphics_backends.mm` checks Core Graphics snapshot pixels and Cocoa close events in `software` mode, OpenGL context ownership in `opengl` mode, and measured cursor motion and recentering in `input` mode. Run the modes separately in a WindowServer session with the Cocoa, Core Graphics, Quartz Core, and OpenGL frameworks.
- `check_macos_coreaudio_offline.cpp` compares output from the production CoreAudio backend against the input samples across multiple buffer refills and two plays. Link the Libft test archive and AudioToolbox, then pass the path to a mono PCM16 WAV of more than 4096 frames. Offline rendering uses the native audio queue without a physical output device.
- `benchmark_dumb_sound_clip_load.cpp` times repeated PCM16 WAV loading into a reused clip. Build the fixture against each Libft revision and pass both executables and the WAV paths to `python Test/tools/compare_dumb_sound_clip_load.py BASELINE CANDIDATE CLIP.wav`. The comparison alternates execution order, checks every checksum, and reports paired results.

- `benchmark_voxel_region_comparison.cpp` interleaves fresh region builds from three versions in one process and checks their block checksums and generation signatures. It also measures cached calls and compares every block in base-only generation between the context and current versions. Build two historical `voxel_generation.cpp` sources against the same headers and prefix their public functions with `baseline_` and `context_` using compiler definitions. Rename `voxel_generate_chunk`, `voxel_generate_chunk_with_stage_mask`, `voxel_generate_chunk_with_context`, `voxel_generate_chunk_at_world_coordinate`, `voxel_generate_chunk_in_region`, and `voxel_generate_chunk_in_region_with_context`. Link those objects with the current Libft build.

- `benchmark_api_connection_pool.cpp` measures returning and reacquiring an idle TCP connection on loopback. Run with `--preflight` to include the HTTP readiness check after each checkout.
- `benchmark_api_http_common.cpp` measures CRLF search on an 8 KiB line, decoding a 64 KiB chunked body, and measuring and streaming a 128-field JSON request. Pass `--headers` to time four response-header fixtures or `--lines` to compare exact CRLF matches on short, long, unfinished and carriage-return-heavy inputs. Pass `--header-boundary` to compare restarting and resuming the header terminator search in complete and fragmented replies.

- `benchmark_analytics.cpp` measures region statistics, sampled frame publication, frame completion with 128 trace events across one and 64 regions, JSON and CSV serialization, and draining trace events to a buffered JSONL file.

- `benchmark_json_schema_evolution.cpp` measures latest-version lookup and 16-step migration routes in registries with 32 and 1,024 transitions.
- `benchmark_file_io.cpp` measures mixed-separator path joins and repeated reads of an 8 MiB binary file into the same string.
- `benchmark_file_atomic_write.cpp` measures parent path extraction and repeated atomic replacements of a small save file.
- `benchmark_file_traversal.cpp` measures recursive directory listing and callback traversal over a save-style directory tree, including CMA allocations per traversal.
- `benchmark_filesystem_paths.cpp` measures path splitting, a single-star match, and a multi-star near miss.
- `benchmark_filesystem_temp_join.cpp` measures temporary-path generation and safe joins under an absolute root.
- `benchmark_file_hash_metadata.cpp` measures both file digests over 8 MiB and metadata comparisons between regular files.
- `benchmark_file_tree_operations.cpp` measures repeated directory creation, recursive copying, and recursive deletion on a save-style tree.
- `benchmark_file_relative_path.cpp` measures relative path calculation across sibling directories with drive-letter and case differences.
- `benchmark_storage_lookups.cpp` measures updates and lookups of existing keys in a 1,024-entry store, with and without a pending expiration, and two-key update batches. Pass `--delete-tail` to time deleting the final key in a 4,096-entry store with reinsertion and retained-key checks. Pass `--delete-batch` to time four-key delete transactions in a 1,024-entry store. Pass `--compare-swap` to measure alternating values on the last key. Pass `--set-large` to time alternating 64 KiB writes to the last key and verify its final value. Pass `--insert-growth` to time an insertion into a full 256-entry store with 4 KiB values. Pass `--flush-json` to time atomic JSON flushes for 96 records with 4 KiB values and reload a saved value. Pass `--flush-json-lines` to time atomic JSON Lines flushes for 1,024 short records and reload a saved value. Pass `--load-json-lines` to time reloads of the same fixture. Pass `--mixed-batch` to time a transaction that deletes one key and updates another in a 96-entry store with 4 KiB values. Pass `--insert-batch` to time a transaction that inserts one key and updates another in the same fixture. Pass `--replace-batch` to include deleting an existing key in that transaction. Pass `--import-snapshot` to time importing a reusable 2,048-entry snapshot and verify the retained order and last value. Pass `--replicated-set` to time 20,000 single-key updates with one operation listener and verify every notification. Pass `--export-prefix` to time exporting 1,024 matching suffixes in insertion order to a thread-safe output vector.
- `benchmark_readline_display_metrics.cpp` measures cursor-column and full-line width updates for a 2 KiB ASCII line. Pass `--mixed` for a line with combining marks and wide characters. Both modes verify the cursor column and line width. Pass `--redraw` to time insertion and redraw with terminal writes intercepted and counted. Pass `--width` to time terminal-width queries. Pass `--complete` to rank 1,000 reverse-ordered completions and verify their final order. Pass `--history` to search backward through 1,000 entries for a multibyte match. Pass `--history-save` to save 1,000 plain-text entries and count intercepted writes. Pass `--history-json` to compare JSON saves on the same fixture. Pass `--history-load` to measure loading 1,000 plain-text entries with auto-save disabled. Pass `--history-autosave-disabled` to time history notifications with auto-save disabled and verify that no writes occur. Pass `--insert-growth` to time an insertion that grows a full 1 KiB buffer. Pass `--cursor` to time previous and next grapheme lookup near the end of a 2 KiB ASCII line. Pass `--dispatch` to time alternating hits and misses with 64 key bindings. Pass `--initialize` or `--reset` to time repeated session initialization or completion resets. Pass `--register` to time registering 1,000 reverse-ordered static suggestions. Build with `LIBFT_TEST_BUILD`.
- `benchmark_storage_snapshots.cpp` measures export, flush, reload, move, and background-worker shutdown for a 2,048-entry JSON store with expiration metadata. It also measures pruning 128 expired keys and encrypted in-memory snapshots of a 64 KiB payload.
- `benchmark_storage_formats.cpp` measures JSON Lines, memory-mapped, and optional SQLite flushes for a 512-entry store with expiration metadata. With SQLite enabled, pass `--sqlite-large` to time flushes and reloads for 32 records with 32 KiB values.

- `benchmark_basic_memory.cpp` measures late byte searches, overlapping moves in both directions, equal and late-mismatch comparisons, small and large copies, and binary substring searches.
- `benchmark_bitset_copy.cpp` measures fresh initialization and copy initialization of a 4 MiB bitset with checks at the first and last bit.
- `benchmark_command_stack_overflow.cpp` measures appending to full command histories at capacities of 4 and 4,096 entries.
- `benchmark_data_buffer.cpp` measures writing and decoding 512 serialized 8 KiB strings and copying the resulting buffer. It checks decoded lengths and a payload checksum.
- `benchmark_string_stream.cpp` measures nonconsuming string extraction and raw stream reads of 8 KiB across 1,024 iterations. It checks the extracted length, read count, and payload endpoints.
- `benchmark_input_stream_move.cpp` measures descriptor stream moves with the descriptor mutex alone and with both stream mutexes enabled. It checks that the borrowed descriptor and thread-safety settings survive the moves.
- `benchmark_output_stream_move.cpp` measures 100,000 moves of an initialized output stream with thread safety enabled. It isolates move overhead from disk I/O.
- `benchmark_string_initialization.cpp` measures 256 initializations from a 128 KiB C string and 256 copies of a short string with a large reserved buffer.
- `benchmark_string_growth.cpp` measures 256 append and self-append pairs in reserved storage and 256 fills of a 128 KiB string.
- `benchmark_string_operations.cpp` measures late substring matches, equality of distinct strings, and chained concatenation on 128 KiB payloads.
- `benchmark_application_settings_move.cpp` measures 100,000 moves of populated application settings and verifies the database path afterward.
- `benchmark_application_auth_hex.cpp` measures 50,000 digest and hexadecimal formatting operations on a fixed test value and verifies the complete digest, including the terminator. Build with `LIBFT_TEST_BUILD` to access the formatter through the auth service.
- `benchmark_storage_kv_conditional_delete.cpp` compares the store cost of consuming a login-code hash with 512 unrelated keys. Run with `--separate` or `--conditional`.
- `benchmark_application_auth_key.cpp` measures 25,000 builds of a stored user key for a long test username and checks the exact key. Build with `LIBFT_TEST_BUILD`.
- `benchmark_application_auth_session.cpp` measures 25,000 reads of the address and timestamp from a stored session record. Build with `LIBFT_TEST_BUILD`.
- `benchmark_application_auth_session_write.cpp` measures 25,000 session record builds with an IPv6 address and checks the serialized bytes. Build with `LIBFT_TEST_BUILD`.
- `benchmark_application_auth_list_sessions.cpp` measures listing two signed-in users from a 64-record store with 8 KiB values. Pass `--move` to measure moving the populated service, `--audit` for alternating failed and successful login audit updates, `--audit-failed` for 1,024 failed-login audit updates and their allocation counts with store locking enabled, `--verify` for verification of a test account, `--record` for credential record creation, `--register` for complete registration time and allocator counts, `--remove` for removing an account without optional records, `--remove-populated` for removal with three optional records and 512 unrelated keys, `--session` for 512 session creations without the password check, `--login-approved` for full password login time and store reads with approval enabled, `--login-approved-populated` for the same check with 512 unrelated entries, or `--signal` for formatting and dispatching a one-time login code through a mock write syscall. Build with `LIBFT_TEST_BUILD`.
- `benchmark_basic_text.cpp` measures string length, character and substring searches, and UTF-8 validation and counting.
- `benchmark_basic_parsing.cpp` measures integer parsing and validation, tokenizing, and bounded string copies.
- `benchmark_allocator_paths.cpp` measures CMA resize and reuse with and without other live allocations, plus single-request reads and writes, fragmented allocation, out-of-order compaction, and tail resize in SCMA. Use `--cma-concurrent` for four workers allocating and freeing a mix of 32- to 128-byte blocks.
- `benchmark_buffer_transfers.cpp` measures self-appending and slicing in a byte buffer, plus typed SCMA reads and writes.
- `benchmark_advanced_text.cpp` measures string duplication, prefix substrings, variadic joins, and UTF-8 and UTF-16 conversion.
- `benchmark_encoding.cpp` measures binary Base64, Base32, hex, and percent round trips, plus ASCII percent conversion and UTF-8 validation.
- `benchmark_compression.cpp` measures the Compression Base64 codec with plain and wrapped data, plus the zlib string-to-vector adapter.
- `benchmark_errno.cpp` measures error-code lookup and prefixed reports written to an unbuffered null device.
- `benchmark_time.cpp` measures monotonic clock reads, RFC 3339 parsing, and formatting for date fields, timestamps, relative durations, and intervals.
- `benchmark_time_runtime.cpp` measures calendar rounding, clock translation, frame pacing, and trace event writes to a null device.
- `benchmark_pthread_wait.cpp` measures nested recursive mutex operations, atomic wake-and-wait round trips between two threads, and wait calls whose value already changed.
- `benchmark_pthread_sync.cpp` measures reader-lock bookkeeping, condition signaling, and Windows timed joins. Use `--mutex-tracking` to compare uncontended lock/unlock with local and registry-published ownership.
- `benchmark_threading.cpp` measures single-worker task submission and completion, plus scheduler tracing with zero or one sink.
- `benchmark_template_sort.cpp` measures sort time and comparison count for seeded integer ranges.
- `benchmark_template_containers.cpp` measures circular buffer push/pop, vector reservation with live integers, and priority queue push/pop with 64-byte entries.
- `benchmark_container_serialization.cpp` measures integer vector serialization to a JSON group.
- `benchmark_linked_containers.cpp` measures queue, stack, and deque throughput with alternating insertion and removal.
- `benchmark_string_view.cpp` measures comparisons of equal 16 KiB views and views with a late mismatch.
- `benchmark_template_callbacks.cpp` measures by-value callback dispatch and listener removal from the front of a 4,096-listener emitter.
- `benchmark_future_wait.cpp` measures the interval from publishing a promise to completion of a waiting future.
- `benchmark_shared_ptr.cpp` measures assignment between wrappers that already share ownership.
- `benchmark_unordered_map.cpp` measures erase and reinsert in a large collision cluster that wraps around the table.
- `benchmark_ordered_set.cpp` measures insertion and removal at the front of a sorted set of 8,192 integers.
- `benchmark_map_lookup.cpp` measures mixed hits and misses in insertion-ordered maps of 8 and 4,096 integer keys.
- `benchmark_game_reputation.cpp` measures paired reputation and milestone reads, inserts, and updates on 128 IDs with and without map mutexes. Pass `--move` to time moving a reputation object with 1,024 entries in each map, or `--counters` to measure scalar reads and adjustments with and without the reputation mutex.
- `benchmark_game_region_definition.cpp` measures repeated updates and ownership transfers of a 256-byte region name and 4 KiB description.
- `benchmark_game_rarity_band.cpp` measures economy table fetches with and without mutexes on the stored rarity band and the destination.
- `benchmark_game_currency_rate.cpp` measures currency-rate fetches with and without mutexes on the stored rate and the destination.
- `benchmark_game_vendor_profile.cpp` measures vendor fetches into a reusable profile with and without a mutex on the stored profile.
- `benchmark_game_dialogue_table.cpp` measures moving a dialogue table with 128 registered lines. Pass `--scripts` to measure bulk script copies, `--register` to measure replacing a 1 KiB line, or `--fetch` to compare the cached and mutex-enabled public-map fetch paths.
- `benchmark_game_dialogue_line.cpp` measures repeated 4 KiB text edits and whole-line updates with 32 next-line IDs. Pass `--move` to measure moving the same fixture.
- `benchmark_game_dialogue_script.cpp` measures deep-copying a script with 32 lines, each with 256 bytes of text and 16 next-line IDs. Pass `--locked` to enable line mutexes, or `--metadata` to measure repeated 4 KiB title and summary edits.
- `benchmark_game_hooks_dispatch.cpp` measures the built-in damage hook with zero or one registered callback.
- `benchmark_game_data_catalog.cpp` measures replacing and fetching the last item in a 512-item catalogue with and without the item map mutex. Pass `--move` to measure transferring a catalogue with 256 items, 64 recipes, and 64 loadouts, or `--blueprints` to measure copying and moving a recipe and loadout with 128 entries each.
- `benchmark_result_failure.cpp` measures creating and discarding an error result with room for a 64 KiB value.
- `benchmark_template_value_access.cpp` measures reading stored optional, variant, and tuple values and counts fallback constructions.
- `benchmark_matrix.cpp` measures rectangular double-precision matrix multiplication.
- `benchmark_graph_traversal.cpp` measures paired breadth-first and depth-first traversals of a 64-vertex graph.
- `benchmark_pool_trie.cpp` measures incremental pool growth and the build and lookup costs of a trie with all 255 nonzero leading bytes.
- `benchmark_json_io.cpp` measures legacy JSON parsing and cleanup, plus streaming string writes and callback counts.
- `benchmark_json_file.cpp` measures writing an 8,192-item group into a temporary directory created by the benchmark.
- `benchmark_json_stream_reader.cpp` measures streaming event traversal over short and long strings, digit runs, and whitespace.
- `benchmark_json_schema.cpp` measures validating numeric schemas of 8 to 1,024 fields.
- `benchmark_json_item_updates.cpp` measures repeated and alternating updates to the last item in a JSON group.
- `benchmark_json_serializer.cpp` measures the string output stage for a document with a 1 MiB value and counts CMA allocations.
- `benchmark_json_document.cpp` measures plain and escaped JSON Pointer lookups plus document copying.
- `benchmark_json_dom.cpp` measures decimal big-number formatting and JSON-to-DOM round trips.
- `benchmark_math_fft.cpp` measures repeated 65,536-point transforms of an impulse.
- `benchmark_voxel_mesh.cpp` measures chunk copies, frustum culling, sparse and checkerboard meshes, and local mesh replacement. With `--mixed` it measures a layered chunk containing stone, dirt, water, a ladder, and an edit. It checksums the vertices and index partitions for full, neighbor-aware, and bounded builds with lighting.
- `benchmark_voxel_block_registry.cpp --flags` measures liquid and occlusion lookups and ore classification across all built-in block IDs, with a checksum for each pair of predicates.
- `benchmark_game_achievement.cpp` measures completion checks and progress updates with optional goal and map locks. With `--copy` it measures copying achievements and replacing their goal maps with zero, one, or 128 goals.
- `benchmark_game_experience_table.cpp` measures eight- and 2,048-threshold lookups and edits with and without optional locking. With `--build` it measures replacing and generating 4,096 thresholds.
- `benchmark_game_economy_catalog.cpp` measures price lookups, catalog replacement, copy, and move. With `--records` it measures copying one price record and reading its five fields.
- `benchmark_game_quest_storage.cpp` measures quest copy and move, text replacement, and reward replacement. With `--copy-rewards` it measures copying quests with empty, one-item, and 32-item reward lists, including sources with spare capacity.
- `benchmark_game_progress_tracker.cpp` measures bulk quest replacement, tracker copy, and tracker move. With `--locked` it enables optional tracker and map mutexes before timing.
- `benchmark_voxel_generation.cpp --ores` compares ore-only generation on prepared terrain, combined terrain and ore generation, and a base-terrain control. A shallow-terrain fixture sets the requested ore depths below the world floor. It checksums every generated chunk outside the timed intervals.
- `benchmark_voxel_generation.cpp --context-cache` measures cached standalone and region generation calls, with fresh region chunks as a control. It checks generation signatures and region block checksums across builds.
- `benchmark_voxel_generation.cpp --resumed-stages` times fluids, decoration, and configured structures after their prerequisite stages, with fresh base terrain and caves as controls. The fluid cases include flat and uneven terrain and a custom selector whose call trace is checked across builds.
- `benchmark_voxel_generation.cpp --height-samples` compares terrain generation at default and minimum biome zone widths, with transitions disabled, with a stateful custom selector, and with ridge-enabled biome blends. It checksums the blocks and prints the custom selector's call count and trace.
- `benchmark_game_voxel_snapshot.cpp` measures full, border, and clipped copies separately with `--terrain`. The fixtures use layered mixed terrain and a chunk whose materialized sections start near the top. Use `--edited` to snapshot both fixtures after player removals and placements, or `--sparse` to place two non-air blocks in the first, middle, or last section of an otherwise empty chunk.
- `benchmark_game_voxel_block_edit.cpp` compares repeated writes, block replacements and break-and-restore pairs with linear and indexed override lists. It reports per-edit times, final revisions and block checksums.
- `benchmark_game_voxel_block_reads.cpp` compares current block, generated block and player-modified lookups on mixed terrain with no overrides, linear and indexed override lists, and a chunk whose overrides were all restored. Each lookup sequence is validated against its expected checksum.
- `benchmark_game_voxel_region_io.cpp` measures file save and reload durations and allocations for empty, single-chunk, and multi-chunk regions with one or four materialized sections per chunk. With `--load-only` it writes each fixture once and times repeated loads. With `--dense-load` it times reloading a region with all 1,024 slots occupied. With `--name` it checks exact region filenames and measures formatting with fresh or reused output strings. With `--copy-chunk` it measures in-memory slot replacement for an empty chunk and layered terrain with zero, two, and 4096 edits and verifies that each saved copy serializes to the same bytes as its source.
- With `--coordinates`, the same benchmark measures reads and writes in a loaded chunk, missing-chunk air writes, and out-of-range reads. The fixture starts at negative world coordinates and checks block values and error statuses.
- `benchmark_voxel_biome_selection.cpp` times biome lookup over mixed-sign coordinates for default and custom multi-biome configurations and for a single biome with size control enabled and disabled. It prints a checksum of the selected biome indices for each fixture.
- `benchmark_voxel_config_validation.cpp` measures default configuration validation and configurations whose rules share a 32-block owned or external tree template.
- `benchmark_voxel_config_codec.cpp --signature-policies` measures direct hashing and generation context creation across all four cross-chunk policies for the default configuration and with additional feature rules. It prints both signatures for compatibility checks.
- `benchmark_voxel_config_codec.cpp --template-clear` measures clearing a full tree-template table, with refill outside the timed interval. Use `--tree-indices` to measure the saved-config codec with indexed biome templates, or `--decode-tree-indices` to time decoding after a single setup encode.
- `benchmark_voxel_config_codec.cpp --template-updates` measures biome and feature setters with the default template table plus one imported slot and with a full table. It checks in-place updates for single-owner slots and rejection when another owner has a direct or indexed reference in a full table.
- `benchmark_voxel_tree_placement.cpp` measures successful placement, successful placement checks, and rejection at a chunk edge or occupied first block for built-in oak and pine templates. It checksums the placed blocks outside the measured intervals. Pass `--generated` to measure the guarded terrain-generation writer without creating player overrides.
- `benchmark_networking_event_loop.cpp` measures UDP socket waits with one, 48, 64, or 96 registrations. It covers write-only, combined read/write, and a sparse read-only workload with datagrams on three of 96 sockets. Every fixture checks the total and readable counts and reports allocations. The `--interest-updates` mode times adding and removing read interest on an existing write registration and checks its position in the read list.
- `benchmark_networking_connection_statistics.cpp` measures statistics reads on idle and active connections with thread safety enabled. It checks queue depth, bytes in the lane window, and the computed lane rate with both a fixed clock and a steady clock. Pass `--active` to isolate the steady-clock active case.
- `check_cma_thread_exit.cpp` and `check_scma_thread_exit.cpp` verify that each allocator can disable and reenable thread safety after a worker exits with two outstanding lock acquisitions. Build with `LIBFT_INTERNAL_HEADERS` and run each check in a separate process with a timeout.
- `benchmark_big_number_base_conversion.cpp` measures exact round trips and allocation counts for short and wide hexadecimal, two binary lengths up to 1024 bits, 256-digit octal and ternary, and shorter ternary and decimal inputs.
- `benchmark_big_number_multiplication.cpp` compares single-digit, short, dense, sparse, and unequal-width products. It reports checksums and allocation counts, including products that need heap scratch storage.
- `benchmark_big_number_addition.cpp` measures equal-width and unequal-width addition, short and full carry chains, and addition by zero. Pass `--subtract` for corresponding subtraction cases, or `--cancel-leading` for subtraction that cancels leading digits. It reports a checksum of the sign and all result digits plus allocation counts.
- `benchmark_big_number_append.cpp --text-controls` measures short and wide clean input, filtered text, and appending a suffix from the number's own digits with and without growth.
- `benchmark_big_number_append.cpp --assign-controls` measures decimal assignment from short, medium, and wide strings, including assignment from a suffix of the number's own digits. It checks output lengths and compares checksums and allocation counts.
- `benchmark_big_number_append.cpp --unsigned-controls` compares repeated appends of the largest unsigned 64-bit value with mixed-width and one- or two-digit batches.
- `check_api_https_memory_transport.cpp` verifies two HTTPS requests over one certificate-checked OpenSSL memory transport. Pass the local CA certificate, server certificate, and server key in that order. It checks the request bytes and exact 64 KiB fixed-length and chunked replies.
- `benchmark_vector_insert.cpp` measures scalar insertion at the head, middle, and end with reserved capacity. It checks the returned iterator and the order of all elements.
- `benchmark_vector_push_back.cpp` measures scalar copy and move appends with reserved capacity and through normal growth. Each run verifies the complete element sequence.
- `benchmark_game_world_delta_snapshot.cpp` measures snapshot encoding, decoding, and encoding allocations for two and 4,096 edits. It reuses the output buffer by default. Use `--cold` for an empty buffer or `--grow` for one byte less than the required capacity. Add `--chunk` to measure standalone chunk serialization, including an unedited chunk.
- `benchmark_game_voxel_save.cpp` times the terrain codec, temporary file creation, writes, and atomic replacement separately. Run it from an empty working directory reserved for the benchmark.
- `benchmark_game_voxel_section_decode.cpp` measures in-memory chunk decoding with zero to 16 materialized sections and palettes of up to 256 entries. It checks every decoded block against the source. Compile with `LIBFT_TEST_BUILD` to enable `--bounded`, which exercises the reader used for region files and framed snapshots.
- `benchmark_game_voxel_chunk_header.cpp` measures the bounded reader on a valid chunk and on a rejected header and reports allocation counts. Compile the benchmark source with `LIBFT_TEST_BUILD` to expose the bounded entry point.

- `benchmark_api_http_plain.cpp` measures streaming chunk decoding for a response with 1,024 small payloads and a trailer.
- `benchmark_api_http_response.cpp` measures HTTP/1.1 over loopback with `Test/tools/verify_api_http_response.py`. Pass `--stream-body-size` to check binary streaming with fixed-length, close-delimited and chunked replies. The verifier also checks split reads, truncated bodies and callback cancellation. To run the binary streaming fixtures over HTTPS, also pass `--tls-certificate`, `--tls-key` and `--tls-authority` for a loopback test certificate valid for 127.0.0.1.
- `benchmark_api_http_chunk_scan.cpp` compares rechecking the entire body with resuming from the previous read for a chunked response delivered in 256-byte reads.
- `benchmark_http2_frame_codec.cpp` measures encoding and decoding a 16 KiB HTTP/2 frame in an OpenSSL-enabled build.
- `benchmark_http2_header_codec.cpp` measures serializing and parsing 24 header fields with 1 KiB values in an OpenSSL-enabled build.
- `benchmark_http2_stream_append.cpp` measures appending a 16 KiB payload to a fresh stream and updating receive windows.
- `benchmark_http2_stream_windows.cpp` measures changing the initial receive window with 4,096 active streams.
- `benchmark_api_connection_pool_key.cpp` measures building a connection key on an existing handle with the pool disabled. Run with `--cold` to recreate the handle between acquisitions and include the cost of fresh key storage.
- `benchmark_api_retry_circuit.cpp` measures successful circuit checks with 1,024 other destinations holding recorded failures.
- `benchmark_api_retry_policy.cpp` measures one policy write and five reads with thread safety disabled. Build with `LIBFT_INTERNAL_HEADERS` to compare the locked retry settings snapshot (`--snapshot`) with four separate locked getters (`--getters`).
- `benchmark_networking_metrics_dispatch.cpp` measures forwarding samples to an exporter from four concurrent threads.
- `benchmark_networking_dns_cache.cpp` measures cached lookups of the first address with one and 1,024 host and service entries.
- `benchmark_observability_histogram.cpp` measures recording samples near the end of a 256-bucket histogram and exporting a long JSON label. It checks cumulative counts and reports callback and byte totals.
- `benchmark_observability_scheduler_bridge.cpp` measures submitted, started, and finished trace events with 64 spans in flight. It verifies the exported count and aggregate queue and execution times.
- `benchmark_observability_game_metrics.cpp` measures game metric dispatch from four recording threads and verifies all 400,000 callbacks.
- `benchmark_html_selector.cpp` measures exact attribute selector lookup on one node and a 1,024-sibling list, including near matches that must be skipped.
- `benchmark_html_writers.cpp` measures string serialization and buffered file serialization for 128 nodes. Build with `LIBFT_TEST_BUILD` to intercept file writes and verify byte totals.
- `benchmark_xml_writer.cpp` measures backend serialization of a document with 40 KB of text and counts allocations per write.
- `benchmark_xml_input.cpp` measures parsing of a document with a 32 KiB quoted attribute and a 512 KiB text node.
- `benchmark_xml_copy.cpp` compares direct tree copying with a serialize-and-parse round trip for 128 text nodes. Run it with `direct` and `roundtrip`.
- `benchmark_xml_dom_import.cpp` measures DOM-to-XML conversion of 16 elements with 512 KiB of text in total.
- `benchmark_dom_node_fields.cpp` measures updates to a DOM node's name, text, and existing attribute, including allocations per iteration.
- `benchmark_dom_path.cpp` measures time and allocations for four-segment DOM paths.
- `benchmark_parser_file_source.cpp` measures reading 2 MiB into a fresh Libft string, including CMA allocations per read. Use `--small` for a 4 KiB document or `--empty` for an empty file.
- `benchmark_aes_block.cpp` checks an AES-128 known-answer vector and measures chained software block decryption.
- `benchmark_encryption_aead.cpp` measures one-shot AES-128-GCM encryption of 64-byte messages with 12-byte IVs and verifies the final round trip. Requires OpenSSL.
- `benchmark_encryption_rsa.cpp` measures legacy RSA key generation over a fixed sequence of random draws and reports a checksum of the generated keys.
- `benchmark_gpgr_shader_use.cpp` measures shader wrapper overhead with a fake GL backend on Windows or Linux.
- `benchmark_api_request_signing.cpp` measures HMAC signing of a 128 KiB request and verifies the resulting Base64 signature. Requires OpenSSL.
- `benchmark_api_request_url.cpp` measures URL preparation for a 96-byte host and a 4 KiB path. With `--host`, it measures warmed numeric host resolution and dispatch through a transport hook across four port values. With `--dispatch`, it verifies host bytes, the original path and the port across five host lengths and reports allocations. Both modes omit HTTP I/O.
- `benchmark_api_http_request_header.cpp` measures HTTP/1.1 header construction for a 4 KiB path and a 1 KiB custom header without network I/O. Run with `--fixtures` for minimal GET, typical GET, large custom headers and a JSON POST with connection close. This mode checks complete header bytes and reports CMA allocation counts.
- `benchmark_networking_worker_commands.cpp` measures median, p99, and maximum latency for 512 synchronous control commands routed to the message transport worker. Run with `--poll-only` to measure idle poll frequency and command latency with a poll-only adapter, `--udp` to measure 64 commands with a native UDP loopback socket, or `--contended` to measure elapsed time and CMA allocations for 2,048 commands from four producers.
- `benchmark_networking_pipe_poll.cpp` measures 20,000 Windows polls of a readable CRT pipe and a writable UDP socket and checks both readiness results on every iteration.
- `benchmark_networking_receive_batch.cpp` measures delivery of 128-message batches. With `--poll`, it times datagram polling before draining and verifying each batch. With `--ack`, it times acknowledgment sends, checksums the emitted bytes, and reports allocations for contiguous and gapped packet sequences. With `--close`, it times closing established in-memory connections and verifies the emitted close packets with and without debug text.
- `benchmark_api_oauth_signing.cpp` measures OAuth header construction with a 1 KiB parameter containing UTF-8 and reserved bytes, and verifies the signature. Requires OpenSSL.
- `check_api_tls_client.cpp` checks the public TLS initializer and sends a request over a verified connection. Run it with `Test/tools/verify_api_tls_client.py` and a test certificate for localhost and 127.0.0.1. Pass `--body-size 24576` to the Python verifier to check a binary response and report request time and allocations.
- `check_api_async_tls_request.cpp` sends small and large JSON requests through the async TLS API under a 1 KiB CMA allocation cap. Run it with `Test/tools/verify_api_async_tls_request.py`, the probe executable, and a loopback test certificate and key.
- `check_api_https_request.cpp` checks buffered and streaming HTTPS JSON sends under the same cap. Use the TLS verifier with `--mode buffered` or `--mode streaming`.
- `benchmark_encryption_setup.cpp` measures the legacy 1 MiB transform and, with OpenSSL enabled, one-shot HMAC and BLAKE2 rejection of an invalid digest length.
- `benchmark_cross_process_memory.cpp` measures writing a 256 KiB payload through a named Windows mapping.
- `benchmark_stack_trace.cpp` measures repeated lookup of one executable frame after an initial symbolization. On Linux it also measures printing a 16-frame batch. Build with debug information and make addr2line available.
- `benchmark_system_pid_line.cpp` measures formatting the native process ID into a caller-provided buffer.
- `benchmark_regex.cpp` measures repeated and alternating capture-count queries and a match count across a 512 KiB string.
- `check_regex_locale.cpp` checks matching before, during, and after a custom C++ locale. Link with `-static-libstdc++` when running this check with CMA overrides on MinGW.
- `check_regex_match_allocation.cpp` uses the test build, internal headers and CMA global overloads to verify that a native match allocation is denied and a retry succeeds. Link against the complete Libft test archive.
- `benchmark_system_locale.cpp` measures case-folding and collation. Use `--fixtures` to compare short and long C-locale inputs, ambient selection, and a supported named locale.
- `benchmark_environment_snapshot.cpp` measures environment snapshots. Use `--fixtures` for unchanged capture and restore, changing entry counts, and an 8 KiB variable value. Pass `--restore-plan` to compare unchanged restores, one or four variable changes, and rejection of an invalid final entry. This mode verifies values and reports CMA allocations.
- `benchmark_system_file_copy.cpp` measures descriptor-based file copies. Pass `--sizes` to compare 4 KiB, 128 KiB and 4 MiB files with byte-for-byte verification.
- `benchmark_system_directory_copy.cpp` measures recursive copies to fresh and existing destinations and verifies every directory and binary file in each fixture. Pass `--file-api` to measure `file_copy_directory()` on the same fixtures.
- `benchmark_yaml_dom_bridge.cpp` measures conversion of a 512-entry YAML mapping into an empty DOM document and replacement of an existing DOM root.
- `benchmark_yaml_parse.cpp` measures time and allocations for parsing and freeing a 256-entry mapping.
- `benchmark_yaml_reader.cpp` measures splitting and trimming 512 padded lines with 512-byte payloads.
- `benchmark_yaml_writer.cpp` measures serializing a 512-entry mapping through the memory backend.

Each source is a separate executable. From the Libft root, link it against a freshly built archive for your platform and configuration. This MinGW example uses the archive from a Windows voxel build. Set `$archive` to the path printed by your build and use the corresponding configuration flags.

```powershell
$archive = 'build/archives/Full_Libft_ft_vox_cfg3075396341.a'
g++ -std=c++17 -O2 -DLIBFT_INTERNAL_HEADERS -DGAME_USE_VOXEL_REGION_BACKEND `
    Test/Efficiency/Standalone/benchmark_basic_text.cpp `
    $archive -lws2_32 -ldbghelp -lz -lwinmm -o build/basic-text-bench.exe
./build/basic-text-bench.exe
```

For a comparison, build the same benchmark source against each revision's headers and archive. Use the same compiler flags and fixture, then run each executable several times on the same machine. Use the regular Libft tests for pass or fail results.
