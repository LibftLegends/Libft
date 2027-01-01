#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/SaveMigration/save_migration.hpp"

FT_TEST(test_game_save_migration_additional_boundaries)
{
    uint8_t bytes[2]{3,4}, scratch[2]{};
    ft_save_buffer save{bytes,2,2,1};
    auto expand = [](uint32_t, uint8_t *, ft_size_t, ft_size_t &size) noexcept -> int32_t
    {
        size++;
        return (0);
    };
    FT_ASSERT_EQ(FT_ERR_FULL, game_migrate(save,2,expand,scratch,1));
    FT_ASSERT_EQ(FT_ERR_FULL, game_migrate(save,2,expand,scratch,2));
    FT_ASSERT_EQ(1U, save.version);
    FT_ASSERT_EQ(2U, save.size);
    return (1);
}

static int32_t append_version(uint32_t version, uint8_t *bytes, ft_size_t capacity,
    ft_size_t &size) noexcept
{
    if (size >= capacity)
        return (FT_ERR_IO);
    bytes[size++] = static_cast<uint8_t>(version);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_game_save_migration_chain)
{
    uint8_t bytes[4]{9}, scratch[4]{};
    ft_save_buffer save{bytes,1,4,1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_migrate(save, 4, append_version, scratch, 4));
    FT_ASSERT_EQ(4U, save.version);
    FT_ASSERT_EQ(4U, save.size);
    FT_ASSERT_EQ(3, bytes[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_migrate(save, 4, nullptr, nullptr, 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_migrate(save, 3, append_version, scratch, 4));
    return (1);
}

FT_TEST(test_game_save_migration_rollback)
{
    uint8_t bytes[4]{9}, scratch[4]{};
    ft_save_buffer save{bytes,1,2,1};
    FT_ASSERT_EQ(FT_ERR_FULL, game_migrate(save, 4, append_version, scratch, 4));
    FT_ASSERT_EQ(FT_ERR_IO, game_migrate(save, 4, append_version, scratch, 2));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_migrate(save, 4, append_version, bytes, 4));
    FT_ASSERT_EQ(0, bytes[1]);
    FT_ASSERT_EQ(1U, save.version);
    FT_ASSERT_EQ(1U, save.size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_migrate(save, 2, append_version, scratch, 2));
    FT_ASSERT_EQ(1, bytes[1]);
    return (1);
}
