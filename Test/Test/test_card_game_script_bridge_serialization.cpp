#include "test_card_game_script_bridge_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

// Recompute the trailer so a field error reaches the corresponding parser check.
static void finish_bridge_record(std::vector<uint8_t> &bytes)
{
    uint64_t hash = 14695981039346656037ULL;
    ft_size_t index = 0U;

    while (index < bytes.size() - 8U)
    {
        hash ^= bytes[index];
        hash *= 1099511628211ULL;
        ++index;
    }
    while (index < bytes.size())
    {
        bytes[index] = static_cast<uint8_t>(hash & 255U);
        hash >>= 8U;
        ++index;
    }
    return ;
}

FT_TEST(test_card_game_script_bridge_canonical_empty_catalog)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    const uint8_t expected[] = {
        67U, 71U, 83U, 67U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
        180U, 121U, 20U, 157U, 244U, 66U, 228U, 221U
    };
    std::vector<uint8_t> bytes(1U, 31U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.serialize_script_catalog(bytes));
    FT_ASSERT_EQ(sizeof(expected), bytes.size());
    FT_ASSERT_EQ(0, ft_memcmp(expected, bytes.data(), sizeof(expected)));
    return (1);
}

FT_TEST(test_card_game_script_bridge_canonical_empty_context)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    const uint8_t expected[] = {
        67U, 67U, 86U, 49U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
        59U, 83U, 174U, 122U, 38U, 193U, 78U, 253U
    };
    std::vector<uint8_t> bytes(1U, 31U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.serialize_context_values(bytes));
    FT_ASSERT_EQ(sizeof(expected), bytes.size());
    FT_ASSERT_EQ(0, ft_memcmp(expected, bytes.data(), sizeof(expected)));
    return (1);
}

template <typename Change>
static int32_t check_rejected_context(ft_bool two_keys, Change change,
    ft_bool update_checksum = FT_TRUE, ft_bool null_input = FT_FALSE)
{
    card_game_engine engine;
    card_game_script_bridge bridge;
    std::vector<uint8_t> bytes;
    std::vector<uint8_t> before;
    std::vector<uint8_t> after;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_context_value(7U, 35));
    if (two_keys == FT_TRUE)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(9U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_context_value(9U, -41));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.serialize_context_values(bytes));
    if (two_keys == FT_TRUE)
        FT_ASSERT_EQ(52U, bytes.size());
    else
        FT_ASSERT_EQ(36U, bytes.size());
    // Change the live values so a partial restore of the first key is visible.
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_context_value(7U, 81));
    if (two_keys == FT_TRUE)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_context_value(9U, 73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.serialize_context_values(before));
    change(bytes);
    if (update_checksum == FT_TRUE)
        finish_bridge_record(bytes);
    const uint8_t *input = bytes.data();
    if (null_input == FT_TRUE)
        input = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bridge.restore_context_values(
        input, static_cast<uint32_t>(bytes.size())));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.serialize_context_values(after));
    FT_ASSERT(before == after);
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_null_bytes_single_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_FALSE, [](std::vector<uint8_t> &)
    {
        return ;
    }, FT_FALSE, FT_TRUE));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_null_bytes_second_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_TRUE, [](std::vector<uint8_t> &)
    {
        return ;
    }, FT_FALSE, FT_TRUE));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_wrong_magic_single_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_FALSE, [](std::vector<uint8_t> &bytes)
    {
        bytes[0] = 0U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_wrong_magic_second_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_TRUE, [](std::vector<uint8_t> &bytes)
    {
        bytes[0] = 0U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_unsupported_version_single_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_FALSE, [](std::vector<uint8_t> &bytes)
    {
        bytes[4] = 2U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_unsupported_version_second_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_TRUE, [](std::vector<uint8_t> &bytes)
    {
        bytes[4] = 2U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_schema_count_single_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_FALSE, [](std::vector<uint8_t> &bytes)
    {
        bytes[8] = 0U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_schema_count_second_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_TRUE, [](std::vector<uint8_t> &bytes)
    {
        bytes[8] = 1U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_incorrect_length_single_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_FALSE, [](std::vector<uint8_t> &bytes)
    {
        bytes.pop_back();
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_incorrect_length_second_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_TRUE, [](std::vector<uint8_t> &bytes)
    {
        bytes.pop_back();
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_checksum_single_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_FALSE, [](std::vector<uint8_t> &bytes)
    {
        bytes.back() ^= 1U;
        return ;
    }, FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_checksum_second_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_TRUE, [](std::vector<uint8_t> &bytes)
    {
        bytes.back() ^= 1U;
        return ;
    }, FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_key_mismatch_single_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_FALSE, [](std::vector<uint8_t> &bytes)
    {
        bytes[12] = 8U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_key_mismatch_second_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_TRUE, [](std::vector<uint8_t> &bytes)
    {
        bytes[28] = 7U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_invalid_presence_single_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_FALSE, [](std::vector<uint8_t> &bytes)
    {
        bytes[16] = 2U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_invalid_presence_second_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_TRUE, [](std::vector<uint8_t> &bytes)
    {
        bytes[32] = 2U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_unset_nonzero_single_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_FALSE, [](std::vector<uint8_t> &bytes)
    {
        bytes[16] = 0U;
        return ;
    }));
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_unset_nonzero_second_key)
{
    FT_ASSERT_EQ(1, check_rejected_context(FT_TRUE, [](std::vector<uint8_t> &bytes)
    {
        bytes[32] = 0U;
        return ;
    }));
    return (1);
}

template <typename Change>
static int32_t check_rejected_catalog(Change change, int32_t expected,
    ft_bool update_checksum = FT_TRUE)
{
    card_game_engine source_engine;
    card_game_script_bridge source;
    card_game_engine engine;
    card_game_script_bridge bridge;
    uint64_t manifest = 0U;
    uint32_t id = UINT32_MAX;
    std::vector<uint8_t> original;

    FT_ASSERT_EQ(1, prepare_bridge(source_engine, source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_script_effect("session_phase();", 9U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_manifest_hash(&manifest));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize_script_catalog(original));
    FT_ASSERT(original.size() > 28U);
    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    std::vector<uint8_t> bytes = original;
    uint64_t trusted = manifest;
    change(bytes, trusted);
    if (update_checksum == FT_TRUE)
        finish_bridge_record(bytes);
    FT_ASSERT_EQ(expected, bridge.load_script_catalog(bytes.data(),
        static_cast<uint32_t>(bytes.size()), trusted));
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.load_script_catalog(original.data(),
        static_cast<uint32_t>(original.size()), manifest));
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 1U));
    return (1);
}

FT_TEST(test_card_game_script_bridge_load_catalog_wrong_magic)
{
    FT_ASSERT_EQ(1, check_rejected_catalog(
        [](std::vector<uint8_t> &bytes, uint64_t &)
    {
        bytes[0] = 0U;
        return ;
    }, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_script_bridge_load_catalog_unsupported_version)
{
    FT_ASSERT_EQ(1, check_rejected_catalog(
        [](std::vector<uint8_t> &bytes, uint64_t &)
    {
        bytes[4] = 2U;
        return ;
    }, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_script_bridge_load_catalog_zero_version)
{
    FT_ASSERT_EQ(1, check_rejected_catalog(
        [](std::vector<uint8_t> &bytes, uint64_t &)
    {
        bytes[4] = 0U;
        return ;
    }, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_script_bridge_load_catalog_checksum)
{
    FT_ASSERT_EQ(1, check_rejected_catalog(
        [](std::vector<uint8_t> &bytes, uint64_t &)
    {
        bytes.back() ^= 1U;
        return ;
    }, FT_ERR_INVALID_ARGUMENT, FT_FALSE));
    return (1);
}

FT_TEST(test_card_game_script_bridge_load_catalog_wrong_manifest)
{
    FT_ASSERT_EQ(1, check_rejected_catalog(
        [](std::vector<uint8_t> &, uint64_t &trusted)
    {
        trusted ^= 1U;
        return ;
    }, FT_ERR_CONFIGURATION));
    return (1);
}

FT_TEST(test_card_game_script_bridge_load_catalog_zero_program_size)
{
    FT_ASSERT_EQ(1, check_rejected_catalog(
        [](std::vector<uint8_t> &bytes, uint64_t &)
    {
        ft_bzero(bytes.data() + 16U, 4U);
        return ;
    }, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_script_bridge_load_catalog_short_record)
{
    FT_ASSERT_EQ(1, check_rejected_catalog(
        [](std::vector<uint8_t> &bytes, uint64_t &)
    {
        bytes.resize(27U);
        return ;
    }, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_script_bridge_load_catalog_short_program)
{
    FT_ASSERT_EQ(1, check_rejected_catalog(
        [](std::vector<uint8_t> &bytes, uint64_t &)
    {
        bytes.pop_back();
        return ;
    }, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

#endif
