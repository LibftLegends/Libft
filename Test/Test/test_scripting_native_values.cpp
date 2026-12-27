#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Scripting/scripting.hpp"
#include <cstring>

static int32_t script_noop(const scripting_call_context *, const scripting_value *,
    uint32_t, scripting_value *result, void *) noexcept
{
    return (scripting_value_set_null(result));
}
#include <cstdio>

namespace
{
struct native_probe
{
    scripting_call_context context{};
    scripting_value arguments[2]{};
    uint32_t count = 0;
    uint32_t calls = 0;
    void *received = ft_nullptr;
    int32_t status = FT_ERR_SUCCESS;
};

int32_t capture_native(const scripting_call_context *context, const scripting_value *args,
    uint32_t count, scripting_value *result, void *data) noexcept
{
    native_probe *probe = static_cast<native_probe *>(data);
    ++probe->calls;
    probe->received = data;
    probe->context = *context;
    probe->count = count;
    if (count == 2)
    {
        probe->arguments[0] = args[0];
        probe->arguments[1] = args[1];
    }
    const int32_t status = scripting_value_set_integer(result, 73);
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (probe->status);
}

ft_bool same_value(const scripting_value &value, const scripting_value &expected)
{
    return (value.type == expected.type && value.integer_value == expected.integer_value
        && value.string_value == expected.string_value && value.string_length == expected.string_length
        && value.boolean_value == expected.boolean_value);
}

uint64_t fixture_manifest(const uint8_t *suffix, ft_size_t count)
{
    const char domain[] = "Libft.Scripting.NativeManifest";
    uint64_t hash = UINT64_C(0xcbf29ce484222325);
    ft_size_t index = 0;
    while (index < sizeof(domain))
    {
        hash = (hash ^ domain[index]) * UINT64_C(0x100000001b3);
        ++index;
    }
    index = 0;
    while (index < count)
    {
        hash = (hash ^ suffix[index]) * UINT64_C(0x100000001b3);
        ++index;
    }
    return (hash);
}
}

// SCRN-R01
FT_TEST(test_scripting_native_register_null_name)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.register_native(ft_nullptr, script_noop, ft_nullptr, &id));
    FT_ASSERT_EQ(81U, id);
    FT_ASSERT_EQ(0U, engine._native_count);
    return (1);
}

// SCRN-R02
FT_TEST(test_scripting_native_register_empty_name)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.register_native("", script_noop, ft_nullptr, &id));
    FT_ASSERT_EQ(81U, id);
    FT_ASSERT_EQ(0U, engine._native_count);
    return (1);
}

// SCRN-R03
FT_TEST(test_scripting_native_register_null_callback)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.register_native("native", ft_nullptr, ft_nullptr, &id));
    FT_ASSERT_EQ(81U, id);
    FT_ASSERT_EQ(0U, engine._native_count);
    return (1);
}

// SCRN-R04
FT_TEST(test_scripting_native_register_null_id)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.register_native("native", script_noop, ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(81U, id);
    FT_ASSERT_EQ(0U, engine._native_count);
    return (1);
}

// SCRN-R05
FT_TEST(test_scripting_native_registry_capacity)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    char name[32]{};
    uint32_t index = 0;
    int32_t length = 0;
    while (index < FT_SCRIPTING_MAX_NATIVES)
    {
        length = std::snprintf(name, sizeof(name), "slot%u", index);
        FT_ASSERT(length > 0 && length < 32);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native(name, script_noop, ft_nullptr, &id));
        FT_ASSERT_EQ(index, id);
        ++index;
    }
    id = 777;
    FT_ASSERT_EQ(FT_ERR_FULL, engine.register_native("extra", script_noop, ft_nullptr, &id));
    FT_ASSERT_EQ(777U, id);
    FT_ASSERT_EQ(FT_SCRIPTING_MAX_NATIVES, engine._native_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.find_native(name, static_cast<uint32_t>(length), &id));
    FT_ASSERT_EQ(FT_SCRIPTING_MAX_NATIVES - 1U, id);
    return (1);
}

// SCRN-L01
FT_TEST(test_scripting_native_borrowed_name)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    const char *name = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_native_name(0, &name));
    FT_ASSERT(name == engine._natives[0].name);
    FT_ASSERT_EQ(0, std::memcmp(name, "noop", 5));
    return (1);
}

// SCRN-L02
FT_TEST(test_scripting_native_unknown_name)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    const char *prior = "old";
    const char *name = prior;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.get_native_name(1, &name));
    FT_ASSERT(name == prior);
    return (1);
}

// SCRN-L03
FT_TEST(test_scripting_native_zero_length)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    id = 91;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.find_native("noop", 0, &id));
    FT_ASSERT_EQ(91U, id);
    return (1);
}

// SCRN-L04
FT_TEST(test_scripting_native_null_lookup)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    id = 91;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.find_native(ft_nullptr, 4, &id));
    FT_ASSERT_EQ(91U, id);
    return (1);
}

// SCRN-L05
FT_TEST(test_scripting_native_null_lookup_id)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.find_native("noop", 4, ft_nullptr));
    return (1);
}

// SCRN-L06
FT_TEST(test_scripting_native_null_name_output)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.get_native_name(0, ft_nullptr));
    return (1);
}

// SCRN-M01
FT_TEST(test_scripting_native_manifest_empty)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    const uint8_t bytes[] = {1, 0, 0, 0, 0, 0, 0, 0};
    uint64_t hash = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_native_manifest_hash(&hash));
    FT_ASSERT_EQ(fixture_manifest(bytes, sizeof(bytes)), hash);
    return (1);
}

// SCRN-M02
FT_TEST(test_scripting_native_manifest_single)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("noop", script_noop, ft_nullptr, &id));
    const uint8_t bytes[] = {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 'n', 'o', 'o', 'p'};
    uint64_t hash = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_native_manifest_hash(&hash));
    FT_ASSERT_EQ(fixture_manifest(bytes, sizeof(bytes)), hash);
    return (1);
}

// SCRN-V01
FT_TEST(test_scripting_native_value_null)
{
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_null(&value));
    const scripting_value prior{SCRIPTING_VALUE_NULL, 0, ft_nullptr, 0, FT_FALSE};
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-V02
FT_TEST(test_scripting_native_value_integer)
{
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&value, -4));
    const scripting_value prior{SCRIPTING_VALUE_INTEGER, -4, ft_nullptr, 0, FT_FALSE};
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-V03
FT_TEST(test_scripting_native_value_string)
{
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    const char bytes[] = {'a', 0, 'b'};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_string(&value, bytes, 3));
    const scripting_value prior{SCRIPTING_VALUE_STRING, 0, bytes, 3, FT_FALSE};
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-V04
FT_TEST(test_scripting_native_value_false)
{
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_boolean(&value, FT_FALSE));
    const scripting_value prior{SCRIPTING_VALUE_BOOLEAN, 0, ft_nullptr, 0, FT_FALSE};
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-V05
FT_TEST(test_scripting_native_value_null_target)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, scripting_value_set_null(ft_nullptr));
    return (1);
}

// SCRN-V06
FT_TEST(test_scripting_native_value_integer_target)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, scripting_value_set_integer(ft_nullptr, 7));
    return (1);
}

// SCRN-V07
FT_TEST(test_scripting_native_value_string_target)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, scripting_value_set_string(ft_nullptr, "x", 1));
    return (1);
}

// SCRN-V08
FT_TEST(test_scripting_native_value_boolean_target)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, scripting_value_set_boolean(ft_nullptr, FT_TRUE));
    return (1);
}

// SCRN-V09
FT_TEST(test_scripting_native_value_missing_data)
{
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, scripting_value_set_string(&value, ft_nullptr, 1));
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-V10
FT_TEST(test_scripting_native_value_oversized)
{
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, scripting_value_set_string(&value, "x", FT_SCRIPTING_MAX_STRING_BYTES + 1U));
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-V11
FT_TEST(test_scripting_native_value_empty_string)
{
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_string(&value, ft_nullptr, 0));
    const scripting_value prior{SCRIPTING_VALUE_STRING, 0, ft_nullptr, 0, FT_FALSE};
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-V12
FT_TEST(test_scripting_native_value_max_string)
{
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    const char bytes[FT_SCRIPTING_MAX_STRING_BYTES]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_string(&value, bytes, FT_SCRIPTING_MAX_STRING_BYTES));
    const scripting_value prior{SCRIPTING_VALUE_STRING, 0, bytes, FT_SCRIPTING_MAX_STRING_BYTES, FT_FALSE};
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-I01
FT_TEST(test_scripting_native_null_arguments)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    native_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", capture_native, &probe, &id));
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    scripting_value args[FT_SCRIPTING_MAX_ARGUMENTS + 1U]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[0], 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[1], 9));
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.invoke_native_id(id, ft_nullptr, 1, &value, 37));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-I02
FT_TEST(test_scripting_native_null_result)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    native_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", capture_native, &probe, &id));
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    scripting_value args[FT_SCRIPTING_MAX_ARGUMENTS + 1U]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[0], 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[1], 9));
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.invoke_native_id(id, args, 1, ft_nullptr, 37));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-I03
FT_TEST(test_scripting_native_excess_arguments)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    native_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", capture_native, &probe, &id));
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    scripting_value args[FT_SCRIPTING_MAX_ARGUMENTS + 1U]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[0], 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[1], 9));
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.invoke_native_id(id, args, FT_SCRIPTING_MAX_ARGUMENTS + 1U, &value, 37));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-I04
FT_TEST(test_scripting_native_unknown_id)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    native_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", capture_native, &probe, &id));
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    scripting_value args[FT_SCRIPTING_MAX_ARGUMENTS + 1U]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[0], 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[1], 9));
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.invoke_native_id(id + 1U, args, 2, &value, 37));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-I05
FT_TEST(test_scripting_native_direct_context)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    native_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", capture_native, &probe, &id));
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    scripting_value args[FT_SCRIPTING_MAX_ARGUMENTS + 1U]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[0], 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[1], 9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.invoke_native_id(id, args, 2, &value, 37));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.received == &probe && probe.context.engine == &engine);
    FT_ASSERT_EQ(0U, probe.context.native_id);
    FT_ASSERT_EQ(2U, probe.count);
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, probe.arguments[0].type);
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, probe.arguments[1].type);
    FT_ASSERT_EQ(4, probe.arguments[0].integer_value);
    FT_ASSERT_EQ(9, probe.arguments[1].integer_value);
    const scripting_value prior{SCRIPTING_VALUE_INTEGER, 73, ft_nullptr, 0, FT_FALSE};
    FT_ASSERT_EQ(37U, probe.context.operation_count);
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-I06
FT_TEST(test_scripting_native_direct_failure)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    native_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", capture_native, &probe, &id));
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    scripting_value args[FT_SCRIPTING_MAX_ARGUMENTS + 1U]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[0], 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scripting_value_set_integer(&args[1], 9));
    probe.status = FT_ERR_ALREADY_EXISTS;
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, engine.invoke_native_id(id, args, 2, &value, 37));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-C01
FT_TEST(test_scripting_native_script_context)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    native_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", capture_native, &probe, &id));
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("native(4, 9)", &value));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.received == &probe && probe.context.engine == &engine);
    FT_ASSERT_EQ(0U, probe.context.native_id);
    FT_ASSERT_EQ(2U, probe.count);
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, probe.arguments[0].type);
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, probe.arguments[1].type);
    FT_ASSERT_EQ(4, probe.arguments[0].integer_value);
    FT_ASSERT_EQ(9, probe.arguments[1].integer_value);
    const scripting_value prior{SCRIPTING_VALUE_INTEGER, 73, ft_nullptr, 0, FT_FALSE};
    FT_ASSERT_EQ(3U, probe.context.operation_count);
    FT_ASSERT(same_value(value, prior));
    return (1);
}

// SCRN-C02
FT_TEST(test_scripting_native_script_failure)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    uint32_t id = 81;
    native_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", capture_native, &probe, &id));
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    probe.status = FT_ERR_ALREADY_EXISTS;
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, engine.execute("native(4, 9)", &value));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(same_value(value, prior));
    return (1);
}
