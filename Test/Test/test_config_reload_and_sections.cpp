#include "test_config_fixture.hpp"

static int32_t config_test_section_denial(ft_size_t occurrence)
{
    config_test_file file;
    config_probe probe;
    const char section[] = "specifically_named_section_for_test";

    FT_ASSERT(file.create("[specifically_named_section_for_test]\na=one\n"));
    FT_ASSERT(probe.begin());
    FT_ASSERT(probe.watch(sizeof(section), occurrence));
    FT_ASSERT_EQ(ft_nullptr, config_parse(file.path));
    FT_ASSERT_EQ(occurrence, probe.hits);
    FT_ASSERT_EQ(probe.matched_attempt, probe.memory.allocation_attempts);
    FT_ASSERT_EQ(sizeof(section), probe.memory.denied_size);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    config_data *data = config_parse(file.path);
    FT_ASSERT(config_test_row(data, 0U, section, "a", "one"));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CPS-L01
FT_TEST(test_config_section_name_allocation)
{
    return (config_test_section_denial(1U));
}

// CPS-L02
FT_TEST(test_config_entry_section_copy_allocation)
{
    return (config_test_section_denial(2U));
}

static int32_t config_test_reload(const char *suffix, const char *section, const char *first, const char *second)
{
    config_test_file file;

    FT_ASSERT(file.create(first, suffix));
    config_data *original = config_load_file(file.path);
    FT_ASSERT(original && original->entry_count == 1U);
    FT_ASSERT(config_test_row(original, 0U, section, "mode", "old"));
    FT_ASSERT(file.write(second));
    config_data *current = config_reload_file(file.path);
    FT_ASSERT(current && current->entry_count == 1U);
    FT_ASSERT(config_test_row(current, 0U, section, "mode", "new"));
    FT_ASSERT(current->entries != original->entries);
    config_data_free(current);
    FT_ASSERT(config_test_row(original, 0U, section, "mode", "old"));
    config_data_free(original);
    return (1);
}

// CFR-01
FT_TEST(test_config_reload_changed_ini)
{
    return (config_test_reload(".ini", ft_nullptr, "mode=old\n", "mode=new\n"));
}

// CFR-02
FT_TEST(test_config_reload_removed_snapshot)
{
    config_test_file file;

    FT_ASSERT(file.create("mode=old\n"));
    config_data *original = config_load_file(file.path);
    FT_ASSERT(original != ft_nullptr);
    FT_ASSERT_EQ(0, std::remove(file.path));
    FT_ASSERT_EQ(ft_nullptr, config_reload_file(file.path));
    FT_ASSERT(config_test_row(original, 0U, ft_nullptr, "mode", "old"));
    config_data_free(original);
    return (1);
}

// CFR-03
FT_TEST(test_config_reload_null_path)
{
    config_probe probe;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, config_reload_file(ft_nullptr));
    FT_ASSERT_EQ(0U, probe.memory.allocation_attempts);
    return (1);
}

// CFR-04
FT_TEST(test_config_reload_changed_json)
{
    return (config_test_reload(".json", "group",
        "{\"group\":{\"mode\":\"old\"}}", "{\"group\":{\"mode\":\"new\"}}"));
}
