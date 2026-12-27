#include "test_parser_guard_fixture.hpp"
#include "../../Modules/Parser/document_backend.hpp"

// PLB-M01
FT_TEST(test_parser_memory_source_growth_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const char payload[] = "a payload longer than the old buffer";
    owner.set_data(payload, sizeof(payload) - 1U);
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control,
        TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.read_all(output));
    FT_ASSERT_EQ(attempts + 1U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(2U * (sizeof(payload) - 1U) + 1U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, ft_strcmp("prior", output.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_all(output));
    FT_ASSERT_EQ(0, ft_strcmp(payload, output.c_str()));
    return (1);
}

// PLB-M02
FT_TEST(test_parser_memory_sink_growth_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const char payload[] = "a payload longer than the old buffer";
    owner.set_storage(&output);
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control,
        TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.write_all(payload, sizeof(payload) - 1U));
    FT_ASSERT_EQ(attempts + 1U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(2U * (sizeof(payload) - 1U) + 1U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, ft_strcmp("prior", output.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_all(payload, sizeof(payload) - 1U));
    FT_ASSERT_EQ(0, ft_strcmp(payload, output.c_str()));
    return (1);
}

// PLB-M03
FT_TEST(test_parser_memory_empty_source)
{
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    owner.set_data(ft_nullptr, 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_all(output));
    FT_ASSERT(output.empty());
    return (1);
}

// PLB-M04
FT_TEST(test_parser_memory_empty_sink)
{
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    owner.set_storage(&output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_all(ft_nullptr, 0U));
    FT_ASSERT(output.empty());
    return (1);
}

// PLB-M05
FT_TEST(test_parser_memory_detached_sink)
{
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.write_all("test", 4U));
    return (1);
}
