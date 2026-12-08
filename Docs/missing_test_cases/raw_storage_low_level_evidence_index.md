# Raw-storage evidence index: low-level slice

Source-only test-evidence inventory. No tests/builds were run and no source/test code was edited. This ledger expands the low-level part of [`test_abort_helper_windows_reliability.md`](test_abort_helper_windows_reliability.md): Buffer, CPP_class, GetNextLine, Template containers, plus inline raw-storage examples found in Math and self-move coverage. These are **existing-registration evidence repairs**, not proposed API MISSING cases. Each listed FT_TEST remains one repair task; callback variants inside a combined registration are separate subrows. No global MISSING total changes.

## How to read the evidence

`test_expect_sigabrt_signal_uninitialised<T>` dispatches to `test_expect_sigabrt_process_uninitialised<T>` on POSIX and its signal/longjmp implementation on Windows. Both versions `memset` aligned bytes and reinterpret them as `T` without invoking a constructor. Therefore the intended object does not exist in either version: a method call or explicit destructor through that reference is not valid proof of a class's default-constructed state.

The Windows ordinary `test_expect_sigabrt_signal` helper is different: it catches SIGABRT in-process with `sigsetjmp`/`siglongjmp`. When the callback aborts, automatic C++ objects created within it do not have their destructors run. For operations on constructed owners, use a subprocess or keep the real owner outside the jump scope with explicit recovery/cleanup. POSIX `fork` isolates parent state, and abort terminates the child; it avoids parent-state contamination and destructor expectations after abort, but it does **not** make a zeroed byte array into a C++ object. Also, inline zero-storage constructions inside a callback using the ordinary helper remain invalid on POSIX and Windows.

## Buffer

One FT_TEST contains three distinct signatures in `Test/Test/test_buffer_byte_buffer_lifecycle.cpp`:

| Existing registration | Callback / operation | Existing expectation and evidence issue |
|---|---|---|
| `test_buffer_byte_buffer_lifecycle_guards_invalid_state_operations` | `byte_buffer_append_uninitialised`: `append("x", 1U)` on raw-storage `ft_byte_buffer`; expects SIGABRT. | Invalid object-lifetime fixture on both platforms. Replay against a normally default-constructed buffer held outside any jump scope. |
| same registration | `byte_buffer_append_destroyed`: `append` through a global pointer to an ordinarily constructed then destroyed buffer; expects SIGABRT via ordinary `test_expect_sigabrt_signal`. | This callback uses a real object and no owning automatic local, so the state setup is meaningful; Windows signal recovery still depends on the helper restoring process state. Separate signature remains part of this one existing registration. |
| same registration | `byte_buffer_initialize_twice`: calls `initialize()` twice through a global pointer to the FT_TEST's ordinarily constructed default buffer; expects SIGABRT via ordinary helper. | The first call initializes the parent's real object before the second abort. POSIX fork keeps that mutation in the child. Windows longjmp returns with the parent buffer initialized, while the subsequent assertion expects it uninitialized. Use a subprocess or change the assertion/setup so it reflects post-first-call state; the current Windows expectation conflicts with the operation. |

The registration's `FT_TEST` local `uninitialised_buffer` has a real constructor, but it is not the object passed to the raw-storage callback. The `destroyed_buffer` is separately constructed and destroyed before its callback.

## GetNextLine

`gnl_stream_expect_sigabrt_uninitialised` is a thin forwarding wrapper to the generic helper. Six existing registrations use it in `Test/Test/test_get_next_line_stream_uninitialized_abort.cpp`:

| Existing registration | Callback / operation | Existing outcome; repair |
|---|---|---|
| `test_gnl_stream_uninitialised_destructor_allows_deletion` | `gnl_stream_call_destructor`; explicit destructor | Expects no SIGABRT on a non-object. Replace with ordinary default-constructed `gnl_stream` lifetime/destructor evidence; do not explicitly destroy an automatic object and then let scope destruction run again. |
| `test_gnl_stream_uninitialised_init_from_fd_aborts` | `gnl_stream_call_init_from_fd(0)` | Expects SIGABRT; repeat on a real default-constructed object. |
| `test_gnl_stream_uninitialised_init_from_file_aborts` | `gnl_stream_call_init_from_file(nullptr, false)` | Expects SIGABRT; repeat on a real default-constructed object. |
| `test_gnl_stream_uninitialised_init_from_callback_aborts` | `gnl_stream_call_init_from_callback(gnl_stream_noop_callback, nullptr)` | Expects SIGABRT; repeat on a real default-constructed object. |
| `test_gnl_stream_uninitialised_reset_aborts` | `gnl_stream_call_reset` | Expects SIGABRT; repeat on a real default-constructed object. |
| `test_gnl_stream_uninitialised_read_aborts` | `gnl_stream_call_read` | Expects SIGABRT; repeat on a real default-constructed object. |

`test_gnl_stream_uninitialised_destroy_returns_invalid_state` does not use raw storage: it default-constructs a local stream and expects `destroy()` to return `FT_ERR_SUCCESS`. It is not in this evidence-repair count.

## CPP_class

### `ft_string` lifecycle sheet

In `Test/Test/test_cpp_class_string_lifecycle_abort.cpp`, `string_expect_sigabrt_uninitialised` and `string_expect_no_sigabrt_uninitialised` forward to the raw-storage helper. Six registrations depend on it:

| Existing registration | Callback / operation | Existing outcome; repair |
|---|---|---|
| `test_ft_string_uninitialised_destructor_noop` | `string_call_destructor_uninitialised` | Expects no abort after explicit destructor on raw storage. Invalid lifetime on both platforms; replay with a normally constructed object and its ordinary scope destructor. |
| `test_ft_string_uninitialised_destroy_noop` | `string_call_destroy_uninitialised` | Expects no abort calling `destroy()` on raw storage. Replay with a default-constructed object. |
| `test_ft_string_uninitialised_append_aborts` | `string_call_append_uninitialised` | Expects abort from `append('x')`; replay on a constructed object outside the jump scope. |
| `test_ft_string_uninitialised_enable_thread_safety_aborts` | `string_call_enable_thread_safety_uninitialised` | Expects abort; constructed-object replay. |
| `test_ft_string_uninitialised_disable_thread_safety_aborts` | `string_call_disable_thread_safety_uninitialised` | Expects abort; constructed-object replay. |
| `test_ft_string_uninitialised_is_thread_safe_aborts` | `string_call_is_thread_safe_uninitialised` | Expects abort; constructed-object replay. |

Four additional registrations use **inline** zeroed storage rather than the generic helper. In each callback `alignas(ft_string)` bytes are zeroed, reinterpreted as `ft_string`, and passed to a method without construction; these are invalid in POSIX children and Windows callbacks alike. Each callback also has one or more constructed local strings: when the expected abort is caught on Windows, `longjmp` skips those local destructors too. The callback locals are an additional cleanup defect, not evidence that the raw source is valid.

| Existing registration | Inline raw-source behavior | Required evidence repair |
|---|---|---|
| `test_ft_string_copy_ctor_from_uninitialised_source_aborts` | `string_call_copy_ctor_from_uninitialised`; `destination.initialize(*source_pointer)` | Construct source normally; establish default/uninitialized state through its real constructor and hold it outside recovery. |
| `test_ft_string_move_ctor_from_uninitialised_source_aborts` | `string_call_move_ctor_from_uninitialised`; move-initialize from raw source | Same constructed-source fixture; isolate the operation if it aborts. |
| `test_ft_string_copy_assign_from_uninitialised_source_aborts` | `string_call_copy_assign_from_uninitialised`; initialized destination assignment from raw source | Construct both destination and source normally; retain the destination outside the Windows jump scope or use a child. |
| `test_ft_string_move_assign_from_uninitialised_source_aborts` | `string_call_move_assign_from_uninitialised`; initialized destination move-assignment from raw source | Same; current callback also owns the destination inside the jump scope, so Windows longjmp skips its destructor. |

`test_ft_string_initialize_twice_aborts` is a separate Windows ownership risk rather than a raw-storage case: its callback constructs a local `ft_string`, initializes twice, and aborts inside `test_expect_sigabrt_signal`; Windows longjmp skips that local's destructor. `test_ft_string_destroy_twice_noops` uses the same callback pattern but returns normally, so its local destructor runs normally. `test_ft_string_literal_assign_uninitialised_destination_initializes` also returns normally with its local object and is not raw-storage evidence.

### Other stream classes

`Test/Test/test_cpp_class_uninitialized_abort_methods.cpp` defines `expect_sigabrt<T>` as a thin forwarder to `test_expect_sigabrt_signal_uninitialised<T>`. All 31 registrations below use raw-storage receivers and currently assert SIGABRT. Each needs its own behavior replay on a constructed default object; each callback is the static operation function matching its FT_TEST prefix (for example `test_data_buffer_clear_uninitialised_aborts` calls `data_buffer_clear_uninitialised_aborts`):

- `DataBuffer` (11): `test_data_buffer_clear_uninitialised_aborts`, `test_data_buffer_size_uninitialised_aborts`, `test_data_buffer_seek_uninitialised_aborts`, `test_data_buffer_good_uninitialised_aborts`, `test_data_buffer_data_uninitialised_aborts`, `test_data_buffer_tell_uninitialised_aborts`, `test_data_buffer_bad_uninitialised_aborts`, `test_data_buffer_bool_uninitialised_aborts`, `test_data_buffer_disable_thread_safety_uninitialised_aborts`, `test_data_buffer_enable_thread_safety_uninitialised_aborts`, `test_data_buffer_is_thread_safe_uninitialised_aborts`.
- `ft_stringbuf` (6): `test_ft_stringbuf_read_uninitialised_aborts`, `test_ft_stringbuf_is_valid_uninitialised_aborts`, `test_ft_stringbuf_str_uninitialised_aborts`, `test_ft_stringbuf_enable_thread_safety_uninitialised_aborts`, `test_ft_stringbuf_disable_thread_safety_uninitialised_aborts`, `test_ft_stringbuf_is_thread_safe_uninitialised_aborts`. The `str` callback also constructs and initializes a local output `ft_string`; if the receiver's abort is caught by Windows longjmp, that output object's destructor is skipped. Use a subprocess or place its lifetime outside jump recovery.
- `ft_ofstream` (6): `test_ft_ofstream_open_uninitialised_aborts`, `test_ft_ofstream_write_uninitialised_aborts`, `test_ft_ofstream_close_uninitialised_aborts`, `test_ft_ofstream_is_thread_safe_uninitialised_aborts`, `test_ft_ofstream_enable_thread_safety_uninitialised_aborts`, `test_ft_ofstream_disable_thread_safety_uninitialised_aborts`.
- `ft_fd_istream` (8): `test_ft_fd_istream_set_fd_uninitialised_aborts`, `test_ft_fd_istream_get_fd_uninitialised_aborts`, `test_ft_fd_istream_read_uninitialised_aborts`, `test_ft_fd_istream_gcount_uninitialised_aborts`, `test_ft_fd_istream_is_valid_uninitialised_aborts`, `test_ft_fd_istream_enable_thread_safety_uninitialised_aborts`, `test_ft_fd_istream_disable_thread_safety_uninitialised_aborts`, `test_ft_fd_istream_is_thread_safe_uninitialised_aborts`.

## Template containers

### `ft_queue<int>`

`queue_expect_sigabrt_uninitialised` forwards to the raw-storage helper. Fifteen registrations call it:

| Existing registration | Callback / outcome |
|---|---|
| `test_ft_queue_uninitialised_destroy_is_noop` | `queue_call_destroy_uninitialised`; expects no abort from `destroy()` on raw storage. Replay on a default-constructed queue. |
| `test_ft_queue_uninitialised_enable_thread_safety_aborts` | `queue_call_enable_thread_safety_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_disable_thread_safety_aborts` | `queue_call_disable_thread_safety_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_is_thread_safe_aborts` | `queue_call_is_thread_safe_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_lock_aborts` | `queue_call_lock_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_unlock_aborts` | `queue_call_unlock_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_enqueue_lvalue_aborts` | `queue_call_enqueue_lvalue_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_enqueue_rvalue_aborts` | `queue_call_enqueue_rvalue_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_dequeue_aborts` | `queue_call_dequeue_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_front_aborts` | `queue_call_front_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_front_const_aborts` | `queue_call_front_const_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_front_proxy_aborts` | `queue_call_front_proxy_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_size_aborts` | `queue_call_size_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_empty_aborts` | `queue_call_empty_uninitialised`; expects abort. |
| `test_ft_queue_uninitialised_clear_aborts` | `queue_call_clear_uninitialised`; expects abort. |

`test_ft_queue_uninitialised_destructor_is_noop` constructs an ordinary local queue and merely lets scope end; it does not call the raw-storage helper. It needs no raw-lifetime repair. `test_ft_queue_initialize_twice_aborts` is an additional Windows owner-scope risk: callback `queue_call_initialize_twice_aborts` owns a local queue, and longjmp skips its destructor after the second initialize abort. `test_ft_queue_destroy_twice_is_noop` uses a local object but returns normally. The move-from-uninitialized-source test only checks deleted move operations at compile time and does not call the helper.

### `ft_unordered_map<int, int>`

`unordered_map_expect_sigabrt_uninitialised` forwards to the raw-storage helper. All 23 registrations below use that wrapper:

- No-abort outcomes on raw storage (2): `test_unordered_map_uninitialised_destructor_succeeds` calls explicit destructor; `test_unordered_map_uninitialised_destroy_succeeds` calls `destroy()`. Both need valid constructed-object evidence; an explicit destructor on a raw non-object is not valid.
- Abort outcomes (21): `test_unordered_map_uninitialised_enable_thread_safety_aborts` → `unordered_map_call_enable_thread_safety`; `test_unordered_map_uninitialised_disable_thread_safety_aborts` → `unordered_map_call_disable_thread_safety`; `test_unordered_map_uninitialised_is_thread_safe_aborts` → `unordered_map_call_is_thread_safe`; `test_unordered_map_uninitialised_lock_aborts` → `unordered_map_call_lock`; `test_unordered_map_uninitialised_unlock_aborts` → `unordered_map_call_unlock`; `test_unordered_map_uninitialised_insert_aborts` → `unordered_map_call_insert`; `test_unordered_map_uninitialised_find_aborts` → `unordered_map_call_find`; `test_unordered_map_uninitialised_find_const_aborts` → `unordered_map_call_find_const`; `test_unordered_map_uninitialised_erase_aborts` → `unordered_map_call_erase`; `test_unordered_map_uninitialised_empty_aborts` → `unordered_map_call_empty`; `test_unordered_map_uninitialised_clear_aborts` → `unordered_map_call_clear`; `test_unordered_map_uninitialised_size_aborts` → `unordered_map_call_size`; `test_unordered_map_uninitialised_bucket_count_aborts` → `unordered_map_call_bucket_count`; `test_unordered_map_uninitialised_has_valid_storage_aborts` → `unordered_map_call_has_valid_storage`; `test_unordered_map_uninitialised_begin_aborts` → `unordered_map_call_begin`; `test_unordered_map_uninitialised_end_aborts` → `unordered_map_call_end`; `test_unordered_map_uninitialised_begin_const_aborts` → `unordered_map_call_begin_const`; `test_unordered_map_uninitialised_end_const_aborts` → `unordered_map_call_end_const`; `test_unordered_map_uninitialised_at_aborts` → `unordered_map_call_at`; `test_unordered_map_uninitialised_at_const_aborts` → `unordered_map_call_at_const`; `test_unordered_map_uninitialised_operator_index_aborts` → `unordered_map_call_operator_index`. Every callback currently expects SIGABRT through the same raw-storage forwarding wrapper.

The local wrapper callback takes a reference to the helper's raw bytes. The const access cases only cast that reference to a const pointer; they still do not create an object.

## Additional inline raw-storage examples outside the 16-file helper index

The following are independently registered cases using zeroed bytes inside their callbacks and the ordinary abort helper. Their object-lifetime problem exists on POSIX and Windows; Windows additionally skips callback-local destructors if SIGABRT is caught:

| Existing registration | Source and behavior |
|---|---|
| `test_ft_string_copy_ctor_from_uninitialised_source_aborts` | Listed above; zeroed raw source used by copy initialization. |
| `test_ft_string_move_ctor_from_uninitialised_source_aborts` | Listed above; zeroed raw source used by move initialization. |
| `test_ft_string_copy_assign_from_uninitialised_source_aborts` | Listed above; zeroed raw source used for assignment. |
| `test_ft_string_move_assign_from_uninitialised_source_aborts` | Listed above; zeroed raw source used for move assignment; callback also owns destination. |
| `test_quaternion_self_move_uninitialised_aborts` | `test_math_linear_algebra_lifecycle_additional.cpp::quaternion_call_self_move_uninitialised` zeroes aligned bytes, reinterprets them as `quaternion`, then calls `move(*self)`. The ordinary helper is `math_expect_sigabrt_additional`. |
| `test_quaternion_destroyed_runtime_method_aborts` | `test_math_linear_algebra_lifecycle_state_matrix.cpp::quaternion_destroyed_normalize_aborts` constructs and destroys a local quaternion, then calls `normalize()` through `test_expect_sigabrt_signal`. On Windows, SIGABRT recovery uses `siglongjmp` and skips the callback-local quaternion destructor. Replay with a valid destroyed quaternion owned outside the jump scope; this repairs existing DESTROYED-normalize evidence and is not a new registration or API MISSING case. |
| `test_string_uninitialised_self_move_assignment_aborts` | `test_move_self_uninitialized_abort.cpp::string_uninitialised_self_move_assignment_operation` move-assigns a raw zeroed `ft_string` to itself. |
| `test_unordered_map_uninitialised_self_move_assignment_succeeds` | `unordered_map_uninitialised_self_move_assignment_operation` self-move-assigns raw zeroed `ft_unordered_map`; expects no abort. |

This is a demonstrated sample, not a census of all inline raw-storage constructions: the search also finds custom inline raw-storage helpers in DUMB and SCMA tests, which are outside this low-level slice. `test_game_uninitialized_destroy_behavior.cpp` uses placement construction in the inspected fixture and is not grouped with these unconstructed examples.

## Math Windows callback-owner replay set

`math_owners.md` identifies 21 existing FT_TEST registrations whose abort callbacks construct nontrivial lifecycle owners inside the ordinary `test_expect_sigabrt_signal` jump scope. Unlike the raw-storage registrations above, these callbacks use normally constructed objects; their Windows defect is that `siglongjmp` catches SIGABRT in-process and skips callback-local destructors. POSIX fork keeps the parent process unchanged and the child aborts, but does not make these Windows cleanup constraints apply on that platform. These are existing-registration fixture repairs, not new Math API behavior cases. The quaternion destroyed `normalize()` row is already included above in the prior 92 count; quaternion raw-storage self-move is separately in the seven inline rows. Do not duplicate either or the existing QG/LA behavior rows.

The seven initialize-twice cases create the named value-constructed owner inside the callback, then call default `initialize()` a second time:

| Existing registration | Callback / concrete operation |
|---|---|
| `test_vector2_initialize_twice_aborts` | `vector2_call_initialize_twice`: construct `vector2(1.0, 2.0)`, call `initialize()`. |
| `test_vector3_initialize_twice_aborts` | `vector3_call_initialize_twice`: construct `vector3(1.0, 2.0, 3.0)`, call `initialize()`. |
| `test_vector4_initialize_twice_aborts` | `vector4_call_initialize_twice`: construct `vector4(1.0, 2.0, 3.0, 4.0)`, call `initialize()`. |
| `test_matrix2_initialize_twice_aborts` | `matrix2_call_initialize_twice`: construct identity `matrix2`, call `initialize()`. |
| `test_matrix3_initialize_twice_aborts` | `matrix3_call_initialize_twice`: construct identity `matrix3`, call `initialize()`. |
| `test_matrix4_initialize_twice_aborts` | `matrix4_call_initialize_twice`: construct identity `matrix4`, call `initialize()`. |
| `test_quaternion_initialize_twice_aborts` | `quaternion_call_initialize_twice`: construct `quaternion(1.0, 0.0, 0.0, 0.0)`, call `initialize()`. |

The seven uninitialized-source copy cases construct a value-constructed destination and a default-constructed source in the callback, then copy-initialize; the objects are genuine on POSIX, but Windows longjmp skips both callback-local destructors:

| Existing registration | Callback / concrete operation |
|---|---|
| `test_vector2_copy_from_uninitialised_source_aborts` | `vector2_copy_from_uninitialised_source`: `destination_value.initialize(source_value)`. |
| `test_vector3_copy_from_uninitialised_source_aborts` | `vector3_copy_from_uninitialised_source`: `destination_value.initialize(source_value)`. |
| `test_vector4_copy_from_uninitialised_source_aborts` | `vector4_copy_from_uninitialised_source`: `destination_value.initialize(source_value)`. |
| `test_matrix2_copy_from_uninitialised_source_aborts` | `matrix2_copy_from_uninitialised_source`: `destination_value.initialize(source_value)`. |
| `test_matrix3_copy_from_uninitialised_source_aborts` | `matrix3_copy_from_uninitialised_source`: `destination_value.initialize(source_value)`. |
| `test_matrix4_copy_from_uninitialised_source_aborts` | `matrix4_copy_from_uninitialised_source`: `destination_value.initialize(source_value)`. |
| `test_quaternion_copy_from_uninitialised_source_aborts` | `quaternion_copy_from_uninitialised_source`: `destination_value.initialize(source_value)`. |

The seven destroyed-owner method cases destroy a callback-local owner and then invoke one guarded method. The right-hand vector/matrix values are callback-local too and also skip cleanup when the Windows jump catches the abort:

| Existing registration | Callback / concrete operation | Count treatment |
|---|---|---|
| `test_vector2_destroyed_runtime_method_aborts` | `vector2_destroyed_get_x_aborts`: destroy `vector_value`, call `get_x()`. | One of the 20 newly itemized fixture repairs. |
| `test_vector3_destroyed_runtime_method_aborts` | `vector3_destroyed_length_aborts`: destroy `vector_value`, call `length()`. | One of the 20 newly itemized fixture repairs. |
| `test_vector4_destroyed_runtime_method_aborts` | `vector4_destroyed_dot_aborts`: destroy `left_value`, call `dot(right_value)`. | One of the 20 newly itemized fixture repairs. |
| `test_matrix2_destroyed_runtime_method_aborts` | `matrix2_destroyed_transform_aborts`: destroy `matrix_value`, call `transform(vector_value)`. | One of the 20 newly itemized fixture repairs. |
| `test_matrix3_destroyed_runtime_method_aborts` | `matrix3_destroyed_invert_aborts`: destroy `matrix_value`, call `invert()`. | One of the 20 newly itemized fixture repairs. |
| `test_matrix4_destroyed_runtime_method_aborts` | `matrix4_destroyed_multiply_aborts`: destroy `left_value`, call `multiply(right_value)`. | One of the 20 newly itemized fixture repairs. |
| `test_quaternion_destroyed_runtime_method_aborts` | `quaternion_destroyed_normalize_aborts`: destroy `quaternion_value`, call `normalize()`. | **Already included above in the prior 92 tally.** |

There are **20 additional unique registrations**: seven initialize-twice, seven uninitialized-source copy, and six destroyed-method cases excluding the already-counted quaternion `normalize()` registration.

## Conservative scope counts

- Generic helper registration references in this slice: **82** — Buffer 1; GNL 6; `ft_string` 6; CPP_class stream classes 31; queue 15; unordered map 23. Some contain non-abort expectations; each still needs fixture evidence review.
- Inline raw-storage registrations in this slice: **7** — four `ft_string` source-state tests, quaternion self-move, string self-move, and unordered-map self-move. The four `ft_string` tests are shown both in their class section and the cross-cutting list, but count once.
- Additional Windows in-process owner/destructor-skip registrations: **23** — the three already-counted string/queue/quaternion rows plus the 20 Math rows listed above. The other Math owner callbacks remain distinct from the quaternion self-move raw-storage registration and are not new API behaviors.
- Total distinct existing registrations in this bounded slice needing an evidence or fixture repair: **112** — 82 generic-helper references + 7 inline raw-storage registrations + 23 callback-owner Windows repairs. This is the prior 92 tally plus 20 unique Math fixture repairs. It is a review-task count, not a Libft API MISSING test count, and not a claim that each expected behavior is contractually correct.
- No API MISSING or overall coverage total changes.
