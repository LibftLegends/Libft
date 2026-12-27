#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Scripting/scripting.hpp"
#include <cstring>

static int32_t script_noop(const scripting_call_context *, const scripting_value *,
    uint32_t, scripting_value *result, void *) noexcept
{
    return (scripting_value_set_null(result));
}

// SCR-R01
FT_TEST(test_scripting_receiver_register_native_fresh)
{
    scripting_engine engine;
    uint32_t id = 81;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.register_native("noop", script_noop, ft_nullptr, &id); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R02
FT_TEST(test_scripting_receiver_register_native_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    uint32_t id = 81;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.register_native("noop", script_noop, ft_nullptr, &id); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R03
FT_TEST(test_scripting_receiver_set_operation_limit_fresh)
{
    scripting_engine engine;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.set_operation_limit(11); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R04
FT_TEST(test_scripting_receiver_set_operation_limit_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.set_operation_limit(11); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R05
FT_TEST(test_scripting_receiver_execute_fresh)
{
    scripting_engine engine;
    scripting_value result{};
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.execute("return 3;", &result); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R06
FT_TEST(test_scripting_receiver_execute_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    scripting_value result{};
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.execute("return 3;", &result); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R07
FT_TEST(test_scripting_receiver_compile_fresh)
{
    scripting_engine engine;
    scripting_program program{};
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.compile("return 3;", &program); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R08
FT_TEST(test_scripting_receiver_compile_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    scripting_program program{};
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.compile("return 3;", &program); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R09
FT_TEST(test_scripting_receiver_verify_program_fresh)
{
    scripting_engine engine;
    scripting_engine builder;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.initialize());
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.compile("return 3;", &program));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.verify_program(program); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R10
FT_TEST(test_scripting_receiver_verify_program_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    scripting_engine builder;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.initialize());
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.compile("return 3;", &program));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.verify_program(program); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R11
FT_TEST(test_scripting_receiver_execute_program_fresh)
{
    scripting_engine engine;
    scripting_engine builder;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.initialize());
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.compile("return 3;", &program));
    scripting_value result{};
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.execute_program(program, &result); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R12
FT_TEST(test_scripting_receiver_execute_program_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    scripting_engine builder;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.initialize());
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.compile("return 3;", &program));
    scripting_value result{};
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.execute_program(program, &result); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R13
FT_TEST(test_scripting_receiver_serialize_program_fresh)
{
    scripting_engine engine;
    scripting_engine builder;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.initialize());
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.compile("return 3;", &program));
    uint8_t bytes[128]{};
    uint32_t length = 0;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.serialize_program(program, bytes, sizeof(bytes), &length); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R14
FT_TEST(test_scripting_receiver_serialize_program_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    scripting_engine builder;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.initialize());
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.compile("return 3;", &program));
    uint8_t bytes[128]{};
    uint32_t length = 0;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.serialize_program(program, bytes, sizeof(bytes), &length); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R15
FT_TEST(test_scripting_receiver_deserialize_program_fresh)
{
    scripting_engine engine;
    scripting_engine builder;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.initialize());
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.compile("return 3;", &program));
    uint8_t bytes[128]{};
    uint32_t length = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.serialize_program(program, bytes, sizeof(bytes), &length));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.deserialize_program(bytes, length, &program); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R16
FT_TEST(test_scripting_receiver_deserialize_program_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    scripting_engine builder;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.initialize());
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.compile("return 3;", &program));
    uint8_t bytes[128]{};
    uint32_t length = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, builder.serialize_program(program, bytes, sizeof(bytes), &length));
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.deserialize_program(bytes, length, &program); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R17
FT_TEST(test_scripting_receiver_get_last_diagnostic_fresh)
{
    scripting_engine engine;
    scripting_diagnostic diagnostic{};
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.get_last_diagnostic(&diagnostic); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R18
FT_TEST(test_scripting_receiver_get_last_diagnostic_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    scripting_diagnostic diagnostic{};
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.get_last_diagnostic(&diagnostic); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R19
FT_TEST(test_scripting_receiver_find_native_fresh)
{
    scripting_engine engine;
    uint32_t id = 81;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.find_native("noop", 4, &id); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R20
FT_TEST(test_scripting_receiver_find_native_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    uint32_t id = 81;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.find_native("noop", 4, &id); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R21
FT_TEST(test_scripting_receiver_get_native_name_fresh)
{
    scripting_engine engine;
    const char *name = "seed";
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.get_native_name(0, &name); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R22
FT_TEST(test_scripting_receiver_get_native_name_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    const char *name = "seed";
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.get_native_name(0, &name); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R23
FT_TEST(test_scripting_receiver_get_native_manifest_hash_fresh)
{
    scripting_engine engine;
    uint64_t hash = 99;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.get_native_manifest_hash(&hash); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R24
FT_TEST(test_scripting_receiver_get_native_manifest_hash_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    uint64_t hash = 99;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.get_native_manifest_hash(&hash); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R25
FT_TEST(test_scripting_receiver_get_operation_limit_fresh)
{
    scripting_engine engine;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.get_operation_limit(); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R26
FT_TEST(test_scripting_receiver_get_operation_limit_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.get_operation_limit(); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-R27
FT_TEST(test_scripting_receiver_invoke_native_id_fresh)
{
    scripting_engine engine;
    scripting_value result{};
    scripting_value argument{};
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.invoke_native_id(0, &argument, 1, &result, 1); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    return (1);
}

// SCR-R28
FT_TEST(test_scripting_receiver_invoke_native_id_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    scripting_value result{};
    scripting_value argument{};
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.invoke_native_id(0, &argument, 1, &result, 1); }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SCR-L01
FT_TEST(test_scripting_replace_owned_result)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    scripting_value result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.set_operation_limit(31));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("return \"kept\";", &result));
    const char *original = engine._result_string;
    FT_ASSERT(original != ft_nullptr && result.string_value == original);
    scripting_engine target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.execute("return \"old\";", &result));
    FT_ASSERT(target._result_string != ft_nullptr && target._result_string != original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(engine));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(31U, target.get_operation_limit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.find_native("noop", 4, &id));
    FT_ASSERT_EQ(0U, id);
    FT_ASSERT(target._result_string == original);
    FT_ASSERT_EQ(0, std::memcmp(original, "kept", 4));
    FT_ASSERT(engine._result_string == ft_nullptr);
    FT_ASSERT_EQ(0U, engine._result_string_capacity);
    FT_ASSERT_EQ(0U, engine._native_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(target._result_string == ft_nullptr);
    FT_ASSERT_EQ(0U, target._result_string_capacity);
    FT_ASSERT_EQ(0U, target._native_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

// SCR-L05
FT_TEST(test_scripting_move_into_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    scripting_value result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.set_operation_limit(31));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("return \"kept\";", &result));
    const char *original = engine._result_string;
    FT_ASSERT(original != ft_nullptr && result.string_value == original);
    scripting_engine target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(engine));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(31U, target.get_operation_limit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.find_native("noop", 4, &id));
    FT_ASSERT_EQ(0U, id);
    FT_ASSERT(target._result_string == original);
    FT_ASSERT_EQ(0, std::memcmp(original, "kept", 4));
    FT_ASSERT(engine._result_string == ft_nullptr);
    FT_ASSERT_EQ(0U, engine._result_string_capacity);
    FT_ASSERT_EQ(0U, engine._native_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(target._result_string == ft_nullptr);
    FT_ASSERT_EQ(0U, target._result_string_capacity);
    FT_ASSERT_EQ(0U, target._native_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

// SCR-L06
FT_TEST(test_scripting_self_move_owned)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    scripting_value result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.set_operation_limit(31));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("return \"kept\";", &result));
    const char *original = engine._result_string;
    FT_ASSERT(original != ft_nullptr && result.string_value == original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.move(engine));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, engine._initialised_state);
    FT_ASSERT_EQ(31U, engine.get_operation_limit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.find_native("noop", 4, &id));
    FT_ASSERT_EQ(0U, id);
    FT_ASSERT(engine._result_string == original);
    FT_ASSERT_EQ(0, std::memcmp(original, "kept", 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

// SCR-L02
FT_TEST(test_scripting_repeat_initialize)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.initialize(); }));
    return (1);
}

// SCR-L07
FT_TEST(test_scripting_move_from_fresh)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    scripting_engine source;
    FT_ASSERT_EQ(1, test_guard_abort([&]() { (void)engine.move(source); }));
    return (1);
}

// SCR-L08
FT_TEST(test_scripting_move_from_destroyed)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    scripting_value result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.set_operation_limit(31));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("return \"kept\";", &result));
    const char *original = engine._result_string;
    FT_ASSERT(original != ft_nullptr && result.string_value == original);
    scripting_engine source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    FT_ASSERT(engine._result_string == ft_nullptr);
    FT_ASSERT_EQ(0U, engine._result_string_capacity);
    FT_ASSERT_EQ(0U, engine._native_count);
    return (1);
}

// SC-L07-U
FT_TEST(test_scripting_engine_destroy_from_uninitialized_state)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT(engine._result_string == ft_nullptr);
    FT_ASSERT_EQ(0U, engine._result_string_capacity);
    FT_ASSERT_EQ(0U, engine._native_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    scripting_value result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("return 17;", &result));
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, result.type);
    FT_ASSERT_EQ(17, result.integer_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

// SC-L07-D
FT_TEST(test_scripting_engine_destroy_from_destroyed_state)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT(engine._result_string == ft_nullptr);
    FT_ASSERT_EQ(0U, engine._result_string_capacity);
    FT_ASSERT_EQ(0U, engine._native_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    return (1);
}

// SC-L06
FT_TEST(test_scripting_engine_destroy_then_reinitialize_clears_results)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    scripting_value result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.set_operation_limit(31));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("return \"kept\";", &result));
    const char *original = engine._result_string;
    FT_ASSERT(original != ft_nullptr && result.string_value == original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT(engine._result_string == ft_nullptr);
    FT_ASSERT_EQ(0U, engine._result_string_capacity);
    FT_ASSERT_EQ(0U, engine._native_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, engine.find_native("noop", 4, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    FT_ASSERT_EQ(0U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("return 17;", &result));
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, result.type);
    FT_ASSERT_EQ(17, result.integer_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}
