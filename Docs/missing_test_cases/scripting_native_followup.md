# Scripting native callback and value follow-up

**All planned Scripting cases passed.** See the [Scripting results](scripting_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

Native Windows source and registered `FT_TEST` body inventory, 2026-12-08. Documentation only; no tests/builds run. Reviewed `Libft/AGENTS.md`, `Modules/Scripting/scripting.hpp`, `Modules/Scripting/scripting.cpp`, `Modules/Scripting/README.md`, `missing_test_cases/scripting.md`, `runtime_followup.md`, `test_scripting_engine.cpp`, and `test_scripting_native_manifest.cpp`.

Scope here is bounded native registration, name lookup, callback context/status/results, and the standalone `scripting_value_set_*` helpers. Existing parser, bytecode, serialization, lifecycle, runtime limits, and engine result ownership cases are excluded. The historical Scripting parents in `scripting.md` and `runtime_followup.md` are not retired by these atomic additions. Fixtures use only a finite set of short names and bounded values.

## Proposed missing tests

One independently asserted case per row. For invalid-argument rows, seed output values with sentinels and require no partial publication where the source clearly leaves the output untouched.

| ID | Test and required evidence |
|---|---|
| SCRN-R01 | Call `register_native(nullptr, callback, user_data, &id)` on an initialized engine. Require `FT_ERR_INVALID_ARGUMENT`, unchanged `id`, and no registration. |
| SCRN-R02 | Call `register_native("", callback, user_data, &id)`. Require `FT_ERR_INVALID_ARGUMENT`, unchanged `id`, and no registration. |
| SCRN-R03 | Call `register_native("native", nullptr, user_data, &id)`. Require `FT_ERR_INVALID_ARGUMENT`, unchanged `id`, and no registration. |
| SCRN-R04 | Call `register_native("native", callback, user_data, nullptr)`. Require `FT_ERR_INVALID_ARGUMENT` and unchanged native count. |
| SCRN-R05 | Register exactly `FT_SCRIPTING_MAX_NATIVES` distinct short names and attempt one more. Require `FT_ERR_FULL`, unchanged output ID and count, and successful lookup of the final accepted name. |
| SCRN-L01 | Register one short name, call `get_native_name(0, &name)`, and assert success, exact NUL-terminated name, and a borrowed pointer to the current registry entry. Keep the registry live and unchanged while checking the pointer. |
| SCRN-L02 | Call `get_native_name` with an out-of-range ID and a seeded output pointer. Require `FT_ERR_INVALID_ARGUMENT` and unchanged output pointer. |
| SCRN-L03 | Call `find_native` with a zero name length and a valid short-name pointer. Require `FT_ERR_INVALID_ARGUMENT` and unchanged ID output. |
| SCRN-L04 | Call `find_native` with a null name and nonzero length. Require `FT_ERR_INVALID_ARGUMENT` and unchanged ID output. |
| SCRN-L05 | Call `find_native` with a valid name and null ID output. Require `FT_ERR_INVALID_ARGUMENT`. |
| SCRN-C01 | Register a deterministic callback with a state fixture as `user_data`, then execute `native(4, 9)`. Have the callback record `context->engine`, native ID `0`, operation count `3`, argument count/order/types/values, and received user-data identity; set a typed integer result. Assert every recorded value and the returned result. |
| SCRN-C02 | Register a callback that writes a sentinel value to its callback result and then returns a distinctive error. Seed the caller's `scripting_value`, execute one call, and require exact error propagation plus unchanged caller result fields. |
| SCRN-V01 | Seed all `scripting_value` fields, call `scripting_value_set_null`, and require success, null type, zero integer/length, null string pointer, and false boolean. |
| SCRN-V02 | Seed all fields, call `scripting_value_set_integer` with a negative ordinary value, and require integer type/value and reset string/length/boolean fields. |
| SCRN-V03 | Seed all fields, call `scripting_value_set_string` with a short static byte array and explicit length, and require the exact pointer/length plus reset integer/boolean fields. |
| SCRN-V04 | Seed all fields, call `scripting_value_set_boolean` with `FT_FALSE`, and require false type/value and reset integer/string fields. |
| SCRN-V05 | Call `scripting_value_set_null(nullptr)`. Require `FT_ERR_INVALID_ARGUMENT`. |
| SCRN-V06 | Call `scripting_value_set_integer(nullptr, 7)`. Require `FT_ERR_INVALID_ARGUMENT`. |
| SCRN-V07 | Call `scripting_value_set_string(nullptr, "x", 1)`. Require `FT_ERR_INVALID_ARGUMENT`. |
| SCRN-V08 | Call `scripting_value_set_boolean(nullptr, FT_TRUE)`. Require `FT_ERR_INVALID_ARGUMENT`. |
| SCRN-V09 | With a seeded value, call `scripting_value_set_string(&value, nullptr, 1)`. Require `FT_ERR_INVALID_ARGUMENT` and unchanged fields. |
| SCRN-V10 | With a seeded value, call `scripting_value_set_string(&value, short_buffer, FT_SCRIPTING_MAX_STRING_BYTES + 1U)`. Require `FT_ERR_INVALID_ARGUMENT` and unchanged fields. |
| SCRN-V11 | Call `scripting_value_set_string(&value, nullptr, 0)`. Require success, string type, null pointer, zero length, and reset inactive fields. |
| SCRN-V12 | Pass a fixed buffer of exactly `FT_SCRIPTING_MAX_STRING_BYTES` bytes and that explicit length to `scripting_value_set_string`. Require success and exact pointer/length retention; no terminator is required by the length-based helper. |
| SCRN-L06 | Call `get_native_name` with a registered ID and a null output. Require invalid argument. |
| SCRN-M01 | Hash an initialized empty registry and compare the result with a fixture-calculated digest of the documented domain, version and zero count. |
| SCRN-M02 | Hash a registry with one short name and compare against an independent digest of its canonical ID, length and name bytes. Existing equality/sensitivity assertions can pass even if the serialized field order is wrong. |
| SCRN-I01 | Call public `invoke_native_id` with a registered ID, a null arguments pointer and a positive argument count. Assert invalid argument and no callback. |
| SCRN-I02 | Call public `invoke_native_id` with a registered ID, one valid argument and a null result. Assert invalid argument and no callback. |
| SCRN-I03 | Call public `invoke_native_id` with one more argument than supported. Use a valid bounded array of that length and assert invalid argument before callback execution. |
| SCRN-I04 | Call public `invoke_native_id` with an ID absent from the registry. Assert invalid argument, unchanged result and zero callback invocations. |
| SCRN-I05 | Call public `invoke_native_id` successfully with explicit arguments and a nonzero operation count. Assert the callback receives the exact context and publishes a complete result only once. |
| SCRN-I06 | Call public `invoke_native_id` with a callback that writes a staged result and returns a distinct error. Require error propagation and an unchanged caller result. The public direct dispatcher currently gives the callback the caller's result pointer. |

## Existing-body assertion corrections

Two existing registrations need corrections:

| Existing body | Assertion to add |
|---|---|
| `test_scripting_native_lookup_preserves_names_and_ids_across_move` | After duplicate registration returns `FT_ERR_ALREADY_EXISTS`, assert `native_id` remains `1U`; the test already seeded it from the preceding successful registration. |
| `test_scripting_native_lookup_preserves_names_and_ids_across_move` | After `find_native("alpha!", 6U, &native_id)` returns `FT_ERR_NOT_FOUND`, assert the seeded output remains `0U` from the preceding successful prefix lookup; this distinguishes not-found from a partially published ID. |
| `test_scripting_native_manifest_hash_rejects_invalid_lifecycle_and_output` | Retain its initialized-engine null-output assertion. Replace the two inactive-receiver status assertions with the independent native child cases SCR-R23 and SCR-R24 from [the lifecycle checklist](scripting_lifecycle_followup.md). |

`test_scripting_engine_invokes_typed_native_callback` covers successful integer callback execution and duplicate-name status. `test_scripting_engine_keeps_native_owned_string_results_borrowed` covers externally owned callback string results and bytecode string retention. Manifest tests cover pointer-independent hashes, name/order sensitivity, seeded output preservation for hash validation, a moved registry, longest/oversized names, and name-based `find_native` success/not-found. The bounded/malformed execution body covers missing-native `FT_ERR_NOT_FOUND`. Define the success contract for a callback that never writes its result before adding a separate result-publication case.

The README documents `scripting_value_set_null` and `_integer` as callback result constructors; `_string` and `_boolean` are public declarations and used by runtime fixtures but their standalone field-reset and argument-boundary behaviors have no direct body assertions.

## Counts

- New missing cases: **33** (5 registration, 6 lookup, 2 manifest, 2 callback, 6 direct invocation, and 12 value-helper cases).
- Existing-body corrections: **2** (one lookup registration and one manifest registration).
- Existing cases retired: **0**.
- Test-support: **2 small callback helpers** (one state-recording callback for SCRN-C01 and one deterministic failing callback for SCRN-C02); all other rows can use local arrays, short names, and existing callbacks.
