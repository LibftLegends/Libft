# `ft_byte_buffer` public test checklist

[Verified Buffer results and case index](buffer_implementation_batch.md) cover the 219 planned cases and BUF-OP-22a/b. The review labels below record the original audit.

Windows verification on 2026-12-19 covered 91 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#buffer-91) lists their IDs and registrations and supersedes their original missing labels below.

Native Windows source and test-body review, 2026-12-05. This checklist covers public declarations in [`byte_buffer.hpp`](../../Modules/Buffer/byte_buffer.hpp), implementation in [`buffer_byte_buffer.cpp`](../../Modules/Buffer/buffer_byte_buffer.cpp), and focused bodies in [`test_buffer_byte_buffer.cpp`](../../Test/Test/test_buffer_byte_buffer.cpp) and [`test_buffer_byte_buffer_lifecycle.cpp`](../../Test/Test/test_buffer_byte_buffer_lifecycle.cpp). Each case below is one independent setup. Existing FND IDs are aliases to the durable [foundation baseline](foundation_baseline.md); do not add them a second time. No production code, tests, or builds changed.

The count at the end of this original checklist is historical. The [module review](buffer_module_review.md) adds precise rollback fixtures and reconciles the compiled source and headers. The [scope matrix](../missing_test_scope_matrix.md) tracks accepted cases from the [lifecycle](buffer_lifecycle_followup.md), [serialization](buffer_serialization_followup.md), and [transfer](buffer_transfer_followup.md) follow-ups.

## Lifecycle and overload matrix

| API / state | Status | Case/alias | Source behavior and test evidence |
|---|---|---|---|
| Default constructor | COVERED | Existing lifecycle tests | Initializes fields to safe uninitialized state. |
| Destructor on uninitialized object | No separate case | — | It resets fields and does not abort, but no standalone observable post-destruction state exists. Not counted as a separate behavior. |
| Destructor on initialized object | MISSING | BUF-LC-01 | Scope exit releases storage and enabled mutex. Existing tests explicitly call `destroy`; no test isolates destructor cleanup/resource release. |
| First-use `initialize()` defaults | MISSING | BUF-LC-12 | Existing lifecycle body first initializes the fresh object with `(8, FT_TRUE)`; it only calls default `initialize()` after destroy. Assert first-use initialization yields empty growable state. |
| `initialize(capacity,fixed)` success/fixed behavior | COVERED | `test_buffer_byte_buffer_fixed_capacity_rejects_growth`; lifecycle draft | Fixed capacity rejects append growth; initialization parameters asserted. |
| `initialize(capacity,fixed)` allocation failure | MISSING | BUF-LC-02 | Fail its initial `cma_malloc`; assert `FT_ERR_NO_MEMORY`, DESTROYED state, no allocation, and successful retry. |
| Repeated `initialize(capacity,fixed)` overload | MISSING | BUF-LC-09 | Separately call this public overload twice on an initialized receiver; assert abort. Preinitialize outside the abort helper so the Windows signal capture does not mutate prior state. |
| Duplicate initialize | PROVISIONAL | FND-06b | Correct initialized receiver is used, but on Windows the in-process abort helper leaves the first initialization's mutation in place and the enclosing assertion expects uninitialized. Count once, provisional; repair harness/postcondition before promoting. |
| `initialize()` after destroy defaults | DRAFTED | FND-06d.1 | The draft defaults the buffer only after the preceding destroy; assert empty/default fields. |
| `initialize_from_reader` null callback, positive length | COVERED | `test_buffer_initialize_from_reader_rolls_back_and_retries` | Returns invalid argument before allocation/callback. |
| `initialize_from_reader` callback failure rollback/retry | COVERED | Same body | Callback error destroys partial object; retry succeeds. |
| `initialize_from_reader` zero length skips callback | COVERED | Same body | Zero length yields fixed empty buffer without invoking callback. |
| `initialize_from_reader` backing allocation failure | MISSING | BUF-LC-03 | Fail allocation before callback; assert callback is not called, object is destroyed, then reset/retry. Distinct entrypoint outcome from direct capacity initialization. |
| `initialize_from_reader` on initialized receiver | MISSING | BUF-LC-10 | With valid nonzero length and callback, second call delegates to initialized `initialize` and aborts; separate public entrypoint. |
| `initialize(const&)` into uninitialized destination from initialized source | COVERED | `test_buffer_byte_buffer_copy_preserves_state` | Copies bytes and cursor. |
| `initialize(const&)` replaces initialized destination | DRAFTED | FND-06f.1 | Asserts copy/capacity/cursor and source preservation. |
| `initialize(const&)` self-copy | DRAFTED | FND-06k.1 | Explicit same-object no-op. |
| `initialize(const&)` from destroyed source | DRAFTED | FND-06g.1 | Destination becomes destroyed and can reinitialize. |
| `initialize(const&)` from uninitialized source | MISSING | BUF-LC-04 | Explicit lifecycle abort guard; distinct from valid self-copy and destroyed-source propagation. |
| `initialize(const&)` source lock failure | MISSING | BUF-LC-05 | `pt_recursive_mutex_lock_override_error_code` is available; assert error and destination state/cleanup. No Buffer test uses this hook. |
| `initialize(const&)` allocation failure | MISSING | BUF-LC-06 | Force destination storage allocation failure; assert source unchanged, destination destroyed, then retry. |
| `initialize(ft_byte_buffer&&)` into uninitialized destination | DRAFTED | FND-06j.1 | Alias of `move`; ownership transfer. |
| `initialize(ft_byte_buffer&&)` from uninitialized source | MISSING | BUF-LC-11 | Public rvalue overload delegates to `move`; assert lifecycle abort on fresh source, separately from direct `move` call. |
| `move` initialized source into initialized destination | DRAFTED | FND-06h.1 | Data pointer, capacity, cursor, fixed flag and mutex ownership transfer; source becomes destroyed. |
| Reinitialize moved-from source | DRAFTED | FND-06h.2 | Separate receiver-state setup/outcome in existing registration. |
| `move` from destroyed source | DRAFTED | FND-06i.1 | Initialized destination becomes destroyed. |
| `move` from uninitialized source | MISSING | FND-06l.1 | Explicit source-state lifecycle abort guard. |
| Self-move | MISSING | FND-06l.2 | Explicit implementation no-op success; assert source data/state unchanged. |
| `move` source lock failure | MISSING | BUF-LC-07 | Use `pt_recursive_mutex_lock_override_error_code`; assert source ownership remains and destination result. |
| `destroy()` on uninitialized object | MISSING | BUF-LC-08 | The lifecycle follow-up accepts the regression against the required no-op. The source currently changes state to DESTROYED. |
| `destroy()` twice after initialized destruction | DRAFTED | FND-06c.1 | Repeated destroyed-state destroy is covered by lifecycle draft. |
| `destroy()` with mutex enabled | DRAFTED alias FND-06h.1 | Same move-transfer setup; destination destroy asserts thread safety disabled after cleanup. Do not count this assertion as a second drafted case. |
| `destroy()` cleanup failure | PROVISIONAL | BUF-LC-P1 | Mutex destroy can report thread-busy, but forcing that path then deleting the still-locked mutex is unsafe; no deterministic Buffer-specific cleanup-failure seam. |

## Lifecycle guards: independent method/state cases

`errno_abort_if_uninitialised_or_destroyed` is explicit in the source for every method below. Uninitialized and destroyed receiver states are separate test setups and therefore separate cases. `append` is already represented by two valid (unrun) draft cases. Other methods below have no matching focused guard assertion. Each cell represents a distinct `FT_TEST` case ID suffixed `-U` or `-D`.

| Root API | Uninitialized receiver | Destroyed receiver | Alias / source location |
|---|---|---|---|
| `reserve` | BUF-G01-U MISSING | BUF-G01-D MISSING | Direct guard, `buffer_byte_buffer.cpp:484` |
| `clear` | BUF-G02-U MISSING | BUF-G02-D MISSING | Direct guard, `:498` |
| `set_read_position` | BUF-G03-U MISSING | BUF-G03-D MISSING | Direct guard, `:519`; `reset_read_position` delegates at `:514` |
| `consume` | BUF-G04-U MISSING | BUF-G04-D MISSING | Direct guard, `:538` |
| `append` | DRAFTED FND-06e.1 | DRAFTED FND-06e.2 | Direct guard at `:559`; existing append tests use `test_expect_sigabrt_signal_uninitialised` and destroyed-state helper |
| `append_buffer` receiver | BUF-G05-U MISSING | BUF-G05-D MISSING | Direct receiver guard, `:580` |
| `prepend_buffer` receiver | BUF-G06-U MISSING | BUF-G06-D MISSING | Direct receiver guard, `:658` |
| `read` | BUF-G07-U MISSING | BUF-G07-D MISSING | Direct guard, `:736` |
| `shrink_to_fit` | BUF-G08-U MISSING | BUF-G08-D MISSING | Direct guard, `:752` |
| `view` | BUF-G09-U MISSING | BUF-G09-D MISSING | Direct guard, `:789` |
| `overwrite_u32_le` | BUF-G10-U MISSING | BUF-G10-D MISSING | Direct guard, `:851` |
| `read_varuint64` | BUF-G11-U MISSING | BUF-G11-D MISSING | Direct guard, `:1017` |
| `read_varint64` | BUF-G12-U MISSING | BUF-G12-D MISSING | Direct guard, `:1042` |
| `find` | BUF-G13-U MISSING | BUF-G13-D MISSING | Direct guard, `:1067` |
| `peek` | BUF-G14-U MISSING | BUF-G14-D MISSING | Direct guard, `:1115` |
| `skip` | BUF-G15-U MISSING | BUF-G15-D MISSING | Direct guard, `:1140` |
| `slice` source | BUF-G16-U MISSING | BUF-G16-D MISSING | Direct source guard, `:1163` |
| `data` | BUF-G17-U MISSING | BUF-G17-D MISSING | Direct accessor guard, `:1190` |
| `size` | BUF-G18-U MISSING | BUF-G18-D MISSING | Direct accessor guard, `:1198` |
| `capacity` | BUF-G19-U MISSING | BUF-G19-D MISSING | Direct accessor guard, `:1206` |
| `read_position` | BUF-G20-U MISSING | BUF-G20-D MISSING | Direct accessor guard, `:1214` |
| `remaining` | BUF-G21-U MISSING | BUF-G21-D MISSING | Direct accessor guard, `:1222` |
| `is_fixed_capacity` | BUF-G22-U MISSING | BUF-G22-D MISSING | Direct accessor guard, `:1232` |
| `enable_thread_safety` | BUF-G23-U MISSING | BUF-G23-D MISSING | Direct guard, `:1250` |
| `is_thread_safe` | BUF-G24-U MISSING | BUF-G24-D MISSING | Direct guard, `:1283` |
| `ft_byte_buffer_append_sized` | BUF-G25-U MISSING | BUF-G25-D MISSING | Internal friend helper's guard at `:230`; listed for completeness, excluded from public class-method subtotal |

### Delegating public entrypoints

Each public wrapper below is a separate callable entry. With valid output arguments, it reaches the guarded delegate and needs its own uninitialized and destroyed receiver test. `append_u*`/`append_var*` forward to `append`; fixed-width `read_u*` validate the output pointer first and then forward to `read`; `reset_read_position` forwards to `set_read_position`. No cross-prefix body asserts these guards. The null-output early returns in fixed-width readers are listed separately as provisional input-order cases below.

| Public entrypoint | Uninitialized case | Destroyed case | Production route |
|---|---|---|---|
| `reset_read_position` | BUF-G28-U MISSING | BUF-G28-D MISSING | `:509` → `set_read_position` |
| `append_u8` | BUF-G29-U MISSING | BUF-G29-D MISSING | `:808` → `append` |
| `append_u16_be` | BUF-G30-U MISSING | BUF-G30-D MISSING | `:813` → `append` |
| `append_u16_le` | BUF-G31-U MISSING | BUF-G31-D MISSING | `:822` → `append` |
| `append_u32_be` | BUF-G32-U MISSING | BUF-G32-D MISSING | `:831` → `append` |
| `append_u32_le` | BUF-G33-U MISSING | BUF-G33-D MISSING | `:842` → `append` |
| `append_u64_be` | BUF-G34-U MISSING | BUF-G34-D MISSING | `:865` → `append` |
| `append_u64_le` | BUF-G35-U MISSING | BUF-G35-D MISSING | `:880` → `append` |
| `append_varuint64` | BUF-G36-U MISSING | BUF-G36-D MISSING | `:887` → `append` after stack encode |
| `append_varint64` | BUF-G37-U MISSING | BUF-G37-D MISSING | `:899` → `append` after stack encode |
| `read_u8` | BUF-G38-U MISSING | BUF-G38-D MISSING | `:911` → `read` with valid output pointer |
| `read_u16_be` | BUF-G39-U MISSING | BUF-G39-D MISSING | `:918` → `read` with valid output pointer |
| `read_u16_le` | BUF-G40-U MISSING | BUF-G40-D MISSING | `:934` → `read` with valid output pointer |
| `read_u32_be` | BUF-G41-U MISSING | BUF-G41-D MISSING | `:950` → `read` with valid output pointer |
| `read_u32_le` | BUF-G42-U MISSING | BUF-G42-D MISSING | `:967` → `read` with valid output pointer |
| `read_u64_be` | BUF-G43-U MISSING | BUF-G43-D MISSING | `:979` → `read` with valid output pointer |
| `read_u64_le` | BUF-G44-U MISSING | BUF-G44-D MISSING | `:1000` → `read` with valid output pointer |

The 25 direct class-method guard roots contribute 48 missing public cases plus two DRAFTED append cases. The 17 delegating entrypoints add 34 distinct public guard cases. The supplemental `ft_byte_buffer_append_sized` helper adds two internal-helper guard cases (not included in public totals). `read_varuint64` and `read_varint64` are separately guarded decoders. `disable_thread_safety` has no lifecycle guard in production and is handled below. `is_initialised` intentionally has no guard and returns false for uninitialized/destroyed states; current lifecycle tests assert both. `get_error` and `get_error_str` abort only in uninitialized state (destroyed state is valid): missing cases BUF-G26-U and BUF-G27-U, with direct guards at `:1293` and `:1302`.

## Remaining operation arguments, size boundaries, and failures

These are direct method/input outcomes not covered by the guard matrix above. FND aliases refer to [foundation_baseline.md](foundation_baseline.md), where the atomic FND cases are counted once.

| API / input / failure site | Status / ID | Evidence and expected assertion |
|---|---|---|
| `reserve` growth allocation fails | MISSING FND-07b.1 | Preserve prior bytes/capacity; retry succeeds. |
| `reserve` successful growth | MISSING BUF-OP-01a | Direct call grows capacity to satisfy request while preserving data and read cursor; no direct body found. |
| `reserve` within-capacity no-op | MISSING BUF-OP-01b | Separate setup; capacity/data/cursor remain unchanged when request fits current capacity. |
| `reserve` fixed buffer requires growth | MISSING BUF-OP-02 | Direct call should return `FT_ERR_FULL`; existing fixed-capacity case exercises `append`, not public `reserve`. |
| `clear` | PARTIALLY COVERED; strengthen existing body | `test_voxel_generation_config_loads_legacy_ore_records` clears then appends/decodes, exercising size/cursor reset. Strengthen that existing body to assert retained capacity and fixed-capacity flag; no new independent test case. |
| `set_read_position` out of range | MISSING BUF-OP-04 | Assert `FT_ERR_OUT_OF_RANGE` and previous cursor unchanged. |
| `consume` over remaining bytes | MISSING BUF-OP-05 | Assert out-of-range and cursor unchanged. Normal consume covered. |
| `append(nullptr, positive)` | MISSING BUF-OP-06 | Assert invalid argument and unchanged contents. |
| `append(nullptr, 0)` | MISSING BUF-OP-07 | Zero-length branch precedes pointer validation; assert success/no mutation. |
| `append` size addition overflow | MISSING BUF-OP-08 | Seed nonzero size and request `FT_SYSTEM_SIZE_MAX`; assert out-of-range and no mutation. |
| `append` forced growth allocation failure | MISSING FND-07c.1 | Preserve bytes/size/cursor; reset and retry. |
| `append_buffer` source uninitialized | MISSING BUF-OP-09 | Explicit source lifecycle abort; distinct from receiver guard. |
| `append_buffer` source destroyed | MISSING BUF-OP-10 | Destroyed source contributes zero bytes; assert successful no-op. |
| `append_buffer` destination growth failure | MISSING FND-07d.1 | Preserve both buffers; retry. |
| `append_buffer` first actual mutex lock failure | MISSING BUF-OP-P1a | Put a mutex on the lower-address first buffer; lock override returns error at its lock. Assert error and both buffers unchanged. |
| `append_buffer` later-operand mutex failure after first null-mutex no-op | MISSING BUF-OP-P1b | Enable safety only on the higher-address second operand; first null-mutex lock is success/no-op, then override fails second lock. Assert both buffers unchanged. This does not exercise releasing a mutex acquired on the first operand. |
| `append_buffer` second lock failure after first mutex was acquired | MISSING BUF-OP-P1c | The module review specifies the second real lock failure and first-lock release. |
| `prepend_buffer` source uninitialized | MISSING BUF-OP-11 | Explicit source abort guard. |
| `prepend_buffer` source destroyed | MISSING BUF-OP-12 | Destroyed source contributes zero bytes; assert success/no mutation. |
| `prepend_buffer` growth allocation failure | MISSING BUF-OP-13 | Distinct method reaches reserve failure; preserve source, destination, cursor. No matching body. |
| `prepend_buffer` first actual mutex lock failure | MISSING BUF-OP-P2a | Put a mutex on the lower-address first buffer; recursive mutex lock override returns error at its lock. Assert source/destination/cursor unchanged. |
| `prepend_buffer` later-operand mutex failure after first null-mutex no-op | MISSING BUF-OP-P2b | Enable safety only on the higher-address second operand; first null-mutex lock succeeds/no-ops and the override fails the second actual lock. Assert unchanged buffers/cursor; this does not exercise unlocking an acquired first mutex. |
| `prepend_buffer` second lock failure after first mutex was acquired | MISSING BUF-OP-P2c | The module review specifies the second real lock failure and first-lock release. |
| `read(nullptr, positive)` | MISSING BUF-OP-14 | Invalid argument; cursor unchanged. |
| `read(nullptr, 0)` | MISSING BUF-OP-15 | Zero-length branch precedes pointer validation; assert success/no cursor change. |
| `read` insufficient bytes | MISSING BUF-OP-16 | Assert out-of-range, output sentinel and cursor unchanged. |
| `view(nullptr output)` | MISSING BUF-OP-17 | Invalid argument. |
| `view(offset > size)` | MISSING BUF-OP-18 | Out-of-range and output pointer nulled. |
| `view(length exceeds remainder)` | COVERED | `test_buffer_byte_buffer_view_checks_bounds` calls `view(3, 2, &view_pointer)` and asserts `FT_ERR_OUT_OF_RANGE` plus null output. |
| `view(size, 0)` | MISSING BUF-OP-20 | End-position zero-length view succeeds with valid end pointer. |
| `overwrite_u32_le` bounds | COVERED | `test_buffer_byte_buffer_overwrites_existing_u32_without_moving_cursor` covers valid write, short range, `UINT64_MAX`, unchanged cursor/data. |
| Typed fixed-width reader truncation | MISSING FND-08a.1–.7 | Seven independent widths/endian wrappers; output/cursor unchanged. |
| Typed fixed-width reader null output on initialized receiver | MISSING BSR-25–31 | Each active-object wrapper returns invalid argument with cursor unchanged. The inactive-object precedence cases remain separate. |
| Typed fixed-width reader null output on uninitialized receiver | PROVISIONAL BUF-OP-P6a–g | Seven separate methods short-circuit before the state guard in source; behavior may conflict with the lifecycle guard contract. |
| Typed fixed-width reader null output on destroyed receiver | PROVISIONAL BUF-OP-P7a–g | Seven separate methods have the same ordering on DESTROYED receivers; settle precedence before counting as required behavior. |
| `read_varuint64` continuation and >10-byte failure | MISSING FND-08b.1–.2 | Output/cursor unchanged. The two failure encodings are separate setups. |
| `read_varuint64` ten-byte terminal overflow | PROVISIONAL BUF-OP-P3 | Decoder shifts seven bits at shift 63 and may accept truncated high bits; contract/source behavior needs resolution before prescribing rejection. |
| `read_varint64` truncated/overlong failure | MISSING BUF-OP-22a/b | Separate truncated continuation and >10-byte continuation; assert output/cursor unchanged. |
| `read_varint64` ten-byte terminal overflow | PROVISIONAL BUF-OP-P4 | Decoder does not validate the terminal tenth-byte sign-extension range; establish expected encoding contract before counting rejection. |
| Signed varint extrema | MISSING BSR-17–20 | The serialization follow-up splits the provisional FND-08c extremal cases into one encode and one decode for each boundary. |
| `find(nullptr, positive)` | MISSING BUF-OP-23 | Invalid argument and `size_t(-1)` result; zero-length null needle at current cursor is covered. |
| `peek(nullptr, any length)` | MISSING BUF-OP-24 | Invalid argument (pointer validation precedes zero-length handling). |
| `peek(offset > remaining)` | MISSING BUF-OP-25 | Out-of-range and output unchanged. |
| `peek` valid offset but length overrun | MISSING BUF-OP-26 | Out-of-range and output unchanged. |
| `peek(offset=end, length=0)` | MISSING BUF-OP-27 | Nonnull output succeeds without write; no explicit boundary body. |
| `skip` beyond remaining | MISSING BUF-OP-28 | Out-of-range and cursor unchanged. |
| `slice` with output aliasing source | MISSING BUF-OP-29 | Invalid argument before allocation; no matching body. |
| `slice` allocation failure | MISSING BUF-OP-30 | Fail temporary fixed-buffer allocation; output remains unchanged and retry succeeds. |
| `slice` output uninitialized/destroyed states | MISSING BUF-OP-31a/b | `output.move(temporary)` initializes/replaces those destination states; current test only uses initialized output. Distinct receiver states. |
| `shrink_to_fit` nonempty allocation failure | MISSING FND-07e.1 | Preserve old data/capacity and retry. |
| `shrink_to_fit` empty buffer frees storage | MISSING BUF-OP-32 | Capacity greater than size zero takes separate free/null branch; assert capacity/data reset. |
| `disable_thread_safety` with no mutex | MISSING BUF-TS-01 | No guard; null mutex branch returns success even on fresh/destroyed object. One setup can call it repeatedly and assert success. |
| `disable_thread_safety` after enable | COVERED | Existing toggle test calls once and asserts false. |
| `disable_thread_safety` mutex destroy failure | PROVISIONAL BUF-TS-P1 | Mutex destroy error is propagated after deletion; no safe deterministic Buffer-level seam to assert cleanup consequence. |
| `enable_thread_safety` wrapper allocation fails | MISSING BUF-TS-P2 | Global nothrow `new` routes via CMA. The lifecycle follow-up specifies a deterministic wrapper-allocation failure. |
| `enable_thread_safety` nested native mutex allocation fails | MISSING BUF-TS-02 | Existing `pt_recursive_mutex_fail_native_allocation_for_test` seam reaches nested `initialize`; assert propagated `NO_MEMORY`, null Buffer mutex, retry enable/disable. |
| Repeated `enable_thread_safety` | MISSING BUF-TS-03 | Explicit `_mutex != nullptr` success branch; assert same mutex remains and remains usable. |
| `is_thread_safe` and normal enable/disable state | COVERED | Existing toggle test asserts false/true/false. |
| `get_error` / `get_error_str` uninitialized abort | MISSING BUF-G26-U / G27-U | Separate query methods; source at `:1293` and `:1302`; destroyed queries are covered in lifecycle draft. |

## Cross-prefix evidence check

Searched the entire `Libft/Test/Test` tree for `ft_byte_buffer` construction and member calls, then inspected the non-Buffer `FT_TEST` bodies that exercise it. These bodies add integration evidence but no missing lifecycle guard assertion:

| Cross-prefix body | Buffer behaviors it asserts | Why it does not replace the listed direct cases |
|---|---|---|
| `test_game_block_edit_op_round_trips_through_buffer`, `..._deserialize_reports_truncated_buffer`, `..._deserialize_is_transactional` in `test_game_block_edit_op.cpp` | Raw `read`, reset cursor, successful serialization; truncation leaves parser state/cursor at start. | Does not seed/check a typed Buffer output sentinel, state guard, or individual reader overload. |
| `test_game_world_delta_decoders_reject_every_truncation`, `..._request_deserialization_preserves_cursor` in `test_game_world_delta.cpp` | Parser failures preserve cursor and destination values across payload prefixes. | Assertions are on world-delta deserializer outputs, not each Buffer method's own output parameter/guard. |
| `test_voxel_generation_config_biome_limit_fields_on_short_buffers`, `..._short_block_name_keeps_length_field`, `..._short_biome_fields_preserve_cursor`, `..._template_errors_keep_field_cursor` in `test_voxel_generator.cpp` | Repeated typed-read truncation through deserialization; parser asserts error/cursor checkpoint. Also uses `clear`, `skip`, `find`, `overwrite_u32_le`. | Useful cross-prefix coverage for parser cursor semantics; does not assert Buffer's typed output sentinel, direct clear capacity/fixed flags, or guard behavior. |
| `test_game_voxel_chunk_deserialize_failure_preserves_destination` / `test_game_voxel_chunk_bounded_header_validates_before_allocation` in `test_game_voxel_chunk_m0_format.cpp` | Integration decode/transaction behavior. | No state misuse of the temporary Buffer. |
| `test_game_voxel_chunk_serialize_uninitialised_is_safe` / `...deserialize_uninitialised_is_safe` in `test_game_voxel_chunk_lifecycle_uninitialised.cpp` | No Buffer assertions: the voxel chunk aborts before calling into its local buffer. |
| `...destroyed_serialize_aborts` / `...destroyed_deserialize_aborts` in `test_game_voxel_chunk_destroyed_state.cpp` | No Buffer assertions: the buffer is initialized first, then the destroyed voxel object aborts. |

Direct Buffer guard tests remain only the two append setups in `test_buffer_byte_buffer_lifecycle.cpp` for uninitialized/destroyed state. No other cross-prefix FT_TEST body supplies the per-entry guard coverage enumerated above.

## Existing FND aliases and retirements

| FND lineage | Treatment in this complete checklist |
|---|---|
| FND-06a | Prior DRAFTED label was unsupported: the draft's first initialization uses capacity/fixed arguments. Replace with MISSING BUF-LC-12 for fresh default initialization. |
| FND-06b–j | Retain DRAFTED status only where body matches; FND-06b remains PROVISIONAL due to Windows helper behavior. FND-06d.1 is the default initialize-after-destroy setup. |
| FND-06k | DRAFTED self-copy case, independent from ordinary copy init. |
| FND-06l | Expand to FND-06l.1 uninitialized-source abort and FND-06l.2 self-move success, both MISSING. |
| FND-07a | Reader callback rollback/retry covered; retire as missing. |
| FND-07b–e; FND-08a/b | Replace six old grouped MISSING rows with 13 atomic FND cases: FND-07b.1 reserve allocation; 07c.1 append growth allocation; 07d.1 append-buffer growth; 07e.1 shrink allocation; FND-08a.1–.7 typed-read truncation; FND-08b.1–.2 unterminated and >10-byte varuint. |
| FND-06l | Old single PROVISIONAL row is replaced by two MISSING cases: FND-06l.1 uninitialized-source abort and FND-06l.2 self-move success. |
| FND-08c | Keep one provisional extrema round-trip case. |

The focused FND atomic baseline contributes 15 MISSING cases, replacing six historical grouped MISSING rows with 13 children and resolving old FND-06l PROVISIONAL into two MISSING children. Beyond those FND aliases, the remaining new MISSING cases are **37**: 30 ordinary operation cases (BUF-OP-01a/b, 02, 04–18, 20, 23–32), four operation lock-state cases (P1a/b, P2a/b), and three thread-safety cases (BUF-TS-01/02/03). BUF-OP-03 only needs stronger assertions in its existing body; BUF-OP-19 is covered. The full deduplicated Buffer checklist contains **148 MISSING cases**: 146 public class-method cases and 2 internal-helper guard cases. There are **30 PROVISIONAL** scenarios (FND-06b, FND-08c, BUF-LC-P1, BUF-OP-P1c/P2c/P3/P4, BUF-OP-P5a–g/P6a–g/P7a–g, BUF-TS-P1/P2) and **11 DRAFTED** cases. The 15 FND atomic cases are included in 148, not added on top.
