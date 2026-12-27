#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Scripting/scripting.hpp"
#include <cstring>

#include "test_cma_failure_injection.hpp"
#include <string>

namespace
{
int32_t count_calls(const scripting_call_context *, const scripting_value *,
    uint32_t, scripting_value *result, void *data) noexcept
{
    ++*static_cast<int32_t *>(data);
    return (scripting_value_set_null(result));
}

ft_bool diagnostic_matches(scripting_engine &engine, int32_t code, uint32_t offset, uint32_t length)
{
    scripting_diagnostic diagnostic{};
    return (engine.get_last_diagnostic(&diagnostic) == FT_ERR_SUCCESS
        && diagnostic.error_code == code && diagnostic.source_offset == offset
        && diagnostic.source_length == length);
}

int32_t rejected_source(scripting_engine &engine, const char *source, int32_t code)
{
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.compile("return 87;", &program));
    unsigned char prior[sizeof(program)];
    std::memcpy(prior, &program, sizeof(program));
    FT_ASSERT_EQ(code, engine.compile(source, &program));
    FT_ASSERT_EQ(0, std::memcmp(prior, &program, sizeof(program)));
    return (1);
}

std::string additions()
{
    std::string source("1");
    uint32_t terms = FT_SCRIPTING_MAX_INSTRUCTIONS / 2U;
    while (--terms)
        source += "+1";
    return (source);
}

std::string declarations()
{
    std::string source;
    uint32_t index = 0;
    while (index < FT_SCRIPTING_MAX_LOCALS)
    {
        source += "let x" + std::to_string(index) + " = " + std::to_string(index) + ";";
        ++index;
    }
    return (source);
}

std::string arguments()
{
    std::string source("native(1");
    uint32_t count = 1;
    while (count++ < FT_SCRIPTING_MAX_ARGUMENTS)
        source += ",1";
    return (source);
}
}

// SCR-S01
FT_TEST(test_scripting_source_null_compile)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(1, rejected_source(engine, ft_nullptr, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// SCR-S02
FT_TEST(test_scripting_source_null_execute)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.execute(ft_nullptr, &value));
    FT_ASSERT_EQ(prior.type, value.type);
    FT_ASSERT_EQ(prior.integer_value, value.integer_value);
    FT_ASSERT(value.string_value == prior.string_value);
    FT_ASSERT_EQ(prior.string_length, value.string_length);
    FT_ASSERT_EQ(prior.boolean_value, value.boolean_value);
    return (1);
}

// SCR-S10
FT_TEST(test_scripting_source_literal_overflow)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, engine.execute("9223372036854775808", &value));
    FT_ASSERT_EQ(prior.type, value.type);
    FT_ASSERT_EQ(prior.integer_value, value.integer_value);
    FT_ASSERT(value.string_value == prior.string_value);
    FT_ASSERT_EQ(prior.string_length, value.string_length);
    FT_ASSERT_EQ(prior.boolean_value, value.boolean_value);
    return (1);
}

// SCR-S30
FT_TEST(test_scripting_source_runtime_diagnostic)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    const scripting_value prior = value;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.execute("4 / 0", &value));
    FT_ASSERT_EQ(prior.type, value.type);
    FT_ASSERT_EQ(prior.integer_value, value.integer_value);
    FT_ASSERT(value.string_value == prior.string_value);
    FT_ASSERT_EQ(prior.string_length, value.string_length);
    FT_ASSERT_EQ(prior.boolean_value, value.boolean_value);
    FT_ASSERT(diagnostic_matches(engine, FT_ERR_INVALID_ARGUMENT, 0, 0));
    return (1);
}

// SCR-S03
FT_TEST(test_scripting_source_exact_bytes)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    const std::string text = std::string(FT_SCRIPTING_MAX_SOURCE_BYTES - 1U, ' ') + "7";
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.compile(text.c_str(), &program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.verify_program(program));
    scripting_value value{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute_program(program, &value));
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, value.type);
    FT_ASSERT_EQ(7, value.integer_value);
    return (1);
}

// SCR-S04
FT_TEST(test_scripting_source_exact_literal)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    const std::string text = "\"" + std::string(FT_SCRIPTING_MAX_STRING_BYTES - 1U, 'x') + "\"";
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.compile(text.c_str(), &program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.verify_program(program));
    FT_ASSERT_EQ(FT_SCRIPTING_MAX_STRING_BYTES, program.string_data_size);
    FT_ASSERT_EQ(0, program.string_data[FT_SCRIPTING_MAX_STRING_BYTES - 1U]);
    return (1);
}

// SCR-S05
FT_TEST(test_scripting_source_exact_instructions)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    const std::string text = additions();
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.compile(text.c_str(), &program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.verify_program(program));
    FT_ASSERT_EQ(FT_SCRIPTING_MAX_INSTRUCTIONS, program.instruction_count);
    return (1);
}

// SCR-S06
FT_TEST(test_scripting_source_exact_locals)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    const std::string text = declarations() + "return x" + std::to_string(FT_SCRIPTING_MAX_LOCALS - 1U) + ";";
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.compile(text.c_str(), &program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.verify_program(program));
    scripting_value value{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute_program(program, &value));
    FT_ASSERT_EQ(SCRIPTING_VALUE_INTEGER, value.type);
    FT_ASSERT_EQ(FT_SCRIPTING_MAX_LOCALS - 1U, value.integer_value);
    return (1);
}

// SCR-S07
FT_TEST(test_scripting_source_exact_arguments)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    int32_t calls = 0;
    uint32_t id = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", count_calls, &calls, &id));
    const std::string text = arguments() + ")";
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.compile(text.c_str(), &program));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.verify_program(program));
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// SCR-S08
FT_TEST(test_scripting_source_zero_limit)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.set_operation_limit(71));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, engine.set_operation_limit(0));
    FT_ASSERT_EQ(71U, engine.get_operation_limit());
    return (1);
}

// SCR-S23
FT_TEST(test_scripting_source_excess_limit)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.set_operation_limit(71));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, engine.set_operation_limit(FT_SCRIPTING_MAX_OPERATIONS + 1U));
    FT_ASSERT_EQ(71U, engine.get_operation_limit());
    return (1);
}

// SCR-S09
FT_TEST(test_scripting_source_first_allocation)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    const scripting_value prior = value;
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const int32_t armed = test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE);
    const int32_t status = engine.execute("\"first\"", &value);
    const int32_t ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(6U, control.denied_size);
    FT_ASSERT_EQ(prior.type, value.type);
    FT_ASSERT_EQ(prior.integer_value, value.integer_value);
    FT_ASSERT(value.string_value == prior.string_value);
    FT_ASSERT_EQ(prior.string_length, value.string_length);
    FT_ASSERT_EQ(prior.boolean_value, value.boolean_value);
    FT_ASSERT(engine._result_string == ft_nullptr);
    FT_ASSERT_EQ(0U, engine._result_string_capacity);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("\"first\"", &value));
    FT_ASSERT_EQ(0, std::strcmp(value.string_value, "first"));
    return (1);
}

// SCR-S24
FT_TEST(test_scripting_source_growth_failure)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    const scripting_value prior = value;
    scripting_value old{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("\"first\"", &old));
    const char *storage = engine._result_string;
    FT_ASSERT(old.string_value == storage && storage != ft_nullptr);
    FT_ASSERT_EQ(6U, engine._result_string_capacity);
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const int32_t armed = test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE);
    const int32_t status = engine.execute("\"extended\"", &value);
    const int32_t ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(9U, control.denied_size);
    FT_ASSERT_EQ(prior.type, value.type);
    FT_ASSERT_EQ(prior.integer_value, value.integer_value);
    FT_ASSERT(value.string_value == prior.string_value);
    FT_ASSERT_EQ(prior.string_length, value.string_length);
    FT_ASSERT_EQ(prior.boolean_value, value.boolean_value);
    FT_ASSERT(engine._result_string == storage);
    FT_ASSERT_EQ(6U, engine._result_string_capacity);
    FT_ASSERT_EQ(0, std::memcmp(storage, "first", 6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("\"extended\"", &value));
    FT_ASSERT_EQ(0, std::strcmp(value.string_value, "extended"));
    return (1);
}

// SCR-S25
FT_TEST(test_scripting_source_reuse_capacity)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    scripting_value value{SCRIPTING_VALUE_STRING, 71, "prior", 5, FT_TRUE};
    scripting_value old{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.execute("\"first\"", &old));
    const char *storage = engine._result_string;
    FT_ASSERT(old.string_value == storage && storage != ft_nullptr);
    FT_ASSERT_EQ(6U, engine._result_string_capacity);
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const int32_t armed = test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE);
    const int32_t status = engine.execute("\"ok\"", &value);
    const int32_t ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, control.allocation_attempts);
    FT_ASSERT(value.string_value == storage && engine._result_string == storage);
    FT_ASSERT_EQ(6U, engine._result_string_capacity);
    FT_ASSERT_EQ(2U, value.string_length);
    FT_ASSERT_EQ(0, std::memcmp(storage, "ok", 3));
    return (1);
}

// SCR-S16
FT_TEST(test_scripting_source_null_program)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.compile("1", ft_nullptr));
    return (1);
}

// SCR-S17
FT_TEST(test_scripting_source_null_result)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.execute("1", ft_nullptr));
    return (1);
}

// SCR-S18
FT_TEST(test_scripting_source_excess_bytes)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    const std::string text = std::string(FT_SCRIPTING_MAX_SOURCE_BYTES, ' ') + "7";
    FT_ASSERT_EQ(1, rejected_source(engine, text.c_str(), FT_ERR_OUT_OF_RANGE));
    return (1);
}

// SCR-S19
FT_TEST(test_scripting_source_excess_literal)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    const std::string text = "\"" + std::string(FT_SCRIPTING_MAX_STRING_BYTES, 'x') + "\"";
    FT_ASSERT_EQ(1, rejected_source(engine, text.c_str(), FT_ERR_FULL));
    return (1);
}

// SCR-S20
FT_TEST(test_scripting_source_excess_instructions)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    const std::string text = "-" + additions();
    FT_ASSERT_EQ(1, rejected_source(engine, text.c_str(), FT_ERR_FULL));
    return (1);
}

// SCR-S21
FT_TEST(test_scripting_source_excess_locals)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    const std::string prefix = declarations();
    const std::string text = prefix + "let extra = 1; return 1;";
    FT_ASSERT_EQ(1, rejected_source(engine, text.c_str(), FT_ERR_FULL));
    FT_ASSERT(diagnostic_matches(engine, FT_ERR_FULL, static_cast<uint32_t>(prefix.size()) + 4U, 1));
    return (1);
}

// SCR-S22
FT_TEST(test_scripting_source_excess_arguments)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    int32_t calls = 0;
    uint32_t id = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_native("native", count_calls, &calls, &id));
    const std::string text = arguments() + ",1)";
    FT_ASSERT_EQ(1, rejected_source(engine, text.c_str(), FT_ERR_FULL));
    FT_ASSERT_EQ(0, calls);
    return (1);
}

// SCR-S26
FT_TEST(test_scripting_source_duplicate)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(1, rejected_source(engine, "let abc = 1; let abc = 2; return abc;", FT_ERR_ALREADY_EXISTS));
    FT_ASSERT(diagnostic_matches(engine, FT_ERR_ALREADY_EXISTS, 17, 3));
    return (1);
}

// SCR-S27
FT_TEST(test_scripting_source_missing_equals)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(1, rejected_source(engine, "let a 1; return a;", FT_ERR_INVALID_ARGUMENT));
    FT_ASSERT(diagnostic_matches(engine, FT_ERR_INVALID_ARGUMENT, 6, 1));
    return (1);
}

// SCR-S28
FT_TEST(test_scripting_source_missing_semicolon)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(1, rejected_source(engine, "let a = 1 return a;", FT_ERR_INVALID_ARGUMENT));
    FT_ASSERT(diagnostic_matches(engine, FT_ERR_INVALID_ARGUMENT, 10, 1));
    return (1);
}

// SCR-S29
FT_TEST(test_scripting_source_null_diagnostic)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.get_last_diagnostic(ft_nullptr));
    return (1);
}

// SCR-S31
FT_TEST(test_scripting_source_replace_diagnostic)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.compile("true &&", &program));
    FT_ASSERT(diagnostic_matches(engine, FT_ERR_INVALID_ARGUMENT, 7, 1));
    const std::string text = std::string(FT_SCRIPTING_MAX_SOURCE_BYTES, ' ') + "7";
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, engine.compile(text.c_str(), &program));
    scripting_diagnostic diagnostic{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_last_diagnostic(&diagnostic));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, diagnostic.error_code);
    return (1);
}

// SCR-S32
FT_TEST(test_scripting_source_reset_diagnostic)
{
    scripting_engine engine;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize());
    scripting_program program{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.compile("true &&", &program));
    FT_ASSERT(diagnostic_matches(engine, FT_ERR_INVALID_ARGUMENT, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.compile("1", &program));
    FT_ASSERT(diagnostic_matches(engine, FT_ERR_SUCCESS, 0, 0));
    return (1);
}
