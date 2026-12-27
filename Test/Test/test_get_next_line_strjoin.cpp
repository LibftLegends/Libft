#include "../test_internal.hpp"
#include "../../Modules/GetNextLine/get_next_line.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "test_cma_failure_injection.hpp"

static char *duplicate_literal(const char *literal)
{
    char *duplicate;
    ft_size_t index;

    duplicate = static_cast<char *>(cma_malloc(ft_strlen_size_t(literal) + 1));
    if (!duplicate)
        return (ft_nullptr);
    index = 0;
    while (literal[index] != '\0')
    {
        duplicate[index] = literal[index];
        index++;
    }
    duplicate[index] = '\0';
    return (duplicate);
}

static ft_bool join_live(const test_cma_failure_controller &control, const char *address)
{
    ft_size_t index = 0;
    while (index < control.allocation_slots)
    {
        if (control.allocations[index].memory_pointer == address)
            return (FT_TRUE);
        ++index;
    }
    return (FT_FALSE);
}

static int32_t check_join_ownership(ft_bool reject)
{
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    char *first = duplicate_literal("Hello");
    char *second = duplicate_literal(" world");
    int32_t armed = FT_ERR_SUCCESS;
    if (reject)
        armed = test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE);
    char *joined = ft_strjoin_gnl(first, second);
    const ft_bool retained = join_live(control, first);
    const ft_bool second_valid = join_live(control, second) && ft_strcmp(second, " world") == 0;
    ft_bool correct;
    if (reject)
        correct = joined == ft_nullptr && retained && ft_strcmp(first, "Hello") == 0;
    else
        correct = joined != first && joined != second && join_live(control, joined)
            && ft_strcmp(joined, "Hello world") == 0;
    const auto live = control.allocation_slots;
    if (retained)
        cma_free(first);
    if (join_live(control, second))
        cma_free(second);
    if (join_live(control, joined))
        cma_free(joined);
    const auto remaining = control.allocation_slots;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(3U, control.allocation_attempts);
    FT_ASSERT_EQ(reject, retained);
    FT_ASSERT_EQ(FT_TRUE, second_valid);
    FT_ASSERT_EQ(FT_TRUE, correct);
    FT_ASSERT_EQ(2U, live);
    FT_ASSERT_EQ(0U, remaining);
    if (reject)
        FT_ASSERT_EQ(12U, control.denied_size);
    return (1);
}

FT_TEST(test_ft_strjoin_gnl_concatenates_inputs)
{
    return (check_join_ownership(FT_FALSE));
}

// GNL-CA-STR-P01
FT_TEST(test_get_next_line_join_failure_retains_inputs)
{
    return (check_join_ownership(FT_TRUE));
}

FT_TEST(test_ft_strjoin_gnl_accepts_null_first)
{
    char *second;
    char *joined;

    second = duplicate_literal("line");
    if (!second)
        return (0);
    joined = ft_strjoin_gnl(ft_nullptr, second);
    cma_free(second);
    if (!joined)
        return (0);
    FT_ASSERT_EQ(0, ft_strcmp(joined, "line"));
    cma_free(joined);
    return (1);
}

FT_TEST(test_ft_strjoin_gnl_null_inputs_fail)
{
    char *joined;

    joined = ft_strjoin_gnl(ft_nullptr, ft_nullptr);
    FT_ASSERT_EQ(ft_nullptr, joined);
    return (1);
}

FT_TEST(test_ft_strjoin_gnl_second_null_copies_first)
{
    char *first;
    char *joined;

    first = duplicate_literal("partial");
    if (!first)
        return (0);
    joined = ft_strjoin_gnl(first, ft_nullptr);
    if (!joined)
        return (0);
    FT_ASSERT_EQ(0, ft_strcmp(joined, "partial"));
    cma_free(joined);
    return (1);
}
