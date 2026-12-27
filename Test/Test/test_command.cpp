#include "../test_internal.hpp"
#include "../../Modules/Command/command.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

struct command_test_context
{
    int64_t value;
    int64_t delta;
    int32_t execute_error;
    int32_t undo_error;
    ft_size_t execute_calls;
    ft_size_t undo_calls;
};

static int32_t command_test_execute(void *context)
{
    command_test_context *test_context;

    if (context == ft_nullptr)
    {
        return (FT_ERR_INVALID_POINTER);
    }
    test_context = static_cast<command_test_context *>(context);
    test_context->execute_calls++;
    if (test_context->execute_error != FT_ERR_SUCCESS)
    {
        return (test_context->execute_error);
    }
    test_context->value = test_context->value + test_context->delta;
    return (FT_ERR_SUCCESS);
}

static int32_t command_test_undo(void *context)
{
    command_test_context *test_context;

    if (context == ft_nullptr)
    {
        return (FT_ERR_INVALID_POINTER);
    }
    test_context = static_cast<command_test_context *>(context);
    test_context->undo_calls++;
    if (test_context->undo_error != FT_ERR_SUCCESS)
    {
        return (test_context->undo_error);
    }
    test_context->value = test_context->value - test_context->delta;
    return (FT_ERR_SUCCESS);
}

static void command_test_reset_context(command_test_context *context, int64_t delta)
{
    context->value = 0;
    context->delta = delta;
    context->execute_error = FT_ERR_SUCCESS;
    context->undo_error = FT_ERR_SUCCESS;
    context->execute_calls = 0;
    context->undo_calls = 0;
    return ;
}

static command_action command_test_make_action(command_test_context *context,
    const char *name)
{
    command_action action;

    action.name = name;
    action.execute = command_test_execute;
    action.undo = command_test_undo;
    action.context = context;
    return (action);
}

static ft_bool command_test_matches(const command_action *entry,
    const command_action &expected)
{
    return (entry != ft_nullptr && entry->name == expected.name
        && entry->execute == expected.execute && entry->undo == expected.undo
        && entry->context == expected.context);
}

FT_TEST(test_command_stack_initialize_sets_empty_state)
{
    command_action undo_entries[2];
    command_action redo_entries[2];
    command_stack stack;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 2,
            redo_entries, 2));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), command_stack_undo_count(&stack));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), command_stack_redo_count(&stack));
    FT_ASSERT_EQ(FT_FALSE, command_stack_can_undo(&stack));
    FT_ASSERT_EQ(FT_FALSE, command_stack_can_redo(&stack));
    return (1);
}

FT_TEST(test_command_stack_execute_pushes_undo_entry)
{
    command_action undo_entries[2];
    command_action redo_entries[2];
    command_stack stack;
    command_test_context context;
    command_action action;

    command_test_reset_context(&context, 5);
    action = command_test_make_action(&context, "add");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 2,
            redo_entries, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &action));
    FT_ASSERT_EQ(static_cast<int64_t>(5), context.value);
    FT_ASSERT_EQ(static_cast<ft_size_t>(1), command_stack_undo_count(&stack));
    FT_ASSERT_EQ(FT_TRUE, command_stack_can_undo(&stack));
    return (1);
}

FT_TEST(test_command_stack_undo_moves_entry_to_redo)
{
    command_action undo_entries[2];
    command_action redo_entries[2];
    command_stack stack;
    command_test_context context;
    command_action action;

    command_test_reset_context(&context, 7);
    action = command_test_make_action(&context, "add");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 2,
            redo_entries, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &action));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    FT_ASSERT_EQ(static_cast<int64_t>(0), context.value);
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), command_stack_undo_count(&stack));
    FT_ASSERT_EQ(static_cast<ft_size_t>(1), command_stack_redo_count(&stack));
    return (1);
}

FT_TEST(test_command_stack_redo_moves_entry_to_undo)
{
    command_action undo_entries[2];
    command_action redo_entries[2];
    command_stack stack;
    command_test_context context;
    command_action action;

    command_test_reset_context(&context, 3);
    action = command_test_make_action(&context, "add");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 2,
            redo_entries, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &action));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_redo(&stack));
    FT_ASSERT_EQ(static_cast<int64_t>(3), context.value);
    FT_ASSERT_EQ(static_cast<ft_size_t>(1), command_stack_undo_count(&stack));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), command_stack_redo_count(&stack));
    return (1);
}

FT_TEST(test_command_stack_execute_clears_redo_history)
{
    command_action undo_entries[3];
    command_action redo_entries[3];
    command_stack stack;
    command_test_context context_one;
    command_test_context context_two;
    command_action action_one;
    command_action action_two;

    command_test_reset_context(&context_one, 1);
    command_test_reset_context(&context_two, 2);
    action_one = command_test_make_action(&context_one, "one");
    action_two = command_test_make_action(&context_two, "two");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 3,
            redo_entries, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &action_one));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    FT_ASSERT_EQ(static_cast<ft_size_t>(1), command_stack_redo_count(&stack));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &action_two));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), command_stack_redo_count(&stack));
    return (1);
}

FT_TEST(test_command_stack_capacity_drops_oldest_undo_entry)
{
    command_action undo_entries[1];
    command_action redo_entries[1];
    command_stack stack;
    command_test_context context_one;
    command_test_context context_two;
    command_action action_one;
    command_action action_two;
    const command_action *peeked_action;

    command_test_reset_context(&context_one, 1);
    command_test_reset_context(&context_two, 2);
    action_one = command_test_make_action(&context_one, "one");
    action_two = command_test_make_action(&context_two, "two");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 1,
            redo_entries, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &action_one));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &action_two));
    FT_ASSERT_EQ(static_cast<ft_size_t>(1), command_stack_undo_count(&stack));
    peeked_action = command_stack_peek_undo(&stack);
    FT_ASSERT(peeked_action != ft_nullptr);
    FT_ASSERT_EQ(action_two.context, peeked_action->context);
    return (1);
}

FT_TEST(test_command_stack_undo_empty_returns_empty)
{
    command_action undo_entries[1];
    command_action redo_entries[1];
    command_stack stack;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 1,
            redo_entries, 1));
    FT_ASSERT_EQ(FT_ERR_EMPTY, command_stack_undo(&stack));
    return (1);
}

FT_TEST(test_command_stack_overflow_keeps_remaining_actions_in_order)
{
    command_action undo_entries[3];
    command_action redo_entries[2];
    command_stack stack;
    command_test_context contexts[4];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 3,
            redo_entries, 2));
    ft_size_t index = 0;
    while (index < 4)
    {
        command_test_reset_context(&contexts[index], 1);
        const command_action action = command_test_make_action(&contexts[index], "add");
        FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &action));
        ++index;
    }
    while (index > 1)
    {
        --index;
        const command_action *action = command_stack_peek_undo(&stack);
        FT_ASSERT(action != ft_nullptr);
        FT_ASSERT_EQ(static_cast<void *>(&contexts[index]),
            action->context);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    }
    FT_ASSERT_EQ(FT_ERR_EMPTY, command_stack_undo(&stack));
    FT_ASSERT_EQ(static_cast<int64_t>(1), contexts[0].value);
    while (index < 3)
    {
        const command_action *action = command_stack_peek_redo(&stack);
        FT_ASSERT(action != ft_nullptr);
        FT_ASSERT_EQ(static_cast<void *>(&contexts[index]),
            action->context);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_redo(&stack));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_EMPTY, command_stack_redo(&stack));
    FT_ASSERT_EQ(static_cast<int64_t>(0), contexts[3].value);
    return (1);
}

FT_TEST(test_command_stack_redo_empty_returns_empty)
{
    command_action undo_entries[1];
    command_action redo_entries[1];
    command_stack stack;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 1,
            redo_entries, 1));
    FT_ASSERT_EQ(FT_ERR_EMPTY, command_stack_redo(&stack));
    return (1);
}

FT_TEST(test_command_stack_execute_failure_is_not_recorded)
{
    command_action undo_entries[1];
    command_action redo_entries[1];
    command_stack stack;
    command_test_context context;
    command_action action;

    command_test_reset_context(&context, 1);
    context.execute_error = FT_ERR_INVALID_OPERATION;
    action = command_test_make_action(&context, "fail");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 1,
            redo_entries, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, command_stack_execute(&stack, &action));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), command_stack_undo_count(&stack));
    FT_ASSERT_EQ(static_cast<int64_t>(0), context.value);
    return (1);
}

// CMD-C02
FT_TEST(test_command_stack_undo_failure_restores_undo_entry)
{
    command_action undo_entries[1];
    command_action redo_entries[1];
    command_stack stack;
    command_test_context context;
    command_action action;

    command_test_reset_context(&context, 4);
    action = command_test_make_action(&context, "fail_undo");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 1,
            redo_entries, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &action));
    context.undo_error = FT_ERR_INVALID_OPERATION;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, command_stack_undo(&stack));
    FT_ASSERT_EQ(static_cast<ft_size_t>(1), command_stack_undo_count(&stack));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), command_stack_redo_count(&stack));
    FT_ASSERT_EQ(4, context.value);
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), action));
    FT_ASSERT(command_stack_peek_redo(&stack) == ft_nullptr);
    return (1);
}

FT_TEST(test_command_stack_initialize_rejects_null_storage_with_capacity)
{
    command_action redo_entries[1];
    command_stack stack;

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, command_stack_initialize(&stack,
            ft_nullptr, 1, redo_entries, 1));
    return (1);
}

FT_TEST(test_command_stack_execute_rejects_missing_callbacks)
{
    command_action undo_entries[1];
    command_action redo_entries[1];
    command_stack stack;
    command_action action;

    action.name = "invalid";
    action.execute = ft_nullptr;
    action.undo = ft_nullptr;
    action.context = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 1,
            redo_entries, 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, command_stack_execute(&stack, &action));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), command_stack_undo_count(&stack));
    return (1);
}

// CMD-C04
FT_TEST(test_command_stack_execute_reports_full_when_no_undo_capacity)
{
    command_action redo_entries[1];
    command_stack stack;
    command_test_context context;
    command_action action;

    command_test_reset_context(&context, 6);
    action = command_test_make_action(&context, "add");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, ft_nullptr, 0,
            redo_entries, 1));
    FT_ASSERT_EQ(FT_ERR_FULL, command_stack_execute(&stack, &action));
    FT_ASSERT_EQ(0U, context.execute_calls);
    FT_ASSERT_EQ(0, context.value);
    FT_ASSERT_EQ(0U, command_stack_redo_count(&stack));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), command_stack_undo_count(&stack));
    return (1);
}

// CMD-C03
FT_TEST(test_command_stack_redo_failure_restores_redo_entry)
{
    command_action undo_entries[1];
    command_action redo_entries[1];
    command_stack stack;
    command_test_context context;
    command_action action;

    command_test_reset_context(&context, 4);
    action = command_test_make_action(&context, "fail_redo");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo_entries, 1,
            redo_entries, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &action));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    context.execute_error = FT_ERR_INVALID_OPERATION;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, command_stack_redo(&stack));
    FT_ASSERT_EQ(static_cast<ft_size_t>(0), command_stack_undo_count(&stack));
    FT_ASSERT_EQ(static_cast<ft_size_t>(1), command_stack_redo_count(&stack));
    FT_ASSERT_EQ(0, context.value);
    FT_ASSERT(command_test_matches(command_stack_peek_redo(&stack), action));
    FT_ASSERT(command_stack_peek_undo(&stack) == ft_nullptr);
    return (1);
}

// CMD-01
FT_TEST(test_command_stack_initialize_null_stack)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    undo[0] = original;
    redo[0] = original;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, command_stack_initialize(ft_nullptr, undo, 2U, redo, 2U));
    FT_ASSERT(command_test_matches(undo, original));
    FT_ASSERT(command_test_matches(redo, original));
    return (1);
}

// CMD-03
FT_TEST(test_command_stack_invalid_rebind_keeps_both_histories)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    command_action replacement[1] = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, command_stack_initialize(&stack, replacement, 1U, ft_nullptr, 1U));
    FT_ASSERT(stack.undo_entries == undo);
    FT_ASSERT(stack.redo_entries == redo);
    FT_ASSERT_EQ(2U, stack.undo_capacity);
    FT_ASSERT_EQ(2U, stack.redo_capacity);
    FT_ASSERT_EQ(1U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(1U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), original));
    FT_ASSERT(command_test_matches(command_stack_peek_redo(&stack), next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_redo(&stack));
    FT_ASSERT_EQ(7, second.value);
    return (1);
}

// CMD-04
FT_TEST(test_command_stack_clear_null)
{
    command_stack_clear(ft_nullptr);
    return (1);
}

// CMD-05a
FT_TEST(test_command_stack_can_undo_null)
{
    FT_ASSERT_EQ(FT_FALSE, command_stack_can_undo(ft_nullptr));
    return (1);
}

// CMD-05b
FT_TEST(test_command_stack_can_redo_null)
{
    FT_ASSERT_EQ(FT_FALSE, command_stack_can_redo(ft_nullptr));
    return (1);
}

// CMD-05c
FT_TEST(test_command_stack_undo_count_null)
{
    FT_ASSERT_EQ(0U, command_stack_undo_count(ft_nullptr));
    return (1);
}

// CMD-05d
FT_TEST(test_command_stack_redo_count_null)
{
    FT_ASSERT_EQ(0U, command_stack_redo_count(ft_nullptr));
    return (1);
}

// CMD-05e
FT_TEST(test_command_stack_peek_undo_null)
{
    FT_ASSERT(command_stack_peek_undo(ft_nullptr) == ft_nullptr);
    return (1);
}

// CMD-05f
FT_TEST(test_command_stack_peek_redo_null)
{
    FT_ASSERT(command_stack_peek_redo(ft_nullptr) == ft_nullptr);
    return (1);
}

// CMD-S01
FT_TEST(test_command_stack_null_stack_execute)
{
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, command_stack_execute(ft_nullptr, &original));
    FT_ASSERT_EQ(0U, first.execute_calls);
    FT_ASSERT_EQ(0, first.value);
    return (1);
}

// CMD-S02
FT_TEST(test_command_stack_null_stack_undo)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, command_stack_undo(ft_nullptr));
    return (1);
}

// CMD-S03
FT_TEST(test_command_stack_null_stack_redo)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, command_stack_redo(ft_nullptr));
    return (1);
}

// CMD-ST-01
FT_TEST(test_command_stack_rebind_replaces_arrays)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    command_action replacement[2] = {};
    command_action future[2] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, replacement, 2U, future, 2U));
    FT_ASSERT_EQ(0U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(0U, command_stack_redo_count(&stack));
    FT_ASSERT(command_stack_peek_undo(&stack) == ft_nullptr);
    FT_ASSERT(command_stack_peek_redo(&stack) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT(command_test_matches(replacement, next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    FT_ASSERT(command_test_matches(future, original));
    FT_ASSERT(command_test_matches(undo, original));
    FT_ASSERT(command_test_matches(redo, next));
    return (1);
}

// CMD-ST-03
FT_TEST(test_command_stack_null_storage_zero_capacities)
{
    command_stack stack = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, ft_nullptr, 0U, ft_nullptr, 0U));
    FT_ASSERT_EQ(0U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(0U, command_stack_redo_count(&stack));
    FT_ASSERT(command_stack_peek_undo(&stack) == ft_nullptr);
    FT_ASSERT(command_stack_peek_redo(&stack) == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, command_stack_can_undo(&stack));
    FT_ASSERT_EQ(FT_FALSE, command_stack_can_redo(&stack));
    return (1);
}

// CMD-ST-04
FT_TEST(test_command_stack_initialize_undo_only)
{
    command_stack stack = {};
    command_action undo[1] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 1U, ft_nullptr, 0U));
    FT_ASSERT_EQ(0U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(0U, command_stack_redo_count(&stack));
    FT_ASSERT(command_stack_peek_undo(&stack) == ft_nullptr);
    FT_ASSERT(command_stack_peek_redo(&stack) == ft_nullptr);
    FT_ASSERT(stack.undo_entries == undo);
    FT_ASSERT(stack.redo_entries == ft_nullptr);
    FT_ASSERT_EQ(1U, stack.undo_capacity);
    FT_ASSERT_EQ(0U, stack.redo_capacity);
    return (1);
}

// CMD-ST-05
FT_TEST(test_command_stack_same_storage)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    command_action entries[3] = {original, next, original};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, command_stack_initialize(&stack, entries, 2U, entries, 2U));
    FT_ASSERT(stack.undo_entries == undo);
    FT_ASSERT(stack.redo_entries == redo);
    FT_ASSERT_EQ(2U, stack.undo_capacity);
    FT_ASSERT_EQ(2U, stack.redo_capacity);
    FT_ASSERT_EQ(1U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(1U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), original));
    FT_ASSERT(command_test_matches(command_stack_peek_redo(&stack), next));
    FT_ASSERT(command_test_matches(entries, original));
    FT_ASSERT(command_test_matches(entries + 1U, next));
    FT_ASSERT(command_test_matches(entries + 2U, original));
    return (1);
}

// CMD-ST-06
FT_TEST(test_command_stack_overlapping_ranges)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    command_action entries[3] = {original, next, original};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, command_stack_initialize(&stack, entries, 2U, entries + 1U, 2U));
    FT_ASSERT(stack.undo_entries == undo);
    FT_ASSERT(stack.redo_entries == redo);
    FT_ASSERT_EQ(2U, stack.undo_capacity);
    FT_ASSERT_EQ(2U, stack.redo_capacity);
    FT_ASSERT_EQ(1U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(1U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), original));
    FT_ASSERT(command_test_matches(command_stack_peek_redo(&stack), next));
    FT_ASSERT(command_test_matches(entries, original));
    FT_ASSERT(command_test_matches(entries + 1U, next));
    FT_ASSERT(command_test_matches(entries + 2U, original));
    return (1);
}

// CMD-ST-07
FT_TEST(test_command_stack_adjacent_ranges)
{
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    command_action entries[4] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, entries, 2U, entries + 2U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    FT_ASSERT_EQ(1U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(1U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), original));
    FT_ASSERT(command_test_matches(command_stack_peek_redo(&stack), next));
    FT_ASSERT(command_stack_peek_redo(&stack) == entries + 2U);
    return (1);
}

// CMD-ST-08
FT_TEST(test_command_stack_clear_both_then_reuse)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    command_stack_clear(&stack);
    FT_ASSERT_EQ(0U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(0U, command_stack_redo_count(&stack));
    FT_ASSERT(command_stack_peek_undo(&stack) == ft_nullptr);
    FT_ASSERT(command_stack_peek_redo(&stack) == ft_nullptr);
    FT_ASSERT(stack.undo_entries == undo);
    FT_ASSERT(stack.redo_entries == redo);
    FT_ASSERT_EQ(2U, stack.undo_capacity);
    FT_ASSERT_EQ(2U, stack.redo_capacity);
    FT_ASSERT_EQ(1U, first.execute_calls);
    FT_ASSERT_EQ(0U, first.undo_calls);
    FT_ASSERT_EQ(1U, second.execute_calls);
    FT_ASSERT_EQ(1U, second.undo_calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), next));
    return (1);
}

// CMD-ST-09
FT_TEST(test_command_stack_clear_empty_retains_storage)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    command_stack_clear(&stack);
    FT_ASSERT_EQ(0U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(0U, command_stack_redo_count(&stack));
    FT_ASSERT(command_stack_peek_undo(&stack) == ft_nullptr);
    FT_ASSERT(command_stack_peek_redo(&stack) == ft_nullptr);
    FT_ASSERT(stack.undo_entries == undo);
    FT_ASSERT(stack.redo_entries == redo);
    FT_ASSERT_EQ(2U, stack.undo_capacity);
    FT_ASSERT_EQ(2U, stack.redo_capacity);
    return (1);
}

// CMD-ST-10
FT_TEST(test_command_stack_execute_borrowed_oldest_at_capacity)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &undo[0]));
    FT_ASSERT_EQ(2U, first.execute_calls);
    FT_ASSERT_EQ(1U, second.execute_calls);
    FT_ASSERT_EQ(2U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(0U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), original));
    FT_ASSERT(command_test_matches(undo, next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    FT_ASSERT_EQ(3, first.value);
    FT_ASSERT_EQ(7, second.value);
    return (1);
}

// CMD-ST-11
FT_TEST(test_command_stack_execute_borrowed_redo)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, command_stack_peek_redo(&stack)));
    FT_ASSERT_EQ(2U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(0U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), next));
    FT_ASSERT_EQ(2U, second.execute_calls);
    FT_ASSERT_EQ(7, second.value);
    return (1);
}

// CMD-O01
FT_TEST(test_command_stack_execute_rejects_null_action_without_mutation)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, command_stack_execute(&stack, ft_nullptr));
    FT_ASSERT_EQ(1U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(1U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), original));
    FT_ASSERT(command_test_matches(command_stack_peek_redo(&stack), next));
    FT_ASSERT_EQ(1U, first.execute_calls);
    FT_ASSERT_EQ(0U, first.undo_calls);
    FT_ASSERT_EQ(3, first.value);
    FT_ASSERT_EQ(0, second.value);
    return (1);
}

// CMD-O02
FT_TEST(test_command_stack_execute_rejects_missing_execute_callback)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    command_action invalid = original;
    invalid.execute = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, command_stack_execute(&stack, &invalid));
    FT_ASSERT_EQ(1U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(1U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), original));
    FT_ASSERT(command_test_matches(command_stack_peek_redo(&stack), next));
    FT_ASSERT_EQ(1U, first.execute_calls);
    FT_ASSERT_EQ(0U, first.undo_calls);
    FT_ASSERT_EQ(3, first.value);
    FT_ASSERT_EQ(0, second.value);
    return (1);
}

// CMD-O03
FT_TEST(test_command_stack_execute_rejects_missing_undo_callback)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    command_action invalid = original;
    invalid.undo = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, command_stack_execute(&stack, &invalid));
    FT_ASSERT_EQ(1U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(1U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), original));
    FT_ASSERT(command_test_matches(command_stack_peek_redo(&stack), next));
    FT_ASSERT_EQ(1U, first.execute_calls);
    FT_ASSERT_EQ(0U, first.undo_calls);
    FT_ASSERT_EQ(3, first.value);
    FT_ASSERT_EQ(0, second.value);
    return (1);
}

// CMD-C01
FT_TEST(test_command_stack_execute_failure_preserves_redo_history)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    command_test_context second;
    command_test_reset_context(&second, 7);
    command_action next = command_test_make_action(&second, "second");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    second.execute_error = FT_ERR_INVALID_OPERATION;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, command_stack_execute(&stack, &next));
    FT_ASSERT_EQ(0U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(1U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_redo(&stack), original));
    FT_ASSERT_EQ(1U, second.execute_calls);
    FT_ASSERT_EQ(0, second.value);
    return (1);
}

// CMD-C05
FT_TEST(test_command_stack_undo_with_no_redo_capacity_preserves_undo_entry)
{
    command_stack stack = {};
    command_action undo[1] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 1U, ft_nullptr, 0U));
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_FULL, command_stack_undo(&stack));
    FT_ASSERT_EQ(0U, first.undo_calls);
    FT_ASSERT_EQ(3, first.value);
    FT_ASSERT_EQ(1U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(0U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_undo(&stack), original));
    return (1);
}

// CMD-C06
FT_TEST(test_command_stack_can_redo_preserves_top)
{
    command_action undo[2] = {};
    command_action redo[2] = {};
    command_stack stack = {};
    command_test_context first;
    command_test_reset_context(&first, 3);
    command_action original = command_test_make_action(&first, "first");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_initialize(&stack, undo, 2U, redo, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_execute(&stack, &original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, command_stack_undo(&stack));
    FT_ASSERT_EQ(FT_TRUE, command_stack_can_redo(&stack));
    FT_ASSERT_EQ(0U, command_stack_undo_count(&stack));
    FT_ASSERT_EQ(1U, command_stack_redo_count(&stack));
    FT_ASSERT(command_test_matches(command_stack_peek_redo(&stack), original));
    return (1);
}
