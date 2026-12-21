# BMP API, lifecycle, and allocation coverage ledger

The [third implementation batch](lifecycle_implementation_batch_2000.md#bmp-43) lists 43 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Count-only native-Windows audit of `Libft/Modules/BMP/bmp.hpp` and `bmp.cpp` against the exact FT_TEST bodies in `Libft/Test/Test/test_bmp.cpp` and whole-tree BMP API searches. A grouped FT_TEST assertion counts as covered for the specific call and expected status it asserts; splitting that body for readability is test refactoring, not missing coverage. Missing IDs are distinct uncovered behaviors, overloads, receiver states, and allocation sites. Strengthening IDs capture uncovered postconditions for an already-tested operation.

No source or test files were changed. No builds or tests were run. Input fixtures described here are bounded valid-format/header mutations and ordinary allocation/file-error cases.

## Public declaration coverage map

| Declaration group | Exact current FT_TEST evidence | Remaining coverage |
|---|---|---|
| `initialize()` / `destroy()` / destructor | `test_bmp_empty_resize_and_extreme_brightness` initializes empty, calls destroy once, then reinitializes RGB. Other tests rely on destructor cleanup. | Exact default state is BMP-L01; assert init/destroy fields in that existing body via BMP-L13. Destroy no-op states are BMP-L07/L08; pixel/mutex cleanup is BMP-L06. Duplicate-initialize aborts are BMP-L14–L17. |
| `initialize(path, max)` | `test_bmp_loads_sample_through_file_api` successful load only. | Path guards/open failure/max boundaries/staging allocation are BMP-F01–F07. Native seek, tell and read cases are in the [file I/O follow-up](bmp_io_fault_followup.md). |
| `initialize(bytes, size, max)` | `test_bmp_loads_24_bit_pixels_as_rgba`, top-down 32-bit and padded 24-bit; `test_bmp_rejects_truncated_and_oversized_inputs`, `...dimension_overflow`, `...unsupported_format_fields`. | Grouped assertions count as covered for their exact returned statuses; uncovered header/row arithmetic branches have separate IDs below. |
| `initialize_rgb` | `test_bmp_initializes_from_rgb_values`, `...rgba_values_and_edits_pixels`, and `...rejects_rgb_input_errors`. | The five asserted rejection results are covered despite being grouped. Height arithmetic and allocation rollback remain BMP-R06/R07. |
| `move` | `test_bmp_move_transfers_decoded_pixels`, `test_bmp_move_source_can_release_its_retained_mutex`. | Existing source-retention and pixel-transfer paths are covered. Self-move, destroyed source, reinitializing moved-from source, and replacement of a populated destination remain BMP-L02–L05. |
| `encoded_size`, `encode`, `save` | `test_bmp_encodes_24_and_32_bit_buffers`, `...rejects_encode_buffer_errors`, `...encode_clears_padding_and_keeps_the_buffer_tail`, `...saves_rgb_values_and_round_trips`. | Asserted grouped invalid statuses are covered; missing output postconditions and independent API cases remain under BMP-E. |
| Pixel access and transforms | `test_bmp_rejects_invalid_pixel_coordinates_and_outputs`, transform/color tests, crop/resize fixtures and integer-reference resize. | Asserted null-red and x/y status results are covered despite grouping. Null green/blue/alpha outputs and failed-set no-mutation postconditions remain outstanding; crop/resize allocation rollback is untested. |
| Optional thread safety | `test_bmp_thread_safety_controls`, `test_bmp_rgb_operations_with_thread_safety`, and retained-mutex move case. | Successful transitions/idempotent enable covered. Disable no-op and both deterministic enable allocation failures are BMP-L09–L11. |
| Error/status accessors | No test body calls `get_error()` or `get_error_str()`. | Exact last-error observation and string mapping remain BMP-E01/E02. |

## Lifecycle and mutex ownership

`bmp_image` is a manually managed owner of a `new[]` RGBA buffer and optional heap recursive mutex. The test build exposes fields, so state assertions can read `_initialised_state`, `_pixels`, dimensions, and `_mutex` without re-creating private layout. `move` destroys the destination first, transfers pixel storage and state only, and leaves the source in destroyed state while retaining its mutex. The source mutex is released when `destroy()` is called after the move.

| ID | Status | One-test behavior / exact result | Existing-body evidence / source path |
|---|---|---|---|
| BMP-L01 | MISSING | Assert a default-constructed image has state `UNINITIALISED`, null pixels/mutex, and zero dimensions. | No exact constructor-state assertion exists. Initialization and destruction are separate behaviors below. |
| BMP-L02 | MISSING | Move into an initialized destination holding a nonempty image; assert destination replaces old pixels/dimensions with source contents and source is emptied/destroyed. | Existing move destination is initialized but empty (`test_bmp_move_transfers_decoded_pixels`); no replacement-owner case. |
| BMP-L03 | MISSING | After moving an initialized image, successfully reinitialize and use the moved-from source. | Existing body asserts source `is_initialised()==FT_FALSE` but never retries the source. |
| BMP-L04 | MISSING | Move a source already in `DESTROYED` state; call succeeds and destination receives destroyed/empty state. | `move` rejects only `UNINITIALISED`; no destroyed-source body. |
| BMP-L05 | MISSING | Self-move returns success and leaves image pixels/dimensions/state unchanged. | Explicit `this == &other` branch; no self-move call. |
| BMP-L06 | MISSING | Directly destroy an initialized pixel-owning image with thread safety enabled; assert pixels and mutex are released/null, dimensions are zero, and state is destroyed. | No existing body directly destroys a pixel-owning, mutex-enabled image; moved-from mutex cleanup is a different state. |
| BMP-L07 | MISSING | Direct `destroy()` on an uninitialized image returns `FT_ERR_SUCCESS` and preserves uninitialized empty state. | Source has an early successful no-op; no direct call in a test body. |
| BMP-L08 | MISSING | Direct `destroy()` on an already-destroyed image with no mutex returns success. | Distinct receiver state from L07; no repeated destroy assertion. |
| BMP-L09 | MISSING | `disable_thread_safety()` when no mutex is present returns success and remains disabled. | Existing controls disable only after successful enable. |
| BMP-L10 | MISSING | With initialized image and mutex absent, cap CMA below `sizeof(pt_recursive_mutex)`; `enable_thread_safety()` returns `FT_ERR_NO_MEMORY`, leaves mutex null/disabled, then retries after cap reset. | `new (nothrow) pt_recursive_mutex` uses project global new override to call `cma_malloc`; deterministic exact-size cap. No test currently sets CMA limits in BMP tests. |
| BMP-L11 | MISSING | Set `pt_recursive_mutex_fail_native_allocation_for_test`; `enable_thread_safety()` returns the injected error, leaves mutex null/disabled, and retry succeeds. | Thread-local PThread fixture is consumed by recursive mutex initialization; current successful transition tests do not use it. |
| BMP-L12 | STRENGTHEN | Extend `test_bmp_move_transfers_decoded_pixels` to assert source `_initialised_state == DESTROYED`, zero dimensions/null pixels and destination `INITIALISED` state. | Existing body proves source predicate false and destination pixels/dimensions remain usable; this strengthens the exact postcondition without adding a separate move scenario. |
| BMP-L13 | STRENGTHEN | In `test_bmp_empty_resize_and_extreme_brightness`, assert exact initialized state/empty fields after `initialize()`, then exact destroyed state/empty fields after `destroy()`. | The body already performs both calls on the ordinary no-mutex image; assertions are currently only return-code checks. |
| BMP-L14 | MISSING | On an already-initialized image, a second no-argument `initialize()` triggers lifecycle abort. | Distinct overload; abort guard precedes any lock or owned local. Use a valid normally constructed image and a death-test boundary. |
| BMP-L15 | MISSING | On an already-initialized image, `initialize(valid_path)` triggers lifecycle abort. | Path overload guard precedes path validation, file opening, and owned locals. Provide a benign valid path; abort occurs before it is opened. |
| BMP-L16 | MISSING | On an already-initialized image, `initialize(valid_bytes, valid_size)` triggers lifecycle abort. | Byte-span overload guard precedes lock and decode. Use bounded valid fixture bytes. |
| BMP-L17 | MISSING | On an already-initialized image, `initialize_rgb(valid_data, valid_dimensions)` triggers lifecycle abort. | RGB overload guard precedes lock and allocation. Use a bounded valid RGB fixture. |
| BMP-L18 | MISSING | After successful `destroy()`, `get_error()` remains callable and returns the destroyed-state error value (`FT_ERR_SUCCESS`). | No existing body calls the diagnostic getter in destroyed state. |
| BMP-L19 | MISSING | After successful `destroy()`, `get_error_str()` remains callable and reports the destroyed-state error string. | No existing body calls the diagnostic string getter in destroyed state. |

## File and in-memory decode inputs

The current malformed-input tests combine multiple independent calls. Under the requested one-case-per-FT_TEST count, assertions in one grouped body do not substitute for standalone cases below. The exact current grouping is called out so the cases can be separated without inventing new branch premises.

| ID | Status | One-test behavior / exact result | Existing-body evidence / source branch |
|---|---|---|---|
| BMP-D01 | MISSING | `initialize(nullptr, valid_size)` returns `FT_ERR_INVALID_POINTER`, leaves decoded fields empty and state destroyed. | `bmp_decode` null input guard is uncovered. |
| BMP-D02 | MISSING | Nonnull data shorter than the 54-byte file/DIB header returns `FT_ERR_OUT_OF_RANGE`. | Existing truncated body uses 61-byte input; it reaches pixel-row truncation instead. |
| BMP-D03 | MISSING | Buffer overload with `maximum_file_size == 0` returns `FT_ERR_OUT_OF_RANGE`. | No zero maximum call. |
| BMP-D04 | COVERED | Buffer overload with maximum above `BMP_HARD_MAX_FILE_SIZE` returns `FT_ERR_OUT_OF_RANGE`. | Asserted in `test_bmp_rejects_truncated_and_oversized_inputs`; grouped with two other decode rejection calls. |
| BMP-D05 | COVERED | Valid fixture whose actual size exceeds caller maximum returns `FT_ERR_OUT_OF_RANGE`. | Asserted in `test_bmp_rejects_truncated_and_oversized_inputs`; grouped with two other decode rejection calls. |
| BMP-D06 | MISSING | Invalid BMP signature returns `FT_ERR_INVALID_ARGUMENT`. | No signature mutation/call. |
| BMP-D07 | MISSING | DIB header size below 40 returns `FT_ERR_INVALID_ARGUMENT`. | No minimum DIB-size fixture. |
| BMP-D08 | MISSING | DIB header size extending past available file bytes returns `FT_ERR_INVALID_ARGUMENT`. | Separate parser bounds condition; no body. |
| BMP-D09 | MISSING | Pixel offset before `14 + dib_header_size` returns `FT_ERR_INVALID_ARGUMENT`. | Existing unsupported-fields body sets offset 61, which is after metadata and fails later as truncated row data; it does not reach this guard. |
| BMP-D10 | MISSING | Pixel offset equal to or beyond file size returns `FT_ERR_INVALID_ARGUMENT`. | No exact offset-end fixture. |
| BMP-D11 | MISSING | Width zero returns `FT_ERR_INVALID_ARGUMENT`. | Separate width validation input; no body. |
| BMP-D12 | MISSING | Negative width returns `FT_ERR_INVALID_ARGUMENT`. | Distinct invalid input from width zero, same predicate; no body. |
| BMP-D13 | MISSING | Height zero returns `FT_ERR_INVALID_ARGUMENT`. | No height-zero body. |
| BMP-D14 | MISSING | Height `INT32_MIN` returns `FT_ERR_INVALID_ARGUMENT`. | Dedicated representability guard; no body. |
| BMP-D15 | MISSING | Plane count other than one returns `FT_ERR_INVALID_ARGUMENT`. | No plane-field mutation. |
| BMP-D16 | COVERED | Unsupported bit depth returns `FT_ERR_INVALID_ARGUMENT`. | Asserted in `test_bmp_rejects_unsupported_format_fields`; grouped with compression and pixel-offset calls. |
| BMP-D17 | COVERED | Non-`BI_RGB` compression returns `FT_ERR_INVALID_ARGUMENT`. | Asserted in `test_bmp_rejects_unsupported_format_fields`; grouped with bit-depth and pixel-offset calls. |
| BMP-D18 | COVERED | Input that ends partway through the first pixel row returns `FT_ERR_INVALID_ARGUMENT`. | The 61-byte input in `test_bmp_rejects_truncated_and_oversized_inputs` reaches the partial-row branch; grouped with max-size calls. |
| BMP-D19 | MISSING | Complete first row but truncated later rows returns `FT_ERR_INVALID_ARGUMENT`. | Safe fixture: small width, two declared rows, one complete row in backing span; reaches `height > remaining / row_size`. This later-row branch is distinct from D18. |
| BMP-D20 | MISSING | Header height exceeding `maximum_file_size / row_size` is rejected as `FT_ERR_OUT_OF_RANGE`. | Mutate only height to a moderate value above the safe computed limit; arithmetic guard precedes any pixel allocation/read. |
| BMP-D21 | MISSING | Width passing encoded-row bound but exceeding `maximum_file_size / 4` RGBA storage bound is rejected. | Use a 24-bit fixture with width in the gap between the encoded row bound and RGBA limit; exact branch has no current fixture. |
| BMP-D22 | MISSING | Height passing file-row bound but exceeding `maximum_file_size / (width * 4)` decoded-pixel bound is rejected. | Use width 4 / 24-bit rows and a height between the row-byte and RGBA-pixel limits; arithmetic-only header mutation, no allocation occurs. |
| BMP-D23 | MISSING | Data decode pixel allocation failure returns `FT_ERR_NO_MEMORY`, leaves fields empty/state destroyed, and retry after reset succeeds. | `bmp_decode` uses `new (nothrow) uint8_t[pixel_size]`, wired to exact CMA request; no allocation-failure test. |

## File-backed loading and RGB import

| ID | Status | One-test behavior / exact result | Evidence |
|---|---|---|---|
| BMP-F01 | MISSING | `initialize(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Path null guard; no test. |
| BMP-F02 | MISSING | `initialize("")` returns `FT_ERR_INVALID_ARGUMENT`. | Empty path guard is a separate invalid input case. |
| BMP-F03 | MISSING | A valid nonempty path to a missing file returns `FT_ERR_FILE_OPEN_FAILED`. | Only successful file-backed load is tested. Use a unique nonexistent leaf under the existing test directory and clean it if unexpectedly present. |
| BMP-F04 | MISSING | File overload with maximum zero returns `FT_ERR_OUT_OF_RANGE`. | Path overload rejects before opening; current maximum tests call only the byte-span overload. |
| BMP-F05 | MISSING | File overload with maximum above hard limit returns `FT_ERR_OUT_OF_RANGE`. | Same path-specific preflight is independently uncovered. |
| BMP-F06 | MISSING | Caller maximum smaller than the existing BMP file returns `FT_ERR_OUT_OF_RANGE`, closes the stream and leaves the receiver destroyed after partial work. | The existing smaller-max test calls the memory overload. The file overload currently returns without transitioning a fresh receiver to destroyed. [File I/O follow-up](bmp_io_fault_followup.md) |
| BMP-F07 | MISSING | Fail the path overload's file-staging allocation after stream setup and rewind. Require `FT_ERR_NO_MEMORY`, a closed stream, empty destroyed receiver and successful retry. | The current code leaves a fresh receiver uninitialized. Select only the file-length allocation after the translated path and stream mutex allocations succeed. [File I/O follow-up](bmp_io_fault_followup.md) |
| BMP-F08 | SUPERSEDED | File seek, tell and read cases are enumerated in BMP-FIO-01–09. | [File I/O follow-up](bmp_io_fault_followup.md) |
| BMP-R01 | COVERED | `initialize_rgb(nullptr, valid width/height, FT_FALSE)` returns `FT_ERR_INVALID_ARGUMENT`. | Asserted in `test_bmp_rejects_rgb_input_errors`; grouped with four other RGB rejection calls. |
| BMP-R02 | COVERED | `initialize_rgb(valid data, 0, positive height, FT_FALSE)` returns `FT_ERR_INVALID_ARGUMENT`. | Asserted in `test_bmp_rejects_rgb_input_errors`; grouped with four other RGB rejection calls. |
| BMP-R03 | COVERED | `initialize_rgb(valid data, positive width, 0, FT_FALSE)` returns `FT_ERR_INVALID_ARGUMENT`. | Asserted in `test_bmp_rejects_rgb_input_errors`; grouped with four other RGB rejection calls. |
| BMP-R04 | COVERED | `initialize_rgb(valid data, 1, 1, static_cast<ft_bool>(2))` returns `FT_ERR_INVALID_ARGUMENT`. | Asserted in `test_bmp_rejects_rgb_input_errors`; grouped with four other RGB rejection calls. |
| BMP-R05 | COVERED | RGB import width exceeding image hard limit returns `FT_ERR_OUT_OF_RANGE`. | Asserted in `test_bmp_rejects_rgb_input_errors`; grouped with four other RGB rejection calls. |
| BMP-R06 | MISSING | RGB import height exceeding `BMP_HARD_MAX_FILE_SIZE / (width * 4)` returns `FT_ERR_OUT_OF_RANGE`. | Distinct size arithmetic validation from width; no body. |
| BMP-R07 | MISSING | Fail `initialize_rgb`'s exact RGBA `new[]` request; expect `FT_ERR_NO_MEMORY`, zero fields/state destroyed, then retry after cap reset. | `new (nothrow) uint8_t[pixel_size]` uses CMA override; no BMP allocation failure test. |

## Encoding, saving, pixel arguments, and transforms

| ID | Status | One-test behavior / exact result | Existing-body evidence |
|---|---|---|---|
| BMP-E01 | MISSING | After one operation returns a non-success status, `get_error()` returns that exact status. | No call to `get_error` exists. Use a valid initialized image; do not query while uninitialized because source aborts. |
| BMP-E02 | MISSING | `get_error_str()` returns the library string for the last operation status. | No call to `get_error_str`; same initialized receiver. |
| BMP-E03 | MISSING | `encoded_size(valid depth, nullptr)` returns `FT_ERR_INVALID_POINTER`. | Null output pointer guard not tested. |
| BMP-E04 | MISSING | `encoded_size` on initialized empty image returns `FT_ERR_INVALID_ARGUMENT` and zeros output size. | Existing empty-image test checks resize only. |
| BMP-E05 | COVERED | `encode(nullptr, enough size, &written, valid depth)` returns `FT_ERR_INVALID_POINTER`. | Asserted in `test_bmp_rejects_encode_buffer_errors`; grouped with other encode precondition calls. |
| BMP-E06 | COVERED | `encode(valid buffer, enough size, nullptr, valid depth)` returns `FT_ERR_INVALID_POINTER`. | Asserted in `test_bmp_rejects_encode_buffer_errors`; grouped with other encode precondition calls. |
| BMP-E07 | STRENGTHEN | Encode buffer one byte too small returns `FT_ERR_OUT_OF_RANGE`, leaves `written_size == 0`, and leaves the entire output sentinel unchanged. | Status is asserted in `test_bmp_rejects_encode_buffer_errors`; output size and buffer preservation are not. |
| BMP-E08 | COVERED | Unsupported bit depth to `encoded_size` returns `FT_ERR_INVALID_ARGUMENT`. | Asserted in `test_bmp_rejects_encode_buffer_errors`; grouped with other encode calls. |
| BMP-E09 | COVERED | Unsupported bit depth to `encode` returns `FT_ERR_INVALID_ARGUMENT`. | Asserted in `test_bmp_rejects_encode_buffer_errors`; written-size postcondition is outside this coverage claim. |
| BMP-E10 | MISSING | A valid 24-bit output file saved with explicit `BMP_BIT_DEPTH_RGB24` loads with alpha 255 and expected RGB pixels. | Current `save` round-trip uses default 32-bit RGBA; 24-bit coverage is only caller-buffer `encode`. |
| BMP-E11 | MISSING | `save(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Null path guard not tested. |
| BMP-E12 | MISSING | `save("")` returns `FT_ERR_INVALID_ARGUMENT`. | Empty path guard is distinct from null path. |
| BMP-E13 | MISSING | Saving an initialized empty image with no pixel buffer returns `FT_ERR_INVALID_POINTER`. | No direct save call on empty image. |
| BMP-E14 | MISSING | Invalid bit depth passed to `save` returns `FT_ERR_INVALID_ARGUMENT` without creating/truncating a file. | Save's direct invalid-depth path is untested. |
| BMP-E15 | MISSING | Fail `save`'s exact encoded-file `new[]` buffer request; expect `FT_ERR_NO_MEMORY`, unchanged image, and no output file opened. | Per-request cap below computed encoded size; object is prepared before cap. This site occurs before `su_fopen`. |
| BMP-E16 | MISSING | `save` to a valid image and missing-parent output path returns `FT_ERR_FILE_OPEN_FAILED`, preserving source image. | No file-open failure case; use a fixed absent parent in test temp directory, no native syscall fault needed. |
| BMP-E17 | COVERED | `get_pixel` with null red output returns `FT_ERR_INVALID_POINTER`. | Asserted in `test_bmp_rejects_invalid_pixel_coordinates_and_outputs`; grouped with coordinate checks. |
| BMP-E18 | MISSING | `get_pixel` with null green output returns `FT_ERR_INVALID_POINTER`. | Existing body passes nonnull green output. |
| BMP-E19 | MISSING | `get_pixel` with null blue output returns `FT_ERR_INVALID_POINTER`. | Existing body passes nonnull blue output. |
| BMP-E20 | MISSING | `get_pixel` with null alpha output returns `FT_ERR_INVALID_POINTER`. | Existing body passes nonnull alpha output. |
| BMP-E21 | COVERED | `get_pixel` x coordinate equal to width returns `FT_ERR_OUT_OF_RANGE`. | Asserted in `test_bmp_rejects_invalid_pixel_coordinates_and_outputs`; grouped with other invalid-argument calls. |
| BMP-E22 | COVERED | `get_pixel` y coordinate equal to height returns `FT_ERR_OUT_OF_RANGE`. | Asserted in `test_bmp_rejects_invalid_pixel_coordinates_and_outputs`; grouped with other invalid-argument calls. |
| BMP-E23 | STRENGTHEN | `set_pixel` x coordinate equal to width returns `FT_ERR_OUT_OF_RANGE` without changing pixels. | Status is asserted in `test_bmp_rejects_invalid_pixel_coordinates_and_outputs`; unchanged-pixel postcondition is not. |
| BMP-E24 | STRENGTHEN | `set_pixel` y coordinate equal to height returns `FT_ERR_OUT_OF_RANGE` without changing pixels. | Status is asserted in `test_bmp_rejects_invalid_pixel_coordinates_and_outputs`; unchanged-pixel postcondition is not. |
| BMP-E25 | MISSING | `set_pixel(x, y, r, g, b)` uses default alpha 255. | Existing edit explicitly passes alpha 130. |
| BMP-E26 | MISSING | `crop` allocation failure returns `FT_ERR_NO_MEMORY`, preserving old pointer/dimensions/pixels, then succeeds on retry. | `crop` allocates replacement before freeing old pixels; `new[]` request is exact `crop_width * crop_height * 4`; no cap/failure body. |
| BMP-E27 | MISSING | `resize_nearest` allocation failure returns `FT_ERR_NO_MEMORY`, preserving original image and retrying after cap reset. | Replacement allocation precedes old-buffer release; exact request is target width*height*4. Current resize tests only success/bounds. |
| BMP-E28 | RETIRED | Save write and close fault proposal overlaps BMP-P43. | [File I/O follow-up](bmp_io_fault_followup.md) |

## Lifecycle guard cases and historic reconciliation

Lifecycle cases are BMP-L01–L60. Ordinary API, parser, file, RGB, encode, pixel, and transform cases are BMP-D01–D23, BMP-F01–F08, BMP-R01–R07, and BMP-E01–E27. Grouped rejection bodies are covered for their asserted results; splitting them is test refactoring. Each guarded public entrypoint/state pair is independently listed in BMP-L20–L60; diagnostic getters abort only for uninitialised state (L58/L59) and remain callable in destroyed state (BMP-L18/L19). `destroy()`, `disable_thread_safety()`, and `is_initialised()` intentionally have no lifecycle abort guard.

For BMP-L20–L60, the test harness already provides `test_expect_sigabrt_signal` with a Windows signal-capture branch. Use a normally constructed persistent image fixture; for destroyed-state cases, initialize it normally and call `destroy()` with no mutex. Supply valid ordinary arguments so lifecycle guards are reached first. Do not use zero-filled object storage or unsafe invalid-object setup.

| ID | Status | Scope | Reason held / exact correction |
|---|---|---|---|
| BMP-L20 | MISSING | `data()` aborts in uninitialised state. | Isolated death assertion with a normally constructed image. |
| BMP-L21 | MISSING | `data()` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; no mutex is retained. |
| BMP-L22 | MISSING | `width()` aborts in uninitialised state. | Isolated death assertion with a normally constructed image. |
| BMP-L23 | MISSING | `width()` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; no mutex is retained. |
| BMP-L24 | MISSING | `height()` aborts in uninitialised state. | Isolated death assertion with a normally constructed image. |
| BMP-L25 | MISSING | `height()` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; no mutex is retained. |
| BMP-L26 | MISSING | `pixel_size()` aborts in uninitialised state. | Isolated death assertion with a normally constructed image. |
| BMP-L27 | MISSING | `pixel_size()` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; no mutex is retained. |
| BMP-L28 | MISSING | `enable_thread_safety()` aborts in uninitialised state. | No arguments precede the lifecycle guard. |
| BMP-L29 | MISSING | `enable_thread_safety()` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; no mutex is retained. |
| BMP-L30 | MISSING | `is_thread_safe()` aborts in uninitialised state. | No arguments precede the lifecycle guard. |
| BMP-L31 | MISSING | `is_thread_safe()` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; no mutex is retained. |
| BMP-L32 | MISSING | `encoded_size(valid_depth, &size)` aborts in uninitialised state. | Valid output pointer ensures preflight passes. |
| BMP-L33 | MISSING | `encoded_size(valid_depth, &size)` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()` and supply a valid output pointer. |
| BMP-L34 | MISSING | `encode(valid_buffer, valid_size, &written, valid_depth)` aborts in uninitialised state. | Supply valid pointers so pointer preflight passes. |
| BMP-L35 | MISSING | `encode(valid_buffer, valid_size, &written, valid_depth)` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; supply valid pointers. |
| BMP-L36 | MISSING | `save(valid_nonempty_path)` aborts in uninitialised state. | Guard precedes path validation/opening; use a benign path. |
| BMP-L37 | MISSING | `save(valid_nonempty_path)` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; guard precedes path validation/opening. |
| BMP-L38 | MISSING | `fill(...)` aborts in uninitialised state. | Scalar arguments have no preflight. |
| BMP-L39 | MISSING | `fill(...)` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; scalar arguments have no preflight. |
| BMP-L40 | MISSING | `flip_horizontal()` aborts in uninitialised state. | No arguments precede the lifecycle guard. |
| BMP-L41 | MISSING | `flip_horizontal()` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; no mutex is retained. |
| BMP-L42 | MISSING | `flip_vertical()` aborts in uninitialised state. | No arguments precede the lifecycle guard. |
| BMP-L43 | MISSING | `flip_vertical()` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; no mutex is retained. |
| BMP-L44 | MISSING | `grayscale()` aborts in uninitialised state. | No arguments precede the lifecycle guard. |
| BMP-L45 | MISSING | `grayscale()` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; no mutex is retained. |
| BMP-L46 | MISSING | `invert_colors()` aborts in uninitialised state. | No arguments precede the lifecycle guard. |
| BMP-L47 | MISSING | `invert_colors()` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; no mutex is retained. |
| BMP-L48 | MISSING | `adjust_brightness(amount)` aborts in uninitialised state. | Scalar argument has no preflight. |
| BMP-L49 | MISSING | `adjust_brightness(amount)` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; scalar argument has no preflight. |
| BMP-L50 | MISSING | `crop(valid_origin, valid_dimensions)` aborts in uninitialised state. | Use positive, in-range dimensions; lifecycle guard precedes validation. |
| BMP-L51 | MISSING | `crop(valid_origin, valid_dimensions)` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()` and use positive dimensions. |
| BMP-L52 | MISSING | `resize_nearest(positive_width, positive_height)` aborts in uninitialised state. | Positive dimensions avoid zero-size validation. |
| BMP-L53 | MISSING | `resize_nearest(positive_width, positive_height)` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()` and use positive dimensions. |
| BMP-L54 | MISSING | `get_pixel(valid_coordinate, valid_output_pointers)` aborts in uninitialised state. | Valid output pointers ensure preflight passes. |
| BMP-L55 | MISSING | `get_pixel(valid_coordinate, valid_output_pointers)` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; provide valid pointers. |
| BMP-L56 | MISSING | `set_pixel(valid_coordinate, channels)` aborts in uninitialised state. | Use ordinary coordinates and channel values. |
| BMP-L57 | MISSING | `set_pixel(valid_coordinate, channels)` aborts in ordinarily destroyed state. | Initialize normally, then call `destroy()`; use ordinary coordinates and channels. |
| BMP-L58 | MISSING | `get_error()` aborts in uninitialised state. | Destroyed state is valid for this query. |
| BMP-L59 | MISSING | `get_error_str()` aborts in uninitialised state. | Destroyed state is valid for this query. |
| BMP-L60 | MISSING | `move()` with an uninitialised source aborts before destination teardown. | Use a normally constructed destination; source guard precedes mutation. |
| BMP-P42 | SUPERSEDED | File read, seek, tell and close outcomes are enumerated in BMP-FIO-01–09. | [File I/O follow-up](bmp_io_fault_followup.md) |
| BMP-P43 | SUPERSEDED | Save write progress, failure and close outcomes are enumerated in BMP-FIO-10–13. | [File I/O follow-up](bmp_io_fault_followup.md) |

| Historic ID | Reconciliation |
|---|---|
| BMP-L01 | Historical parent was COVERED for a normal initialized source move; do not subtract it. Exact field assertions are strengthened by BMP-L12. |
| BMP-L02 | Retired historical parent: moved-from source retaining and releasing its mutex is covered in `test_bmp_move_source_can_release_its_retained_mutex`; keep this observation separate from destroyed-source behavior BMP-L04. |
| BMP-L03 | **Reject historic COVERED claim.** `test_bmp_empty_resize_and_extreme_brightness` calls `resize_nearest(1,1)` while initialized but empty, then destroys; it does not call resize after destroy. Actual destroyed-state resize remains missing BMP-L53. |
| BMP-L04 | Historical MISSING parent; replaced by constructor default-state BMP-L01 and init/destroy state strengthening BMP-L13. Count one historical subtraction only. |
| BMP-L05 | Historical MISSING parent; split to BMP-L02–L05 for populated destination, moved-from source reinitialize, destroyed source, and self-move. Count one historical subtraction only. |
| BMP-L06 | Historical PROVISIONAL parent; do not subtract. Reinitialization abort now has overload-specific BMP-L14–L17; fresh-owner allocation failures remain BMP-D23/BMP-R07 and transactional crop/resize failures BMP-E26/E27. |
| BMP-O01 | Retired historical parent: grouped decode assertions count as covered (BMP-D04/D05/D18); genuinely absent input-length and parser cases remain under BMP-D. File-overload cases remain distinct under BMP-F. |
| BMP-O02 | COVERED for the width arithmetic rejection by `test_bmp_rejects_dimension_overflow`; new height arithmetic branches are BMP-D20–D22. |
| BMP-O03 | Retired historical parent: null-red and x/y status results are covered; missing null-green/blue/alpha checks are BMP-E18–E20, and unchanged-pixel postconditions are BMP-E23/E24. Splitting grouped calls is refactoring. |
| BMP-O04 | Retired historical parent: asserted encode pointer/depth/buffer statuses are covered by BMP-E05/E06/E08/E09; genuinely missing encode/size behavior is BMP-E03/E04/E07. Successful 24/32 encoding and padding/tail are covered. |
| BMP-O05 | Retired historical parent: crop/resize pixel success and bounds are covered; allocation rollback remains BMP-E26/E27. Existing zero resize and invalid crop statuses are grouped assertions, so splitting them is refactoring. |
| BMP-O06 | Historical MISSING parent; replace unsupported grouped rollback premise with reachable allocation sites BMP-D23/BMP-R07/BMP-E26/E27. Count one historical subtraction only. No single “preserve original” claim applies to initializers, which reject already-initialized receivers. |
| BMP-O07 | Retired historical parent; crop allocation has deterministic CMA-backed `new[]` and is BMP-E26; save allocation/open failures are BMP-E15/E16. Save write failure is specified in BMP-FIO-10–13. |
| BMP-O08 | Retired historical parent; parser requirements are now separated by reachable guards in BMP-D. Existing width overflow, bit depth, compression, and first-row truncation assertions are covered (some grouped in shared FT_TEST bodies). |

## Initial count summary

- **MISSING: 102**: 58 lifecycle cases (BMP-L01–L11, L14–L60) and 44 ordinary cases (BMP-D01–D03, D06–D15, D19–D23; BMP-F01–F07; BMP-R06–R07; BMP-E01–E04, E10–E16, E18–E20, E25–E27).
- **COVERED: 17** grouped assertions counted by their asserted behavior: BMP-D04/D05/D16–D18, BMP-R01–R05, BMP-E05/E06/E08/E09/E17/E21/E22.
- Three previous provisional file I/O proposals (BMP-F08 and BMP-P42/P43) resolve to the separate [file I/O cases](bmp_io_fault_followup.md).
- **STRENGTHEN: 5** (BMP-L12/L13 and BMP-E07/E23/E24).
- **RETIRED: 1** (duplicate BMP-E28).
- **Historical net: +99** active missing cases after subtracting only the three historical MISSING parents BMP-L04, BMP-L05, and BMP-O06: +56 lifecycle and +43 ordinary. Historical COVERED and PROVISIONAL rows are not subtracted. Historical parents BMP-L01–L06 and BMP-O01–O08 have been reconciled; BMP-L03's old COVERED claim is rejected.

## Evidence reviewed

- Public declarations/contract: `Libft/Modules/BMP/bmp.hpp`, `README.md`.
- Source: `Libft/Modules/BMP/bmp.cpp`; global nothrow new mapping `Libft/Modules/CMA/cma_global_overloads.cpp`; exact recursive-mutex native-failure fixture in `Libft/Modules/PThread/pthread_internal.hpp` and `pthread_recursive_mutex.cpp`.
- Exact body inventory: every FT_TEST in `Libft/Test/Test/test_bmp.cpp`; whole-tree test search found no other BMP API bodies.
- Historic rollup: `Libft/Docs/missing_test_case_count.md`, BMP-L01–L06 and BMP-O01–O08.
