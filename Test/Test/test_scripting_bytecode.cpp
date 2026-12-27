#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Scripting/scripting.hpp"
#include <cstring>

namespace
{
struct bytecode_fixture
{
    scripting_engine engine;
    scripting_program program{};
    scripting_program destination{};
    uint8_t prior[sizeof(scripting_program)]{};
    uint8_t bytes[FT_SCRIPTING_MAX_SERIALIZED_PROGRAM_BYTES + 1U]{};
    uint8_t snapshot[sizeof(bytes)]{};
    uint32_t size = 0;

    int32_t prepare()
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.compile("return 3;", &program));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.compile("return 87;", &destination));
        destination.string_data[FT_SCRIPTING_MAX_STRING_BYTES - 1U] = 'x';
        destination.instructions[FT_SCRIPTING_MAX_INSTRUCTIONS - 1U].operand = 101;
        std::memcpy(prior, &destination, sizeof(prior));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_program(program, bytes, sizeof(bytes), &size));
        return (1);
    }

    void header(uint32_t offset, uint32_t value)
    {
        uint32_t index = 0;
        while (index < 4)
        {
            bytes[offset + index] = static_cast<uint8_t>(value >> (index * 8));
            ++index;
        }
    }

    int32_t preserved()
    {
        FT_ASSERT_EQ(0, std::memcmp(prior, &destination, sizeof(prior)));
        scripting_value result{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute_program(destination, &result));
        FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, result.type);
        FT_ASSERT_EQ(87, result.integer_value);
        return (1);
    }
};
}

// SC-BE01
FT_TEST(test_scripting_bytecode_null_buffer)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    std::memset(f.bytes, 0xA5, sizeof(f.bytes));
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    uint32_t size = 934;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.serialize_program(f.program,
        ft_nullptr, sizeof(f.bytes), &size));
    FT_ASSERT_EQ(934U, size);
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    return (1);
}

// SC-BE02
FT_TEST(test_scripting_bytecode_null_size)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    std::memset(f.bytes, 0xA5, sizeof(f.bytes));
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    uint32_t size = 934;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.serialize_program(f.program,
        f.bytes, sizeof(f.bytes), ft_nullptr));
    FT_ASSERT_EQ(934U, size);
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    return (1);
}

// SC-BE03
FT_TEST(test_scripting_bytecode_unsupported_program)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.program.format_version = FT_SCRIPTING_BYTECODE_VERSION + 1U;
    std::memset(f.bytes, 0xA5, sizeof(f.bytes));
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    uint32_t size = 934;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.serialize_program(f.program,
        f.bytes, sizeof(f.bytes), &size));
    FT_ASSERT_EQ(934U, size);
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    return (1);
}

// SC-BE04
FT_TEST(test_scripting_bytecode_null_input)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(ft_nullptr, f.size, &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE05
FT_TEST(test_scripting_bytecode_null_destination)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, f.size, ft_nullptr));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE06
FT_TEST(test_scripting_bytecode_short_header)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, FT_SCRIPTING_SERIALIZED_HEADER_BYTES - 1U, &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE07
FT_TEST(test_scripting_bytecode_excess_span)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, sizeof(f.bytes), &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE08
FT_TEST(test_scripting_bytecode_unsupported_version)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.header(4, FT_SCRIPTING_BYTECODE_VERSION + 1U);
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, f.size, &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE09
FT_TEST(test_scripting_bytecode_empty_program)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.header(8, 0);
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, f.size, &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE10
FT_TEST(test_scripting_bytecode_excess_instructions)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.header(8, FT_SCRIPTING_MAX_INSTRUCTIONS + 1U);
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, f.size, &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE11
FT_TEST(test_scripting_bytecode_excess_strings)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.header(12, FT_SCRIPTING_MAX_STRING_BYTES + 1U);
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, f.size, &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE12
FT_TEST(test_scripting_bytecode_trailing_byte)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.bytes[f.size++] = 0x37;
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, f.size, &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE13 checksum
FT_TEST(test_scripting_bytecode_checksum)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.bytes[FT_SCRIPTING_SERIALIZED_HEADER_BYTES] ^= 1U;
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, f.size, &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE13 truncated
FT_TEST(test_scripting_bytecode_truncated)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, f.size - 1U, &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE13 magic
FT_TEST(test_scripting_bytecode_magic)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.bytes[0] ^= 1U;
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.deserialize_program(f.bytes, f.size, &f.destination));
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    FT_ASSERT_EQ(1, f.preserved());
    return (1);
}

// SC-BE13 short_output
FT_TEST(test_scripting_bytecode_short_output)
{
    bytecode_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    std::memset(f.bytes, 0xA5, sizeof(f.bytes));
    std::memcpy(f.snapshot, f.bytes, sizeof(f.bytes));
    uint32_t size = 934;
    FT_ASSERT_EQ(FT_ERR_FULL, f.engine.serialize_program(f.program,
        f.bytes, f.size - 1U, &size));
    FT_ASSERT_EQ(934U, size);
    FT_ASSERT_EQ(0, std::memcmp(f.snapshot, f.bytes, sizeof(f.bytes)));
    return (1);
}
