#include "../test_internal.hpp"
#include "../../Modules/CSV/csv.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_csv_copy_live_into_fresh)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("key;value\na;123", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(2U, destination.row_count());
    FT_ASSERT_EQ(';', destination.delimiter());
    FT_ASSERT_EQ(FT_TRUE, destination.has_header());
    const ft_string *original = source.get_field_by_name(1, "value");
    const ft_string *copy = destination.get_field_by_name(1, "value");
    FT_ASSERT(original != ft_nullptr && copy != ft_nullptr);
    FT_ASSERT(original->c_str() != copy->c_str());
    FT_ASSERT_STR_EQ("123", original->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_STR_EQ("123", copy->c_str());
    return (1);
}

FT_TEST(test_csv_copy_destroyed_into_fresh)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("key;value\na;123", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("fresh"));
    const ft_string *field = destination.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("fresh", field->c_str());
    return (1);
}

FT_TEST(test_csv_copy_live_into_destroyed)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("key;value\na;123", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(2U, destination.row_count());
    FT_ASSERT_EQ(';', destination.delimiter());
    FT_ASSERT_EQ(FT_TRUE, destination.has_header());
    const ft_string *original = source.get_field_by_name(1, "value");
    const ft_string *copy = destination.get_field_by_name(1, "value");
    FT_ASSERT(original != ft_nullptr && copy != ft_nullptr);
    FT_ASSERT(original->c_str() != copy->c_str());
    FT_ASSERT_STR_EQ("123", original->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_STR_EQ("123", copy->c_str());
    return (1);
}

FT_TEST(test_csv_copy_destroyed_into_destroyed)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("key;value\na;123", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("fresh"));
    const ft_string *field = destination.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("fresh", field->c_str());
    return (1);
}

FT_TEST(test_csv_copy_live_into_live)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("key;value\na;123", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(2U, destination.row_count());
    FT_ASSERT_EQ(';', destination.delimiter());
    FT_ASSERT_EQ(FT_TRUE, destination.has_header());
    const ft_string *original = source.get_field_by_name(1, "value");
    const ft_string *copy = destination.get_field_by_name(1, "value");
    FT_ASSERT(original != ft_nullptr && copy != ft_nullptr);
    FT_ASSERT(original->c_str() != copy->c_str());
    FT_ASSERT_STR_EQ("123", original->c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_STR_EQ("123", copy->c_str());
    return (1);
}

FT_TEST(test_csv_copy_destroyed_into_live)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("key;value\na;123", ';', FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("fresh"));
    const ft_string *field = destination.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("fresh", field->c_str());
    return (1);
}

FT_TEST(test_csv_copy_transfers_diagnostic)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT(source.get_field(1, 0) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, source.get_error());
    (void)destination.initialize(source);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    const ft_string *field = destination.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("x", field->c_str());
    return (1);
}

FT_TEST(test_csv_move_transfers_diagnostic)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT(source.get_field(1, 0) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, source.get_error());
    (void)destination.move(source);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    const ft_string *field = destination.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("x", field->c_str());
    return (1);
}

FT_TEST(test_csv_rvalue_transfers_diagnostic)
{
    ft_csv_document source;
    ft_csv_document destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    FT_ASSERT(source.get_field(1, 0) == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, source.get_error());
    (void)destination.initialize(static_cast<ft_csv_document &&>(source));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    const ft_string *field = destination.get_field(0, 0);
    FT_ASSERT(field != ft_nullptr);
    FT_ASSERT_STR_EQ("x", field->c_str());
    return (1);
}
