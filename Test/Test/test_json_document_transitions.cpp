#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/JSon/document.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/Template/move.hpp"

namespace
{
struct tree_tracker
{
    test_cma_failure_controller control{};

    int32_t begin()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    ~tree_tracker()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
    }
};
}

// JDL-01
FT_TEST(test_json_doc_initialize_u)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT(!doc.get_groups());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string("{\"g\":{\"a\":\"value\"}}"));
    FT_ASSERT_STR_EQ("value", doc.get_value_by_pointer("/g/a"));
    return (1);
}

// JDL-02
FT_TEST(test_json_doc_initialize_d)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT(!doc.get_groups());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string("{\"g\":{\"a\":\"value\"}}"));
    FT_ASSERT_STR_EQ("value", doc.get_value_by_pointer("/g/a"));
    return (1);
}

// JDL-03
FT_TEST(test_json_doc_destroy_u)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    return (1);
}

// JDL-04
FT_TEST(test_json_doc_destroy_d)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_DESTROYED);
    return (1);
}

// JDL-05
FT_TEST(test_json_doc_destroy_guard)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_DESTROYED && !doc._groups && !doc._mutex);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)doc.get_groups();
        return ;
    }));
    return (1);
}

// JDL-06
FT_TEST(test_json_doc_destroy_synchronized)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_DESTROYED && !doc._groups && !doc._mutex);
    return (1);
}

// JDL-07
FT_TEST(test_json_doc_copy_into_u)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(doc));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(doc._mutex == original && target._mutex && target._mutex != original);
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    FT_ASSERT(target.get_groups() != doc_group && target.get_groups()->items != doc_item);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-08
FT_TEST(test_json_doc_copy_into_d)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(doc));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(doc._mutex == original && target._mutex && target._mutex != original);
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    FT_ASSERT(target.get_groups() != doc_group && target.get_groups()->items != doc_item);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-13
FT_TEST(test_json_doc_rvalue_into_u)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(doc)));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(doc._mutex == original && target._mutex && target._mutex != original);
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    FT_ASSERT(target.get_groups() == doc_group && target.get_groups()->items == doc_item);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_INITIALISED && !doc.get_groups());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-14
FT_TEST(test_json_doc_rvalue_into_i)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    auto *target_group = target.create_group("g");
    FT_ASSERT(target_group);
    target.append_group(target_group);
    auto *target_item = target.create_item("a", "value");
    FT_ASSERT(target_item);
    target.add_item(target_group, target_item);
    FT_ASSERT(target.get_value_by_pointer("/g/a") == target_item->value);
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(doc)));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(doc._mutex == original && target._mutex && target._mutex != original);
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    FT_ASSERT(target.get_groups() == doc_group && target.get_groups()->items == doc_item);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_INITIALISED && !doc.get_groups());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-16
FT_TEST(test_json_doc_move_into_u)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(doc));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(doc._mutex == original && target._mutex && target._mutex != original);
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    FT_ASSERT(target.get_groups() == doc_group && target.get_groups()->items == doc_item);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_INITIALISED && !doc.get_groups());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-17
FT_TEST(test_json_doc_move_into_i)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    auto *target_group = target.create_group("g");
    FT_ASSERT(target_group);
    target.append_group(target_group);
    auto *target_item = target.create_item("a", "value");
    FT_ASSERT(target_item);
    target.add_item(target_group, target_item);
    FT_ASSERT(target.get_value_by_pointer("/g/a") == target_item->value);
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(doc));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(doc._mutex == original && target._mutex && target._mutex != original);
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    FT_ASSERT(target.get_groups() == doc_group && target.get_groups()->items == doc_item);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_INITIALISED && !doc.get_groups());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-87
FT_TEST(test_json_doc_rvalue_into_d)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(doc)));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(doc._mutex == original && target._mutex && target._mutex != original);
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    FT_ASSERT(target.get_groups() == doc_group && target.get_groups()->items == doc_item);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_INITIALISED && !doc.get_groups());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-88
FT_TEST(test_json_doc_move_into_d)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(doc));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(doc._mutex == original && target._mutex && target._mutex != original);
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    FT_ASSERT(target.get_groups() == doc_group && target.get_groups()->items == doc_item);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_INITIALISED && !doc.get_groups());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-11
FT_TEST(test_json_doc_copy_from_destroyed)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    json_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(doc));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._groups);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_DESTROYED && !doc._groups && !doc._mutex);
    return (1);
}

// JDL-18
FT_TEST(test_json_doc_self_copy)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize(doc));
    FT_ASSERT(original && doc._mutex == original);
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    return (1);
}

// JDL-15
FT_TEST(test_json_doc_rvalue_from_destroyed)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    json_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(doc)));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._groups);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_DESTROYED && !doc._groups && !doc._mutex);
    return (1);
}

// JDL-19
FT_TEST(test_json_doc_self_rvalue)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize(ft_move(doc)));
    FT_ASSERT(original && doc._mutex == original);
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    return (1);
}

// JDL-90
FT_TEST(test_json_doc_move_from_destroyed)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    json_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(doc));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._groups);
    FT_ASSERT(doc._initialised_state == FT_CLASS_STATE_DESTROYED && !doc._groups && !doc._mutex);
    return (1);
}

// JDL-20
FT_TEST(test_json_doc_self_move)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.move(doc));
    FT_ASSERT(original && doc._mutex == original);
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    return (1);
}

// JDL-21
FT_TEST(test_json_doc_destructor_u)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    {
        json_document doc;
    }
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-22
FT_TEST(test_json_doc_destructor_d)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    {
        json_document doc;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
        auto *doc_group = doc.create_group("g");
        FT_ASSERT(doc_group);
        doc.append_group(doc_group);
        auto *doc_item = doc.create_item("a", "value");
        FT_ASSERT(doc_item);
        doc.add_item(doc_group, doc_item);
        FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    }
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-23
FT_TEST(test_json_doc_destructor_i)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    {
        json_document doc;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
        auto *doc_group = doc.create_group("g");
        FT_ASSERT(doc_group);
        doc.append_group(doc_group);
        auto *doc_item = doc.create_item("a", "value");
        FT_ASSERT(doc_item);
        doc.add_item(doc_group, doc_item);
        FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
        FT_ASSERT(f.control.allocation_slots > 0U);
    }
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JDL-26
FT_TEST(test_json_doc_destroyed_status)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    const auto expected = doc._error_code;
    FT_ASSERT_EQ(expected, doc.get_error());
    return (1);
}

// JDL-27
FT_TEST(test_json_doc_destroyed_message)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    const auto expected = doc._error_code;
    FT_ASSERT_STR_EQ(ft_strerror(expected), doc.get_error_str());
    return (1);
}

// JLC-01
FT_TEST(test_json_doc_deny_mutex_outer)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, 1U));
    const auto result = doc.enable_thread_safety();
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!doc._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    return (1);
}

// JLC-02
FT_TEST(test_json_doc_deny_mutex_native)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = doc.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    FT_ASSERT(!doc._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(f.control));
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    return (1);
}

// JLC-03
FT_TEST(test_json_doc_enable_twice)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    auto *original = doc._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    FT_ASSERT(original && doc._mutex == original);
    return (1);
}

// JLC-04
FT_TEST(test_json_doc_disable_inactive)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.disable_thread_safety());
    FT_ASSERT(!f.control.allocation_attempts && !doc._mutex);
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    return (1);
}

// JLC-05
FT_TEST(test_json_doc_copy_source_lock)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    auto *original = doc._mutex;
    const auto before = f.control.allocation_slots;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.initialize(doc);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._groups && !target._mutex);
    FT_ASSERT(original && doc._mutex == original);
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    FT_ASSERT_EQ(before, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(doc));
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    return (1);
}

// JLC-06
FT_TEST(test_json_doc_rvalue_source_lock)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    auto *original = doc._mutex;
    const auto before = f.control.allocation_slots;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.initialize(ft_move(doc));
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._groups && !target._mutex);
    FT_ASSERT(original && doc._mutex == original);
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    FT_ASSERT_EQ(before, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(doc)));
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    return (1);
}

// JLC-07
FT_TEST(test_json_doc_move_source_lock)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    auto *original = doc._mutex;
    const auto before = f.control.allocation_slots;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.move(doc);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._groups && !target._mutex);
    FT_ASSERT(original && doc._mutex == original);
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    FT_ASSERT_EQ(before, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(doc));
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    return (1);
}

// JLC-08
FT_TEST(test_json_doc_copy_native_failure)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    auto *original = doc._mutex;
    const auto before = f.control.allocation_slots;
    json_document::fail_native_mutex_for_test = &target;
    const auto result = target.initialize(doc);
    const ft_bool reached = !json_document::fail_native_mutex_for_test
        && !pt_recursive_mutex_fail_native_allocation_for_test;
    json_document::fail_native_mutex_for_test = ft_nullptr;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(reached);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._groups && !target._mutex);
    FT_ASSERT(original && doc._mutex == original);
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    FT_ASSERT_EQ(before, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(doc));
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    return (1);
}

// JLC-09
FT_TEST(test_json_doc_rvalue_native_failure)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    auto *original = doc._mutex;
    const auto before = f.control.allocation_slots;
    json_document::fail_native_mutex_for_test = &target;
    const auto result = target.initialize(ft_move(doc));
    const ft_bool reached = !json_document::fail_native_mutex_for_test
        && !pt_recursive_mutex_fail_native_allocation_for_test;
    json_document::fail_native_mutex_for_test = ft_nullptr;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(reached);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._groups && !target._mutex);
    FT_ASSERT(original && doc._mutex == original);
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    FT_ASSERT_EQ(before, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(doc)));
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    return (1);
}

// JLC-10
FT_TEST(test_json_doc_move_native_failure)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.enable_thread_safety());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    auto *original = doc._mutex;
    const auto before = f.control.allocation_slots;
    json_document::fail_native_mutex_for_test = &target;
    const auto result = target.move(doc);
    const ft_bool reached = !json_document::fail_native_mutex_for_test
        && !pt_recursive_mutex_fail_native_allocation_for_test;
    json_document::fail_native_mutex_for_test = ft_nullptr;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(reached);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._groups && !target._mutex);
    FT_ASSERT(original && doc._mutex == original);
    FT_ASSERT(doc.get_groups() == doc_group && doc_group->items == doc_item);
    FT_ASSERT_STR_EQ("value", doc_item->value);
    FT_ASSERT_EQ(before, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(doc));
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    return (1);
}

// JOWN-01
FT_TEST(test_json_doc_detached_tree)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *group = doc.create_group("detached");
    FT_ASSERT(group);
    auto *item = doc.create_item("field", "text");
    FT_ASSERT(item);
    doc.add_item(group, item);
    FT_ASSERT(!doc.get_groups() && group->items == item);
    FT_ASSERT_STR_EQ("text", item->value);
    json_free_groups(group);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JOWN-04
FT_TEST(test_json_doc_copy_outlives_source)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    json_document target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(doc));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.destroy());
    FT_ASSERT_STR_EQ("value", target.get_value_by_pointer("/g/a"));
    FT_ASSERT_STR_EQ("g", target.get_groups()->name);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// JOWN-07a
FT_TEST(test_json_doc_borrow_find_group)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    FT_ASSERT(doc.find_group("g") == doc_group);
    return (1);
}

// JOWN-07b
FT_TEST(test_json_doc_borrow_find_item)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    FT_ASSERT(doc.find_item(doc_group, "a") == doc_item);
    return (1);
}

// JOWN-07c
FT_TEST(test_json_doc_borrow_get_groups)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    FT_ASSERT(doc.get_groups() == doc_group);
    return (1);
}

// JOWN-08
FT_TEST(test_json_doc_remove_selected_item)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    auto *other = doc.create_item("other", "kept");
    FT_ASSERT(other);
    doc.add_item(doc_group, other);
    doc.remove_item(doc_group, "a");
    FT_ASSERT(doc.get_groups() == doc_group);
    FT_ASSERT(!doc.find_item(doc_group, "a"));
    FT_ASSERT(doc.find_item(doc_group, "other") == other);
    FT_ASSERT_STR_EQ("kept", other->value);
    return (1);
}

// JOWN-09
FT_TEST(test_json_doc_remove_selected_group)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    auto *other = doc.create_group("other");
    FT_ASSERT(other);
    doc.append_group(other);
    auto *item = doc.create_item("b", "kept");
    FT_ASSERT(item);
    doc.add_item(other, item);
    doc.remove_group("g");
    FT_ASSERT(!doc.find_group("g"));
    FT_ASSERT(doc.get_groups() == other && other->items == item);
    FT_ASSERT_STR_EQ("kept", doc.get_value_by_pointer("/other/b"));
    return (1);
}

// JOWN-10
FT_TEST(test_json_doc_clear_and_rebuild)
{
    tree_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    doc.clear();
    FT_ASSERT(!doc.get_groups());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    auto *group = doc.create_group("new");
    FT_ASSERT(group);
    doc.append_group(group);
    FT_ASSERT(doc.find_group("new") == group);
    FT_ASSERT(!doc.find_group("g"));
    return (1);
}

// JOWN-11
FT_TEST(test_json_doc_borrow_after_update)
{
    json_document doc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    auto *doc_group = doc.create_group("g");
    FT_ASSERT(doc_group);
    doc.append_group(doc_group);
    auto *doc_item = doc.create_item("a", "value");
    FT_ASSERT(doc_item);
    doc.add_item(doc_group, doc_item);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == doc_item->value);
    doc.update_item(doc_group, "a", "new text");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.get_error());
    auto *current = doc.find_item_by_pointer("/g/a");
    FT_ASSERT(current);
    FT_ASSERT(doc.get_value_by_pointer("/g/a") == current->value);
    FT_ASSERT_STR_EQ("new text", current->value);
    return (1);
}
