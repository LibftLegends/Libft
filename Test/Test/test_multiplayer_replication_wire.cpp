#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Multiplayer/Replication/replication.hpp"

FT_TEST(test_multiplayer_replication_encode_id)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    snapshot.id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(91U, written);
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(0U, bytes[32]);
    FT_ASSERT_EQ(0U, bytes[47]);
    return (1);
}

FT_TEST(test_multiplayer_replication_encode_tick)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    snapshot.tick = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(91U, written);
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(0U, bytes[32]);
    FT_ASSERT_EQ(0U, bytes[47]);
    return (1);
}

FT_TEST(test_multiplayer_replication_encode_foreign)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    base.id = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(91U, written);
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(0U, bytes[32]);
    FT_ASSERT_EQ(0U, bytes[47]);
    return (1);
}

FT_TEST(test_multiplayer_replication_encode_empty)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    base.tick = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(91U, written);
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(0U, bytes[32]);
    FT_ASSERT_EQ(0U, bytes[47]);
    return (1);
}

FT_TEST(test_multiplayer_replication_encode_same)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    base.tick = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(91U, written);
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(0U, bytes[32]);
    FT_ASSERT_EQ(0U, bytes[47]);
    return (1);
}

FT_TEST(test_multiplayer_replication_encode_older)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    base.tick = 4U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(91U, written);
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(0U, bytes[32]);
    FT_ASSERT_EQ(0U, bytes[47]);
    return (1);
}

FT_TEST(test_multiplayer_replication_encode_null)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_encode(&base, snapshot, nullptr, 48U, written));
    FT_ASSERT_EQ(91U, written);
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(0U, bytes[32]);
    FT_ASSERT_EQ(0U, bytes[47]);
    return (1);
}

FT_TEST(test_multiplayer_replication_encode_short)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, replica_encode(&base, snapshot, bytes, 47U, written));
    FT_ASSERT_EQ(91U, written);
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(0U, bytes[32]);
    FT_ASSERT_EQ(0U, bytes[47]);
    return (1);
}

FT_TEST(test_multiplayer_replication_encode_short_full)
{
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, replica_encode(nullptr, snapshot, bytes, 543U, written));
    FT_ASSERT_EQ(91U, written);
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(0U, bytes[32]);
    FT_ASSERT_EQ(0U, bytes[47]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_null)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, nullptr, written));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_short)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, bytes, 31U));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_partial)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, bytes, 47U));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_extra)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, bytes, 56U));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_oversize)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, bytes, 552U));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_mask)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    bytes[24] = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_missing)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    bytes[31] = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_invalid_full)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    bytes[8] = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_zero_id)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    bytes[0] = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_zero_tick)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    bytes[16] = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_foreign)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    bytes[0] = 7U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_gap)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    bytes[8] = 8U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_duplicate)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    bytes[16] = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_apply_old)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    bytes[16] = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(1U, base.id);
    FT_ASSERT_EQ(2U, base.tick);
    FT_ASSERT_EQ(0U, base.fields[0]);
    FT_ASSERT_EQ(0U, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    return (1);
}

FT_TEST(test_multiplayer_replication_wire)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(48U, written);
    FT_ASSERT_EQ(1U, bytes[0]);
    FT_ASSERT_EQ(2U, bytes[8]);
    FT_ASSERT_EQ(3U, bytes[16]);
    FT_ASSERT_EQ(1U, bytes[24]);
    FT_ASSERT_EQ(128U, bytes[31]);
    uint32_t index = 0U;
    while (index < 8U)
    {
        FT_ASSERT_EQ(index + 1U, bytes[32U + index]);
        FT_ASSERT_EQ(255U, bytes[40U + index]);
        ++index;
    }
    FT_ASSERT_EQ(0U, bytes[48]);
    return (1);
}

FT_TEST(test_multiplayer_replication_recover)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    base = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(nullptr, snapshot, bytes, 544U, written));
    FT_ASSERT_EQ(544U, written);
    ft_size_t length = 0U;
    while (length < written)
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, replica_apply(base, bytes, length));
        FT_ASSERT_EQ(0U, base.id);
        FT_ASSERT_EQ(0U, base.fields[0]);
        ++length;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(3U, base.tick);
    FT_ASSERT_EQ(UINT64_MAX, base.fields[63]);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_apply(base, bytes, written));
    snapshot.tick = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    FT_ASSERT_EQ(32U, written);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(UINT64_MAX, base.tick);
    return (1);
}

FT_TEST(test_multiplayer_replication_unbound)
{
    ft_replica base = {1U, 2U, {}};
    ft_replica snapshot = {1U, 3U, {}};
    uint8_t bytes[552] = {};
    ft_size_t written = 91U;
    bytes[0] = 77U;
    snapshot.fields[0] = 0x0807060504030201ULL;
    snapshot.fields[63] = UINT64_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, replica_encode(&base, snapshot, bytes, 48U, written));
    base.id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, replica_apply(base, bytes, written));
    FT_ASSERT_EQ(0U, base.id);
    return (1);
}
