#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Scripting/scripting.hpp"
#include <cstring>

#include <string>

namespace
{
struct execution_fixture
{
    scripting_engine engine;
    scripting_program program{};
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    int32_t calls = 0;
    ft_bool ordered = FT_FALSE;

    static int32_t callback(const scripting_call_context *, const scripting_value *args,
        uint32_t count, scripting_value *output, void *data) noexcept
    {
        execution_fixture *fixture = static_cast<execution_fixture *>(data);
        ++fixture->calls;
        uint32_t index = 0;
        while (index < count && args[index].type == SCRIPTING_VALUE_INTEGER
            && args[index].integer_value == index)
            ++index;
        fixture->ordered = count == FT_SCRIPTING_MAX_ARGUMENTS && index == count;
        return (scripting_value_set_integer(output, 91));
    }

    int32_t prepare()
    {
        program.format_version = FT_SCRIPTING_BYTECODE_VERSION;
        uint32_t id = 42;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", callback, this, &id));
        FT_ASSERT_EQ(0U, id);
        return (1);
    }

    void emit(scripting_opcode opcode, int64_t operand = 0, uint32_t auxiliary = 0)
    {
        program.instructions[program.instruction_count++] = {opcode, operand, auxiliary};
    }

    int32_t failure(int32_t expected)
    {
        const scripting_value prior = value;
        FT_ASSERT_EQ(expected, engine.execute_program(program, &value));
        FT_ASSERT_EQ(prior.type, value.type);
        FT_ASSERT_EQ(prior.integer_value, value.integer_value);
        FT_ASSERT(prior.string_value == value.string_value);
        FT_ASSERT_EQ(prior.string_length, value.string_length);
        FT_ASSERT_EQ(prior.boolean_value, value.boolean_value);
        return (1);
    }
};
}

// SC-VE01
FT_TEST(test_scripting_verify_version)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    f.program.format_version++;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE02
FT_TEST(test_scripting_verify_empty)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    f.program.instruction_count = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE03
FT_TEST(test_scripting_verify_excess_count)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    f.program.instruction_count = FT_SCRIPTING_MAX_INSTRUCTIONS + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE04
FT_TEST(test_scripting_verify_excess_data)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    f.program.string_data_size = FT_SCRIPTING_MAX_STRING_BYTES + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE05
FT_TEST(test_scripting_verify_boolean_range)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_BOOLEAN, 2);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE06
FT_TEST(test_scripting_verify_load_slot)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_LOAD_LOCAL, FT_SCRIPTING_MAX_LOCALS);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE07
FT_TEST(test_scripting_verify_store_slot)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_STORE_LOCAL, FT_SCRIPTING_MAX_LOCALS);
    f.emit(SCRIPTING_OP_PUSH_NULL);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE08
FT_TEST(test_scripting_verify_string_range)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.program.string_data_size = 3;
    f.emit(SCRIPTING_OP_PUSH_STRING, 2, 2);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE09
FT_TEST(test_scripting_verify_dup_underflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_DUP);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE10
FT_TEST(test_scripting_verify_store_local_underflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_STORE_LOCAL);
    f.emit(SCRIPTING_OP_PUSH_NULL);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE11
FT_TEST(test_scripting_verify_negate_underflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_NEGATE);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE12
FT_TEST(test_scripting_verify_logical_not_underflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_LOGICAL_NOT);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE13
FT_TEST(test_scripting_verify_pop_underflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_POP);
    f.emit(SCRIPTING_OP_PUSH_NULL);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE14
FT_TEST(test_scripting_verify_add_underflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_ADD);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE15
FT_TEST(test_scripting_verify_equal_underflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_EQUAL);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE16
FT_TEST(test_scripting_verify_logical_and_underflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_LOGICAL_AND);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE17
FT_TEST(test_scripting_verify_absent_native)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_CALL_NATIVE, 1, 0);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE18
FT_TEST(test_scripting_verify_excess_arguments)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    uint32_t count = 0;
    while (count++ <= FT_SCRIPTING_MAX_ARGUMENTS)
        f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_CALL_NATIVE, 0, FT_SCRIPTING_MAX_ARGUMENTS + 1U);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE19
FT_TEST(test_scripting_verify_missing_operand)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_CALL_NATIVE, 0, 2);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE20
FT_TEST(test_scripting_verify_missing_condition)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_JUMP_IF_FALSE, 1);
    f.emit(SCRIPTING_OP_PUSH_NULL);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE21
FT_TEST(test_scripting_verify_conditional_target)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_BOOLEAN, 1);
    f.emit(SCRIPTING_OP_JUMP_IF_FALSE, 4);
    f.emit(SCRIPTING_OP_PUSH_NULL);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE22
FT_TEST(test_scripting_verify_jump_target)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_JUMP, 3);
    f.emit(SCRIPTING_OP_PUSH_NULL);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE23
FT_TEST(test_scripting_verify_empty_return)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE24
FT_TEST(test_scripting_verify_surplus_return)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_NULL);
    f.emit(SCRIPTING_OP_PUSH_NULL);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-VE25
FT_TEST(test_scripting_verify_fallthrough)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_NULL);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-EX01
FT_TEST(test_scripting_execute_null_output)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_CALL_NATIVE, 0, 0);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.execute_program(f.program, ft_nullptr));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-EX02
FT_TEST(test_scripting_execute_unsupported_version)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_CALL_NATIVE, 0, 0);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    ++f.program.format_version;
    FT_ASSERT_EQ(1, f.failure(FT_ERR_INVALID_ARGUMENT));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-EX03
FT_TEST(test_scripting_execute_exact_budget)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 7);
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 9);
    f.emit(SCRIPTING_OP_ADD);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.set_operation_limit(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.execute_program(f.program, &f.value));
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, f.value.type);
    FT_ASSERT_EQ(16, f.value.integer_value);
    return (1);
}

// SC-EX04
FT_TEST(test_scripting_execute_budget_retry)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 7);
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 9);
    f.emit(SCRIPTING_OP_ADD);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.set_operation_limit(3));
    FT_ASSERT_EQ(1, f.failure(FT_ERR_FULL));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.set_operation_limit(4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.execute_program(f.program, &f.value));
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, f.value.type);
    FT_ASSERT_EQ(16, f.value.integer_value);
    return (1);
}

// SC-EX05
FT_TEST(test_scripting_execute_zero_divisor)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 7);
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 0);
    f.emit(SCRIPTING_OP_DIVIDE);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(1, f.failure(FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// SC-EX06
FT_TEST(test_scripting_execute_division_range)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER, INT64_MIN);
    f.emit(SCRIPTING_OP_PUSH_INTEGER, -1);
    f.emit(SCRIPTING_OP_DIVIDE);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(1, f.failure(FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// SC-EX07
FT_TEST(test_scripting_execute_negate_minimum)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER, INT64_MIN);
    f.emit(SCRIPTING_OP_NEGATE);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(1, f.failure(FT_ERR_OUT_OF_RANGE));
    return (1);
}

// SC-EX08
FT_TEST(test_scripting_execute_negate_boolean)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_BOOLEAN, 1);
    f.emit(SCRIPTING_OP_NEGATE);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(1, f.failure(FT_ERR_OUT_OF_RANGE));
    return (1);
}

// SC-EX09
FT_TEST(test_scripting_execute_add_overflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER, INT64_MAX);
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 1);
    f.emit(SCRIPTING_OP_ADD);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(1, f.failure(FT_ERR_OUT_OF_RANGE));
    return (1);
}

// SC-EX10
FT_TEST(test_scripting_execute_subtract_overflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER, INT64_MIN);
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 1);
    f.emit(SCRIPTING_OP_SUBTRACT);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(1, f.failure(FT_ERR_OUT_OF_RANGE));
    return (1);
}

// SC-EX11
FT_TEST(test_scripting_execute_multiply_overflow)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER, INT64_MAX);
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 2);
    f.emit(SCRIPTING_OP_MULTIPLY);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(1, f.failure(FT_ERR_OUT_OF_RANGE));
    return (1);
}

// SC-EX12
FT_TEST(test_scripting_execute_arithmetic_type)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_BOOLEAN, 1);
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 3);
    f.emit(SCRIPTING_OP_MULTIPLY);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(1, f.failure(FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// SC-EX13
FT_TEST(test_scripting_execute_borrowed_string)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.compile("\"abc\"", &f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.execute_program(f.program, &f.value));
    FT_ASSERT_EQ(SCRIPTING_VALUE_STRING, f.value.type);
    FT_ASSERT_EQ(3U, f.value.string_length);
    FT_ASSERT(f.value.string_value == f.program.string_data);
    FT_ASSERT_EQ(0, std::memcmp(f.value.string_value, "abc", 4));
    return (1);
}

// SC-EX14
FT_TEST(test_scripting_execute_empty_string)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.compile("\"\"", &f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.execute_program(f.program, &f.value));
    FT_ASSERT_EQ(SCRIPTING_VALUE_STRING, f.value.type);
    FT_ASSERT_EQ(0U, f.value.string_length);
    FT_ASSERT(f.value.string_value == f.program.string_data);
    FT_ASSERT_EQ(0, std::memcmp(f.value.string_value, "", 1));
    return (1);
}

// SC-EX17
FT_TEST(test_scripting_execute_skip_false_branch)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.compile("return if (true) 42 else native();", &f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.execute_program(f.program, &f.value));
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, f.value.type);
    FT_ASSERT_EQ(42, f.value.integer_value);
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-EX18
FT_TEST(test_scripting_execute_skip_true_branch)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.compile("return if (false) native() else 42;", &f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.execute_program(f.program, &f.value));
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, f.value.type);
    FT_ASSERT_EQ(42, f.value.integer_value);
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-EX19
FT_TEST(test_scripting_execute_maximum_arguments)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    uint32_t index = 0;
    while (index < FT_SCRIPTING_MAX_ARGUMENTS)
    {
        f.emit(SCRIPTING_OP_PUSH_INTEGER, index);
        ++index;
    }
    f.emit(SCRIPTING_OP_CALL_NATIVE, 0, FT_SCRIPTING_MAX_ARGUMENTS);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.execute_program(f.program, &f.value));
    FT_ASSERT_EQ(1, f.calls);
    FT_ASSERT_EQ(FT_TRUE, f.ordered);
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, f.value.type);
    FT_ASSERT_EQ(91, f.value.integer_value);
    return (1);
}

// SC-EX15 inline_stack_32
FT_TEST(test_scripting_engine_executes_programs_across_inline_stack_limit)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    constexpr uint32_t depth = 32;
    uint32_t index = 0;
    while (index++ < depth)
        f.emit(SCRIPTING_OP_PUSH_INTEGER, 41);
    index = 1;
    while (index++ < depth)
        f.emit(SCRIPTING_OP_POP);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.execute_program(f.program, &f.value));
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, f.value.type);
    FT_ASSERT_EQ(41, f.value.integer_value);
    return (1);
}

// SC-EX15 deep_stack_33
FT_TEST(test_scripting_deep_stack_33)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    constexpr uint32_t depth = 33;
    uint32_t index = 0;
    while (index++ < depth)
        f.emit(SCRIPTING_OP_PUSH_INTEGER, 41);
    index = 1;
    while (index++ < depth)
        f.emit(SCRIPTING_OP_POP);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.execute_program(f.program, &f.value));
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, f.value.type);
    FT_ASSERT_EQ(41, f.value.integer_value);
    return (1);
}

// SC-EX15 deep_stack_budget
FT_TEST(test_scripting_deep_stack_budget)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    constexpr uint32_t depth = 33;
    uint32_t index = 0;
    while (index++ < depth)
        f.emit(SCRIPTING_OP_PUSH_INTEGER, 41);
    index = 1;
    while (index++ < depth)
        f.emit(SCRIPTING_OP_POP);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.set_operation_limit(32));
    FT_ASSERT_EQ(1, f.failure(FT_ERR_FULL));
    return (1);
}

// SC-EX16 join
FT_TEST(test_scripting_join_depth)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 2);
    f.emit(SCRIPTING_OP_PUSH_BOOLEAN, 1);
    f.emit(SCRIPTING_OP_JUMP_IF_FALSE, 5);
    f.emit(SCRIPTING_OP_PUSH_INTEGER, 1);
    f.emit(SCRIPTING_OP_JUMP, 5);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}

// SC-EX16 opcode
FT_TEST(test_scripting_unsupported_opcode)
{
    execution_fixture f;
    FT_ASSERT_EQ(1, f.prepare());
    f.emit(SCRIPTING_OP_PUSH_INTEGER);
    f.emit(SCRIPTING_OP_RETURN);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.engine.verify_program(f.program));
    f.program.instructions[0].opcode = static_cast<scripting_opcode>(255U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.engine.verify_program(f.program));
    FT_ASSERT_EQ(0, f.calls);
    return (1);
}
