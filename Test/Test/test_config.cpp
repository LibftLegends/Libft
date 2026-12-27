#include "../test_internal.hpp"
#include "../../Modules/Config/config.hpp"
#include "../../Modules/Advanced/advanced.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/File/file_watch.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstdio>
#include <cstring>

#include "../../Modules/Basic/limits.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static void cleanup_file(const char *filename)
{
    if (!filename)
        return ;
    std::remove(filename);
    return ;
}

static config_data *create_test_config(size_t entry_count)
{
    config_data *config;

    config = config_data_create();
    if (!config)
        return (ft_nullptr);
    if (entry_count)
    {
        config->entries = static_cast<config_entry*>(adv_calloc(entry_count, sizeof(config_entry)));
        if (!config->entries)
        {
            config_data_free(config);
            return (ft_nullptr);
        }
    }
    config->entry_count = entry_count;
    return (config);
}

FT_TEST(test_config_parse_null_filename_sets_errno)
{
    config_data *config = config_parse(ft_nullptr);
    FT_ASSERT(config == ft_nullptr);
    return (1);
}

FT_TEST(test_config_load_file_null_filename_sets_errno)
{
    config_data *config = config_load_file(ft_nullptr);
    FT_ASSERT(config == ft_nullptr);
    return (1);
}

FT_TEST(test_config_parse_success_sets_errno_success)
{
    const char *filename = "test_config.ini";
    config_data *source = create_test_config(1);
    if (!source)
        return (0);
    source->entries[0].section = adv_strdup("section");
    if (!source->entries[0].section)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[0].key = adv_strdup("key");
    if (!source->entries[0].key)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[0].value = adv_strdup("value");
    if (!source->entries[0].value)
    {
        config_data_free(source);
        return (0);
    }
    if (config_write_file(source, filename) != 0)
    {
        config_data_free(source);
        cleanup_file(filename);
        return (0);
    }
    config_data_free(source);
    config_data *config = config_parse(filename);
    FT_ASSERT(config != ft_nullptr);
    FT_ASSERT(config->entry_count == 1);
    FT_ASSERT(config->entries[0].section != ft_nullptr);
    FT_ASSERT(std::strcmp(config->entries[0].section, "section") == 0);
    FT_ASSERT(config->entries[0].key != ft_nullptr);
    FT_ASSERT(std::strcmp(config->entries[0].key, "key") == 0);
    FT_ASSERT(config->entries[0].value != ft_nullptr);
    FT_ASSERT(std::strcmp(config->entries[0].value, "value") == 0);
    if (config)
        config_data_free(config);
    cleanup_file(filename);
    return (1);
}

FT_TEST(test_config_parse_missing_value_handles_entries)
{
    const char *filename = "test_config_missing.ini";
    config_data *source = create_test_config(2);
    if (!source)
        return (0);
    source->entries[0].key = adv_strdup("key_without_value");
    if (!source->entries[0].key)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[1].value = adv_strdup("value_without_key");
    if (!source->entries[1].value)
    {
        config_data_free(source);
        return (0);
    }
    if (config_write_file(source, filename) != 0)
    {
        config_data_free(source);
        cleanup_file(filename);
        return (0);
    }
    config_data_free(source);
    config_data *config = config_parse(filename);
    FT_ASSERT(config != ft_nullptr);
    FT_ASSERT(config->entry_count == 2);
    FT_ASSERT(config->entries[0].key != ft_nullptr);
    FT_ASSERT(std::strcmp(config->entries[0].key, "key_without_value") == 0);
    FT_ASSERT(config->entries[0].value == ft_nullptr);
    FT_ASSERT(config->entries[1].key == ft_nullptr);
    FT_ASSERT(config->entries[1].value != ft_nullptr);
    FT_ASSERT(std::strcmp(config->entries[1].value, "value_without_key") == 0);
    if (config)
        config_data_free(config);
    cleanup_file(filename);
    return (1);
}

FT_TEST(test_config_parse_long_physical_line_is_one_entry)
{
    const char *filename = "config_long_line.ini";
    FILE *file;
    char value[1024];
    config_data *config;
    int32_t value_length;

    file = std::fopen(filename, "w");
    if (!file)
        return (0);
    ft_memset(value, 'x', sizeof(value) - 1U);
    value[sizeof(value) - 1U] = '\0';
    if (std::fwrite("long_key=", 1U, 9U, file) != 9U)
    {
        std::fclose(file);
        cleanup_file(filename);
        return (0);
    }
    value_length = ft_strlen(value);
    if (std::fwrite(value, 1U, static_cast<size_t>(value_length), file)
            != static_cast<size_t>(value_length)
        || std::fclose(file) != 0)
    {
        cleanup_file(filename);
        return (0);
    }
    config = config_parse(filename);
    FT_ASSERT(config != ft_nullptr);
    FT_ASSERT(config->entry_count == 1U);
    FT_ASSERT(config->entries[0].key != ft_nullptr);
    FT_ASSERT(std::strcmp(config->entries[0].key, "long_key") == 0);
    FT_ASSERT(config->entries[0].value != ft_nullptr);
    FT_ASSERT(ft_strlen(config->entries[0].value) == value_length);
    if (config)
        config_data_free(config);
    cleanup_file(filename);
    return (1);
}

FT_TEST(test_config_parse_line_boundaries_preserve_one_entry)
{
    const char *filename = "config_line_boundaries.ini";
    const ft_size_t line_lengths[4] = {511U, 512U, 513U, 4096U};
    ft_string line;
    config_data *config;
    ft_size_t length_index;
    ft_size_t character_index;
    FILE *file;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, line.initialize());
    length_index = 0U;
    while (length_index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, line.clear());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, line.append("key="));
        character_index = 4U;
        while (character_index < line_lengths[length_index])
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, line.append('x'));
            character_index += 1U;
        }
        file = std::fopen(filename, "wb");
        FT_ASSERT(file != ft_nullptr);
        if (file == ft_nullptr)
        {
            (void)line.destroy();
            return (0);
        }
        FT_ASSERT_EQ(line_lengths[length_index],
            std::fwrite(line.c_str(), 1U, line.size(), file));
        if (length_index < 3U)
            FT_ASSERT_EQ(1U, std::fwrite("\n", 1U, 1U, file));
        FT_ASSERT_EQ(0, std::fclose(file));
        config = config_parse(filename);
        FT_ASSERT(config != ft_nullptr);
        if (config != ft_nullptr)
        {
            FT_ASSERT_EQ(1U, config->entry_count);
            FT_ASSERT(config->entries[0].key != ft_nullptr);
            FT_ASSERT(std::strcmp(config->entries[0].key, "key") == 0);
            FT_ASSERT(config->entries[0].value != ft_nullptr);
            FT_ASSERT_EQ(line_lengths[length_index] - 4U,
                static_cast<ft_size_t>(ft_strlen(
                    config->entries[0].value)));
            config_data_free(config);
        }
        cleanup_file(filename);
        length_index += 1U;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, line.destroy());
    return (1);
}

FT_TEST(test_config_parse_empty_file_returns_empty_config)
{
    const char *filename = "config_empty.ini";
    config_data *config;
    FILE *file;

    file = std::fopen(filename, "w");
    if (!file)
        return (0);
    if (std::fclose(file) != 0)
    {
        cleanup_file(filename);
        return (0);
    }
    config = config_parse(filename);
    FT_ASSERT(config != ft_nullptr);
    if (config != ft_nullptr)
    {
        FT_ASSERT_EQ(0U, config->entry_count);
        FT_ASSERT_EQ(ft_nullptr, config->entries);
        config_data_free(config);
    }
    cleanup_file(filename);
    return (1);
}

FT_TEST(test_config_write_ini_round_trip)
{
    const char *filename = "config_round_trip.ini";
    config_data *source = create_test_config(3);
    if (!source)
        return (0);
    source->entries[0].section = adv_strdup("alpha");
    if (!source->entries[0].section)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[0].key = adv_strdup("first");
    if (!source->entries[0].key)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[0].value = adv_strdup("one");
    if (!source->entries[0].value)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[1].section = adv_strdup("alpha");
    if (!source->entries[1].section)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[1].key = adv_strdup("second");
    if (!source->entries[1].key)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[2].key = adv_strdup("global");
    if (!source->entries[2].key)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[2].value = adv_strdup("value");
    if (!source->entries[2].value)
    {
        config_data_free(source);
        return (0);
    }
    if (config_write_file(source, filename) != 0)
    {
        config_data_free(source);
        cleanup_file(filename);
        return (0);
    }
    config_data_free(source);
    config_data *parsed = config_parse(filename);
    FT_ASSERT(parsed != ft_nullptr);
    FT_ASSERT(parsed->entry_count == 3);
    FT_ASSERT(parsed->entries[0].section != ft_nullptr);
    FT_ASSERT(std::strcmp(parsed->entries[0].section, "alpha") == 0);
    FT_ASSERT(std::strcmp(parsed->entries[0].key, "first") == 0);
    FT_ASSERT(std::strcmp(parsed->entries[0].value, "one") == 0);
    FT_ASSERT(parsed->entries[1].section != ft_nullptr);
    FT_ASSERT(std::strcmp(parsed->entries[1].section, "alpha") == 0);
    FT_ASSERT(std::strcmp(parsed->entries[1].key, "second") == 0);
    FT_ASSERT(parsed->entries[1].value == ft_nullptr);
    FT_ASSERT(parsed->entries[2].section == ft_nullptr);
    FT_ASSERT(std::strcmp(parsed->entries[2].key, "global") == 0);
    FT_ASSERT(std::strcmp(parsed->entries[2].value, "value") == 0);
    config_data_free(parsed);
    cleanup_file(filename);
    return (1);
}

FT_TEST(test_config_write_ini_rejects_unrepresentable_entry)
{
    const char *filename = "config_unrepresentable.ini";
    config_data *config;
    FILE *file;
    char existing[32];

    file = std::fopen(filename, "w");
    if (!file)
        return (0);
    if (std::fwrite("unchanged", 1U, 9U, file) != 9U
        || std::fclose(file) != 0)
    {
        cleanup_file(filename);
        return (0);
    }
    config = create_test_config(1U);
    if (!config)
    {
        cleanup_file(filename);
        return (0);
    }
    config->entries[0].key = adv_strdup("bad\nkey");
    if (!config->entries[0].key)
    {
        config_data_free(config);
        cleanup_file(filename);
        return (0);
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        config_write_file(config, filename));
    config_data_free(config);
    file = std::fopen(filename, "r");
    FT_ASSERT(file != ft_nullptr);
    if (file)
    {
        ft_memset(existing, 0, sizeof(existing));
        FT_ASSERT(std::fread(existing, 1U, 9U, file) == 9U);
        FT_ASSERT(std::strcmp(existing, "unchanged") == 0);
        std::fclose(file);
    }
    cleanup_file(filename);
    return (1);
}

FT_TEST(test_config_data_create_initializes_thread_safety)
{
    config_data *config;

    config = config_data_create();
    if (!config)
        return (0);
    FT_ASSERT(config->mutex != ft_nullptr);
    config_data_free(config);
    return (1);
}

FT_TEST(test_config_data_prepare_thread_safety_reinitializes_mutex)
{
    config_data *config;

    config = config_data_create();
    if (!config)
        return (0);
    config_data_teardown_thread_safety(config);
    FT_ASSERT(config->mutex == ft_nullptr);
    FT_ASSERT_EQ(0, config_data_prepare_thread_safety(config));
    FT_ASSERT(config->mutex != ft_nullptr);
    config_data_free(config);
    return (1);
}

FT_TEST(test_config_entry_prepare_thread_safety_initializes_mutex)
{
    config_entry entry;
    ft_bool lock_acquired;

    entry.mutex = ft_nullptr;
    entry.section = ft_nullptr;
    entry.key = ft_nullptr;
    entry.value = ft_nullptr;
    FT_ASSERT_EQ(0, config_entry_prepare_thread_safety(&entry));
    FT_ASSERT(entry.mutex != ft_nullptr);
    lock_acquired = FT_FALSE;
    FT_ASSERT_EQ(0, config_entry_lock(&entry, &lock_acquired));
    FT_ASSERT(lock_acquired == FT_TRUE);
    config_entry_unlock(&entry, lock_acquired);
    config_entry_teardown_thread_safety(&entry);
    FT_ASSERT(entry.mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_config_entry_lock_handles_disabled_thread_safety)
{
    config_entry entry;
    ft_bool lock_acquired;

    entry.mutex = ft_nullptr;
    entry.section = ft_nullptr;
    entry.key = ft_nullptr;
    entry.value = ft_nullptr;
    lock_acquired = FT_TRUE;
    FT_ASSERT_EQ(0, config_entry_lock(&entry, &lock_acquired));
    FT_ASSERT(lock_acquired == FT_FALSE);
    config_entry_unlock(&entry, lock_acquired);
    return (1);
}

FT_TEST(test_config_write_json_round_trip)
{
    const char *filename = "config_round_trip.json";
    config_data *source = create_test_config(2);
    if (!source)
        return (0);
    source->entries[0].section = adv_strdup("alpha");
    if (!source->entries[0].section)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[0].key = adv_strdup("first");
    if (!source->entries[0].key)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[0].value = adv_strdup("one");
    if (!source->entries[0].value)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[1].section = adv_strdup("beta");
    if (!source->entries[1].section)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[1].key = adv_strdup("second");
    if (!source->entries[1].key)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[1].value = adv_strdup("two");
    if (!source->entries[1].value)
    {
        config_data_free(source);
        return (0);
    }
    if (config_write_file(source, filename) != 0)
    {
        config_data_free(source);
        cleanup_file(filename);
        return (0);
    }
    config_data_free(source);
    config_data *parsed = config_load_file(filename);
    FT_ASSERT(parsed != ft_nullptr);
    FT_ASSERT(parsed->entry_count == 2);
    FT_ASSERT(parsed->entries[0].section != ft_nullptr);
    FT_ASSERT(std::strcmp(parsed->entries[0].section, "alpha") == 0);
    FT_ASSERT(std::strcmp(parsed->entries[0].key, "first") == 0);
    FT_ASSERT(std::strcmp(parsed->entries[0].value, "one") == 0);
    FT_ASSERT(parsed->entries[1].section != ft_nullptr);
    FT_ASSERT(std::strcmp(parsed->entries[1].section, "beta") == 0);
    FT_ASSERT(std::strcmp(parsed->entries[1].key, "second") == 0);
    FT_ASSERT(std::strcmp(parsed->entries[1].value, "two") == 0);
    config_data_free(parsed);
    cleanup_file(filename);
    return (1);
}

static void config_watch_noop_callback(const char *path,
    file_watch_event_type event_type, void *user_data)
{
    (void)path;
    (void)event_type;
    (void)user_data;
    return ;
}

FT_TEST(test_config_save_file_aliases_write_file)
{
    const char *filename = "config_save_alias.ini";
    config_data *source = create_test_config(1);
    config_data *parsed;

    if (!source)
        return (0);
    source->entries[0].key = adv_strdup("alias");
    if (!source->entries[0].key)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[0].value = adv_strdup("saved");
    if (!source->entries[0].value)
    {
        config_data_free(source);
        return (0);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_save_file(source, filename));
    parsed = config_reload_file(filename);
    FT_ASSERT(parsed != ft_nullptr);
    FT_ASSERT(parsed->entry_count == 1);
    FT_ASSERT(std::strcmp(parsed->entries[0].key, "alias") == 0);
    FT_ASSERT(std::strcmp(parsed->entries[0].value, "saved") == 0);
    config_data_free(parsed);
    config_data_free(source);
    cleanup_file(filename);
    return (1);
}

FT_TEST(test_config_reload_file_aliases_load_file)
{
    const char *filename = "config_reload_alias.json";
    config_data *source = create_test_config(1);
    config_data *parsed;

    if (!source)
        return (0);
    source->entries[0].key = adv_strdup("reload");
    if (!source->entries[0].key)
    {
        config_data_free(source);
        return (0);
    }
    source->entries[0].value = adv_strdup("ready");
    if (!source->entries[0].value)
    {
        config_data_free(source);
        return (0);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_write_file(source, filename));
    parsed = config_reload_file(filename);
    FT_ASSERT(parsed != ft_nullptr);
    FT_ASSERT(parsed->entry_count == 1);
    FT_ASSERT(std::strcmp(parsed->entries[0].key, "reload") == 0);
    FT_ASSERT(std::strcmp(parsed->entries[0].value, "ready") == 0);
    config_data_free(parsed);
    config_data_free(source);
    cleanup_file(filename);
    return (1);
}

FT_TEST(test_config_watch_file_creates_watcher_for_file_directory)
{
    const char *filename = "config_watch_target.ini";
    ft_file_watch *file_watch;

    file_watch = config_watch_file(filename, &config_watch_noop_callback, ft_nullptr);
    FT_ASSERT(file_watch != ft_nullptr);
    if (file_watch)
    {
        file_watch->stop();
        (void)file_watch->destroy();
        delete file_watch;
    }
    cleanup_file(filename);
    return (1);
}

FT_TEST(test_config_merge_prefers_override_entries)
{
    config_data *base = create_test_config(2);
    if (!base)
        return (0);
    base->entries[0].section = adv_strdup("shared");
    if (!base->entries[0].section)
    {
        config_data_free(base);
        return (0);
    }
    base->entries[0].key = adv_strdup("key");
    if (!base->entries[0].key)
    {
        config_data_free(base);
        return (0);
    }
    base->entries[0].value = adv_strdup("base");
    if (!base->entries[0].value)
    {
        config_data_free(base);
        return (0);
    }
    base->entries[1].section = adv_strdup("base_only");
    if (!base->entries[1].section)
    {
        config_data_free(base);
        return (0);
    }
    base->entries[1].key = adv_strdup("flag");
    if (!base->entries[1].key)
    {
        config_data_free(base);
        return (0);
    }
    base->entries[1].value = adv_strdup("true");
    if (!base->entries[1].value)
    {
        config_data_free(base);
        return (0);
    }
    config_data *override_config = create_test_config(2);
    if (!override_config)
    {
        config_data_free(base);
        return (0);
    }
    override_config->entries[0].section = adv_strdup("shared");
    if (!override_config->entries[0].section)
    {
        config_data_free(base);
        config_data_free(override_config);
        return (0);
    }
    override_config->entries[0].key = adv_strdup("key");
    if (!override_config->entries[0].key)
    {
        config_data_free(base);
        config_data_free(override_config);
        return (0);
    }
    override_config->entries[0].value = adv_strdup("override");
    if (!override_config->entries[0].value)
    {
        config_data_free(base);
        config_data_free(override_config);
        return (0);
    }
    override_config->entries[1].section = adv_strdup("override_only");
    if (!override_config->entries[1].section)
    {
        config_data_free(base);
        config_data_free(override_config);
        return (0);
    }
    override_config->entries[1].key = adv_strdup("flag");
    if (!override_config->entries[1].key)
    {
        config_data_free(base);
        config_data_free(override_config);
        return (0);
    }
    override_config->entries[1].value = adv_strdup("false");
    if (!override_config->entries[1].value)
    {
        config_data_free(base);
        config_data_free(override_config);
        return (0);
    }
    config_data *merged = config_merge(base, override_config);
    FT_ASSERT(merged != ft_nullptr);
    FT_ASSERT(merged->entry_count == 3);
    FT_ASSERT(std::strcmp(base->entries[0].value, "base") == 0);
    size_t index = 0;
    bool found_override = false;
    bool found_base_only = false;
    bool found_new_entry = false;
    while (index < merged->entry_count)
    {
        config_entry *entry = &merged->entries[index];
        if (entry->section && ft_strcmp(entry->section, "shared") == 0)
        {
            FT_ASSERT(std::strcmp(entry->key, "key") == 0);
            FT_ASSERT(std::strcmp(entry->value, "override") == 0);
            found_override = true;
        }
        else if (entry->section && ft_strcmp(entry->section, "base_only") == 0)
        {
            FT_ASSERT(std::strcmp(entry->key, "flag") == 0);
            FT_ASSERT(std::strcmp(entry->value, "true") == 0);
            found_base_only = true;
        }
        else if (entry->section && ft_strcmp(entry->section, "override_only") == 0)
        {
            FT_ASSERT(std::strcmp(entry->key, "flag") == 0);
            FT_ASSERT(std::strcmp(entry->value, "false") == 0);
            found_new_entry = true;
        }
        ++index;
    }
    FT_ASSERT(found_override);
    FT_ASSERT(found_base_only);
    FT_ASSERT(found_new_entry);
    config_data_free(base);
    config_data_free(override_config);
    config_data_free(merged);
    return (1);
}

FT_TEST(test_config_indexed_merge_preserves_duplicates_and_null_sections)
{
    config_data *base = create_test_config(18U);
    config_data *overrides = create_test_config(4U);
    FT_ASSERT(base != ft_nullptr && overrides != ft_nullptr);
    ft_size_t index = 0U;
    while (index < base->entry_count)
    {
        base->entries[index].key = adv_strdup("same");
        base->entries[index].value = adv_strdup("base");
        FT_ASSERT(base->entries[index].key != ft_nullptr);
        FT_ASSERT(base->entries[index].value != ft_nullptr);
        index += 1U;
    }
    base->entries[1].section = adv_strdup("");
    FT_ASSERT(base->entries[1].section != ft_nullptr);
    index = 0U;
    while (index < overrides->entry_count)
    {
        overrides->entries[index].key = adv_strdup("same");
        FT_ASSERT(overrides->entries[index].key != ft_nullptr);
        index += 1U;
    }
    overrides->entries[0].value = adv_strdup("earlier");
    overrides->entries[1].section = adv_strdup("");
    overrides->entries[1].value = adv_strdup("empty section");
    overrides->entries[3].section = adv_strdup("appended");
    overrides->entries[3].value = adv_strdup("new");
    FT_ASSERT(overrides->entries[0].value != ft_nullptr);
    FT_ASSERT(overrides->entries[1].section != ft_nullptr);
    FT_ASSERT(overrides->entries[1].value != ft_nullptr);
    FT_ASSERT(overrides->entries[3].section != ft_nullptr);
    FT_ASSERT(overrides->entries[3].value != ft_nullptr);

    config_data *merged = config_merge(base, overrides);
    FT_ASSERT(merged != ft_nullptr);
    FT_ASSERT_EQ(19U, merged->entry_count);
    FT_ASSERT_EQ(ft_nullptr, merged->entries[0].section);
    FT_ASSERT_EQ(ft_nullptr, merged->entries[0].value);
    FT_ASSERT_EQ(0, ft_strcmp("", merged->entries[1].section));
    FT_ASSERT_EQ(0, ft_strcmp("empty section", merged->entries[1].value));
    FT_ASSERT_EQ(0, ft_strcmp("base", merged->entries[2].value));
    FT_ASSERT_EQ(0, ft_strcmp("appended", merged->entries[18].section));
    FT_ASSERT_EQ(0, ft_strcmp("new", merged->entries[18].value));
    config_data_free(merged);
    config_data_free(overrides);
    config_data_free(base);
    return (1);
}

FT_TEST(test_config_json_writer_appends_to_interleaved_groups_in_order)
{
    const char *filename = "config_interleaved_round_trip.json";
    config_data *source = create_test_config(4U);
    FT_ASSERT(source != ft_nullptr);
    const char *sections[4] = {"alpha", "beta", "alpha", "beta"};
    const char *keys[4] = {"first", "second", "third", "fourth"};
    ft_size_t index = 0U;
    while (index < source->entry_count)
    {
        config_entry &entry = source->entries[index];
        entry.section = adv_strdup(sections[index]);
        entry.key = adv_strdup(keys[index]);
        entry.value = adv_strdup(keys[index]);
        FT_ASSERT(entry.section != ft_nullptr && entry.key != ft_nullptr
            && entry.value != ft_nullptr);
        index += 1U;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_write_file(source, filename));
    config_data_free(source);
    config_data *parsed = config_load_file(filename);
    cleanup_file(filename);
    FT_ASSERT(parsed != ft_nullptr);
    FT_ASSERT_EQ(4U, parsed->entry_count);
    FT_ASSERT_EQ(0, ft_strcmp("first", parsed->entries[0].key));
    FT_ASSERT_EQ(0, ft_strcmp("third", parsed->entries[1].key));
    FT_ASSERT_EQ(0, ft_strcmp("second", parsed->entries[2].key));
    FT_ASSERT_EQ(0, ft_strcmp("fourth", parsed->entries[3].key));
    config_data_free(parsed);
    return (1);
}

FT_TEST(test_config_merge_can_proceed_when_its_optional_index_cannot_be_allocated)
{
    config_data *base = create_test_config(17U);
    config_data *overrides = create_test_config(17U);
    FT_ASSERT(base != ft_nullptr && overrides != ft_nullptr);
    overrides->entries[16].value = adv_strdup("last override");
    FT_ASSERT(overrides->entries[16].value != ft_nullptr);
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(20U * sizeof(config_entry));
    config_data *merged = config_merge(base, overrides);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(128U * sizeof(ft_size_t), failure.size);
    FT_ASSERT_EQ(20U * sizeof(config_entry), failure.allocation_limit);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT(failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0);
    FT_ASSERT(merged && merged->entries);
    FT_ASSERT_EQ(17U, merged->entry_count);
    FT_ASSERT_EQ(0, ft_strcmp("last override", merged->entries[0].value));
    FT_ASSERT_EQ(ft_nullptr, merged->entries[1].value);
    config_data_free(merged);
    config_data_free(overrides);
    config_data_free(base);
    return (1);
}
