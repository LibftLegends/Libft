#include "test_config_fixture.hpp"
#include "../../Modules/Advanced/advanced.hpp"
#include <functional>

static config_data *config_merge_input(const char *text)
{
    config_test_file file;

    if (!file.create(text))
        return (ft_nullptr);
    return (config_parse(file.path));
}

// CFM-O01
FT_TEST(test_config_merge_both_null)
{
    config_probe probe;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, config_merge(ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(0U, probe.memory.allocation_attempts);
    return (1);
}

static int32_t config_test_copy(ft_bool base, ft_bool other)
{
    config_data *source = config_merge_input("[s]\nk=old\nb=2\n");
    config_data *left = ft_nullptr;
    config_data *right = ft_nullptr;

    FT_ASSERT(source && source->entry_count == 2U);
    if (base)
        left = source;
    if (other)
        right = source;
    config_data *result = config_merge(left, right);
    FT_ASSERT(result && result->entry_count == 2U);
    FT_ASSERT(result->mutex != source->mutex && result->entries != source->entries);
    FT_ASSERT(!source->mutex->_lock.load());
    FT_ASSERT(config_test_row(source, 0U, "s", "k", "old"));
    FT_ASSERT(config_test_row(source, 1U, "s", "b", "2"));
    ft_size_t index = 0U;
    while (index < 2U)
    {
        FT_ASSERT(result->entries[index].key != source->entries[index].key);
        FT_ASSERT(result->entries[index].value != source->entries[index].value);
        FT_ASSERT(result->entries[index].section != source->entries[index].section);
        FT_ASSERT(result->entries[index].mutex != source->entries[index].mutex);
        index++;
    }
    config_data_free(source);
    FT_ASSERT(config_test_row(result, 0U, "s", "k", "old"));
    FT_ASSERT(config_test_row(result, 1U, "s", "b", "2"));
    config_data_free(result);
    return (1);
}

// CFM-O02
FT_TEST(test_config_merge_base_only)
{
    return (config_test_copy(FT_TRUE, FT_FALSE));
}

// CFM-O03
FT_TEST(test_config_merge_override_only)
{
    return (config_test_copy(FT_FALSE, FT_TRUE));
}

// CFM-O04
FT_TEST(test_config_merge_same_owner)
{
    return (config_test_copy(FT_TRUE, FT_TRUE));
}

// CFM-O05
FT_TEST(test_config_merge_case_sensitive)
{
    config_data *base = config_merge_input("[s]\nk=old\n");
    config_data *other = config_merge_input("[S]\nk=2\n[s]\nK=3\n");
    FT_ASSERT(base && other);
    config_data *result = config_merge(base, other);
    FT_ASSERT(result && result->entry_count == 3U);
    FT_ASSERT(config_test_row(result, 0U, "s", "k", "old"));
    FT_ASSERT(config_test_row(result, 1U, "S", "k", "2"));
    FT_ASSERT(config_test_row(result, 2U, "s", "K", "3"));
    FT_ASSERT(config_test_field(base->entries[0].value, "old"));
    FT_ASSERT(config_test_field(other->entries[0].value, "2"));
    config_data_free(result);
    config_data_free(other);
    config_data_free(base);
    return (1);
}

// CFM-O06
FT_TEST(test_config_merge_matching_section)
{
    config_data *base = config_merge_input("[s]\nk=old\n[t]\nk=other\n");
    config_data *other = config_merge_input("[s]\nk=new\n");
    FT_ASSERT(base && other);
    config_data *result = config_merge(base, other);
    FT_ASSERT(result && result->entry_count == 2U);
    FT_ASSERT(config_test_row(result, 0U, "s", "k", "new"));
    FT_ASSERT(config_test_row(result, 1U, "t", "k", "other"));
    FT_ASSERT(config_test_field(base->entries[0].value, "old"));
    FT_ASSERT(config_test_field(other->entries[0].value, "new"));
    config_data_free(result);
    config_data_free(other);
    config_data_free(base);
    return (1);
}

// CFM-O07
FT_TEST(test_config_merge_null_and_empty_key)
{
    config_data *base = config_merge_input("[s]\n=old\nx=empty\n");
    config_data *other = config_merge_input("[s]\n=new\n");
    FT_ASSERT(base && other);
    base->entries[1].key[0] = '\0';
    config_data *result = config_merge(base, other);
    FT_ASSERT(result && result->entry_count == 2U);
    FT_ASSERT(config_test_row(result, 0U, "s", ft_nullptr, "new"));
    FT_ASSERT(config_test_row(result, 1U, "s", "", "empty"));
    FT_ASSERT(config_test_field(base->entries[0].value, "old"));
    FT_ASSERT(config_test_field(other->entries[0].value, "new"));
    config_data_free(result);
    config_data_free(other);
    config_data_free(base);
    return (1);
}

// CFM-I01
FT_TEST(test_config_merge_null_replacement)
{
    config_data *base = config_merge_input("[s]\nk=old\n");
    config_data *other = config_merge_input("[s]\nk=\n");
    FT_ASSERT(base && other);
    config_data *result = config_merge(base, other);
    FT_ASSERT(result && result->entry_count == 1U);
    FT_ASSERT(config_test_row(result, 0U, "s", "k", ft_nullptr));
    FT_ASSERT(config_test_field(base->entries[0].value, "old"));
    FT_ASSERT(config_test_field(other->entries[0].value, ft_nullptr));
    config_data_free(result);
    config_data_free(other);
    config_data_free(base);
    return (1);
}

static int32_t config_bad_merge_source(ft_bool invalid_base)
{
    config_data *valid = config_merge_input("x=1\n");
    config_data *empty = config_data_create();
    FT_ASSERT(valid && empty && !empty->entries);
    empty->entry_count = 1U;
    config_data *result;
    if (invalid_base)
        result = config_merge(empty, valid);
    else
        result = config_merge(valid, empty);
    empty->entry_count = 0U;
    FT_ASSERT_EQ(ft_nullptr, result);
    FT_ASSERT(config_test_row(valid, 0U, ft_nullptr, "x", "1"));
    config_data_free(empty);
    config_data_free(valid);
    return (1);
}

// CFM-O08
FT_TEST(test_config_merge_bad_base_table)
{
    return (config_bad_merge_source(FT_TRUE));
}

// CFM-O09
FT_TEST(test_config_merge_bad_override_table)
{
    return (config_bad_merge_source(FT_FALSE));
}

static int32_t config_test_held_merge_lock(ft_size_t target)
{
    config_data *base = config_merge_input("a=1\nb=2\n");
    config_data *other = config_merge_input("c=3\n");
    FT_ASSERT(base && other);
    pt_mutex *first = base->mutex;
    pt_mutex *second = other->mutex;
    if (std::less<const pt_mutex *>{}(second, first))
        std::swap(first, second);
    pt_mutex *locks[] = {first, second, base->entries[1].mutex, other->entries[0].mutex};
    pt_mutex *held = locks[target];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, held->lock());
    {
        config_probe probe;
        FT_ASSERT(probe.begin());
        config_data *result = config_merge(base, other);
        const ft_bool retained = held->is_owned_by_thread(pt_thread_self());
        const int32_t released = held->unlock();
        FT_ASSERT_EQ(ft_nullptr, result);
        FT_ASSERT(retained);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
        FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
        if (target >= 2U)
            FT_ASSERT(probe.memory.allocation_attempts >= 8U);
        FT_ASSERT(!first->_lock.load() && !second->_lock.load());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, first->try_lock());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, first->unlock());
    }
    FT_ASSERT(config_test_row(base, 0U, ft_nullptr, "a", "1"));
    FT_ASSERT(config_test_row(base, 1U, ft_nullptr, "b", "2"));
    FT_ASSERT(config_test_row(other, 0U, ft_nullptr, "c", "3"));
    config_data_free(other);
    config_data_free(base);
    return (1);
}

// CFM-O10
FT_TEST(test_config_merge_held_first_owner)
{
    return (config_test_held_merge_lock(0U));
}

// CFM-O11
FT_TEST(test_config_merge_held_second_owner)
{
    return (config_test_held_merge_lock(1U));
}

// CFM-O12
FT_TEST(test_config_merge_held_base_entry)
{
    return (config_test_held_merge_lock(2U));
}

// CFM-O13
FT_TEST(test_config_merge_held_override_entry)
{
    return (config_test_held_merge_lock(3U));
}
