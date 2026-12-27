#ifndef TEST_CONFIG_WRITER_FIXTURE_HPP
# define TEST_CONFIG_WRITER_FIXTURE_HPP

# include "test_config_fixture.hpp"
# include "../../Modules/File/file_internal.hpp"
# include "../../Modules/File/open_dir.hpp"
# include "../../Modules/Compatebility/compatebility_internal.hpp"

static inline ft_bool config_file_matches(const char *path, const char *expected)
{
    FILE *file = std::fopen(path, "rb");
    if (!file)
        return (FT_FALSE);
    char bytes[512];
    const std::size_t count = std::fread(bytes, 1U, sizeof(bytes), file);
    const ft_bool complete = std::feof(file) && !std::ferror(file);
    std::fclose(file);
    return (complete && count == std::strlen(expected) && std::memcmp(bytes, expected, count) == 0);
}

struct config_writer_input
{
    config_data *data = config_data_create();
    config_entry entry{};

    ft_bool set(char *section, char *key, char *value)
    {
        if (!data)
            return (FT_FALSE);
        entry.section = section;
        entry.key = key;
        entry.value = value;
        data->entry_count = 1U;
        data->entries = &entry;
        return (config_entry_prepare_thread_safety(&entry) == FT_ERR_SUCCESS);
    }

    ~config_writer_input()
    {
        config_entry_teardown_thread_safety(&entry);
        if (data)
        {
            data->entry_count = 0U;
            data->entries = ft_nullptr;
            config_data_free(data);
        }
    }
};

struct config_stage
{
    inline static thread_local config_stage *active = ft_nullptr;
    char temporary[1024]{};
    char payload[512]{};
    ft_size_t size = 0U;
    ft_size_t remainder = 0U;
    const char *start = ft_nullptr;
    int32_t descriptor = -1;
    int32_t writes = 0;
    int32_t closes = 0;
    int32_t fail_on = 0;
    int32_t close_error = FT_ERR_SUCCESS;
    int32_t prior = FT_ERR_INVALID_STATE;
    int32_t closed = FT_ERR_INVALID_STATE;
    ft_bool same_stage = FT_FALSE;
    ft_bool offset_ok = FT_FALSE;
    int64_t prefix = 0;

    static int32_t write(int32_t fd, const char *bytes, ft_size_t count, int64_t *written)
    {
        config_stage &stage = *active;
        stage.writes++;
        if (stage.writes == 1)
        {
            stage.descriptor = fd;
            stage.start = bytes;
            stage.size = count;
            if (count < sizeof(stage.payload))
                std::memcpy(stage.payload, bytes, FT_UINT64_TO_NATIVE_SIZE_CAST(count));
        }
        else
        {
            stage.remainder = count;
            stage.offset_ok = fd == stage.descriptor && bytes == stage.start + stage.prefix;
        }
        if (stage.writes == stage.fail_on)
        {
            *written = 0;
            return (FT_ERR_IO);
        }
        if (stage.fail_on == 2 && count > 2U)
            count = 2U;
        const int32_t status = cmp_write(fd, bytes, count, written);
        stage.prefix += *written;
        return (status);
    }

    static int32_t close_stage(int32_t fd, const char *name, int32_t status)
    {
        config_stage &stage = *active;
        stage.closes++;
        stage.prior = status;
        stage.same_stage = fd == stage.descriptor;
        (void)ft_strlcpy(stage.temporary, name, sizeof(stage.temporary));
        stage.closed = cmp_close(fd);
        if (stage.closed != FT_ERR_SUCCESS)
            return (stage.closed);
        return (stage.close_error);
    }

    config_stage()
    {
        active = this;
        file_replace_test_hooks::write = write;
        file_replace_test_hooks::close_stage = close_stage;
    }

    ft_bool cleaned() const
    {
        return (closes == 1 && same_stage && closed == FT_ERR_SUCCESS
            && temporary[0] && file_exists(temporary) == 0);
    }

    ~config_stage()
    {
        cmp_test_clear_sync_failures();
        file_replace_test_hooks::write = ft_nullptr;
        file_replace_test_hooks::close_stage = ft_nullptr;
        active = ft_nullptr;
    }
};

#endif
