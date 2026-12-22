#include "../test_internal.hpp"
#include "../../Modules/CSV/csv.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_csv_rvalue_fresh_transition)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(static_cast<ft_csv_document &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(';', destination.delimiter());
    FT_ASSERT_EQ(FT_TRUE, destination.has_header());
    const ft_string *field = destination.get_field_by_name(1, "b");
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("new", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("again"));
    return (1);
}

FT_TEST(test_csv_rvalue_live_transition)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(static_cast<ft_csv_document &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(';', destination.delimiter());
    FT_ASSERT_EQ(FT_TRUE, destination.has_header());
    const ft_string *field = destination.get_field_by_name(1, "b");
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("new", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("again"));
    return (1);
}

FT_TEST(test_csv_rvalue_destroyed_transition)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(static_cast<ft_csv_document &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(';', destination.delimiter());
    FT_ASSERT_EQ(FT_TRUE, destination.has_header());
    const ft_string *field = destination.get_field_by_name(1, "b");
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("new", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("again"));
    return (1);
}

FT_TEST(test_csv_rvalue_destroyed_source_transition)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(static_cast<ft_csv_document &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("again"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("again"));
    return (1);
}

FT_TEST(test_csv_self_rvalue_destroyed)
{
    ft_csv_document source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("original"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(static_cast<ft_csv_document &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_csv_self_rvalue_live)
{
    ft_csv_document source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("original"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(static_cast<ft_csv_document &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    const ft_string *field = source.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("original", field->c_str());
    return (1);
}

FT_TEST(test_csv_move_fresh_transition)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(';', destination.delimiter());
    FT_ASSERT_EQ(FT_TRUE, destination.has_header());
    const ft_string *field = destination.get_field_by_name(1, "b");
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("new", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("again"));
    return (1);
}

FT_TEST(test_csv_move_live_transition)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(';', destination.delimiter());
    FT_ASSERT_EQ(FT_TRUE, destination.has_header());
    const ft_string *field = destination.get_field_by_name(1, "b");
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("new", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("again"));
    return (1);
}

FT_TEST(test_csv_move_destroyed_transition)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(';', destination.delimiter());
    FT_ASSERT_EQ(FT_TRUE, destination.has_header());
    const ft_string *field = destination.get_field_by_name(1, "b");
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("new", field->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("again"));
    return (1);
}

FT_TEST(test_csv_move_destroyed_source_transition)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("a;b\n1;new", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("again"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("again"));
    return (1);
}

FT_TEST(test_csv_self_move_destroyed)
{
    ft_csv_document source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("original"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_csv_self_move_live)
{
    ft_csv_document source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("original"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    const ft_string *field = source.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("original", field->c_str());
    return (1);
}

FT_TEST(test_csv_self_copy_destroyed)
{
    ft_csv_document source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("original"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_csv_self_copy_live)
{
    ft_csv_document source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("original"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    const ft_string *field = source.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("original", field->c_str());
    return (1);
}
