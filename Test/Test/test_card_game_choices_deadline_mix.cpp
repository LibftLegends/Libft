#include "../test_internal.hpp"
#include "../../Modules/CardGame/card_game.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// In opening order, m is a manual choice, d is due now, f is due later
// and n has no deadline. The players alternate even when choices resolve.
static int32_t check_choice_deadlines(const char *states)
{
    card_game_choice_ledger ledger;
    card_game_choice_ledger restored;
    card_game_choice choice{};
    uint8_t wire[12U + 4U * FT_CARD_GAME_CHOICE_RECORD_BYTES];
    uint32_t ids[4];
    uint32_t pending[2] = {};
    uint32_t due = 0U;
    uint32_t size;
    uint32_t count;
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.initialize());
    while (index < 4U)
    {
        uint64_t deadline = 50U;
        if (states[index] == 'n')
            deadline = 0U;
        if (states[index] == 'f')
            deadline = 51U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.open(index % 2U,
            CARD_GAME_CHOICE_MODE, deadline, 10U, &ids[index]));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.add_option(ids[index],
            {20U, index, 1U}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.add_option(ids[index],
            {10U, index, 2U}));
        if (states[index] == 'm')
            FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.choose(ids[index],
                index % 2U, 20U, 49U));
        else if (states[index] == 'd')
            ++due;
        else
            ++pending[index % 2U];
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.serialize(wire, sizeof(wire), &size));
    FT_ASSERT_EQ(sizeof(wire), size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.deserialize(wire, size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.resolve_expired(49U, &count));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.resolve_expired(50U, &count));
    FT_ASSERT_EQ(due, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.resolve_expired(50U, &count));
    FT_ASSERT_EQ(0U, count);
    uint32_t player = 0U;
    while (player < 2U)
    {
        std::vector<card_game_pending_choice_view> views;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.pending_count_for_player(player, &count));
        FT_ASSERT_EQ(pending[player], count);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.query_pending_for_player(player, views));
        FT_ASSERT_EQ(count, views.size());
        index = player;
        uint32_t position = 0U;
        while (index < 4U)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.get(ids[index], &choice));
            FT_ASSERT_EQ(player, choice.player_id);
            if (states[index] == 'n' || states[index] == 'f')
            {
                FT_ASSERT_EQ(FT_FALSE, choice.resolved);
                FT_ASSERT_EQ(0U, choice.selected_option_id);
                FT_ASSERT(position < views.size());
                FT_ASSERT_EQ(ids[index], views[position].choice_id);
                FT_ASSERT_EQ(2U, views[position].option_count);
                FT_ASSERT_EQ(index, views[position].options[1].value_a);
                ++position;
            }
            else
            {
                FT_ASSERT_EQ(FT_TRUE, choice.resolved);
                if (states[index] == 'm')
                    FT_ASSERT_EQ(20U, choice.selected_option_id);
                else
                    FT_ASSERT_EQ(10U, choice.selected_option_id);
            }
            index += 2U;
        }
        ++player;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.resolve_all_pending_to_default(&count));
    FT_ASSERT_EQ(pending[0] + pending[1], count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.pending_count(&count));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ledger.pending_count(&count));
    FT_ASSERT_EQ(due + pending[0] + pending[1], count);
    return (1);
}

FT_TEST(test_card_game_choices_deadline_mix_mmmm)
{
    return (check_choice_deadlines("mmmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmmd)
{
    return (check_choice_deadlines("mmmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmmf)
{
    return (check_choice_deadlines("mmmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmmn)
{
    return (check_choice_deadlines("mmmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmdm)
{
    return (check_choice_deadlines("mmdm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmdd)
{
    return (check_choice_deadlines("mmdd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmdf)
{
    return (check_choice_deadlines("mmdf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmdn)
{
    return (check_choice_deadlines("mmdn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmfm)
{
    return (check_choice_deadlines("mmfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmfd)
{
    return (check_choice_deadlines("mmfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmff)
{
    return (check_choice_deadlines("mmff"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmfn)
{
    return (check_choice_deadlines("mmfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmnm)
{
    return (check_choice_deadlines("mmnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmnd)
{
    return (check_choice_deadlines("mmnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmnf)
{
    return (check_choice_deadlines("mmnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mmnn)
{
    return (check_choice_deadlines("mmnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdmm)
{
    return (check_choice_deadlines("mdmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdmd)
{
    return (check_choice_deadlines("mdmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdmf)
{
    return (check_choice_deadlines("mdmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdmn)
{
    return (check_choice_deadlines("mdmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mddm)
{
    return (check_choice_deadlines("mddm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mddd)
{
    return (check_choice_deadlines("mddd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mddf)
{
    return (check_choice_deadlines("mddf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mddn)
{
    return (check_choice_deadlines("mddn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdfm)
{
    return (check_choice_deadlines("mdfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdfd)
{
    return (check_choice_deadlines("mdfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdff)
{
    return (check_choice_deadlines("mdff"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdfn)
{
    return (check_choice_deadlines("mdfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdnm)
{
    return (check_choice_deadlines("mdnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdnd)
{
    return (check_choice_deadlines("mdnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdnf)
{
    return (check_choice_deadlines("mdnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mdnn)
{
    return (check_choice_deadlines("mdnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfmm)
{
    return (check_choice_deadlines("mfmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfmd)
{
    return (check_choice_deadlines("mfmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfmf)
{
    return (check_choice_deadlines("mfmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfmn)
{
    return (check_choice_deadlines("mfmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfdm)
{
    return (check_choice_deadlines("mfdm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfdd)
{
    return (check_choice_deadlines("mfdd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfdf)
{
    return (check_choice_deadlines("mfdf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfdn)
{
    return (check_choice_deadlines("mfdn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mffm)
{
    return (check_choice_deadlines("mffm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mffd)
{
    return (check_choice_deadlines("mffd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfff)
{
    return (check_choice_deadlines("mfff"));
}

FT_TEST(test_card_game_choices_deadline_mix_mffn)
{
    return (check_choice_deadlines("mffn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfnm)
{
    return (check_choice_deadlines("mfnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfnd)
{
    return (check_choice_deadlines("mfnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfnf)
{
    return (check_choice_deadlines("mfnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mfnn)
{
    return (check_choice_deadlines("mfnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnmm)
{
    return (check_choice_deadlines("mnmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnmd)
{
    return (check_choice_deadlines("mnmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnmf)
{
    return (check_choice_deadlines("mnmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnmn)
{
    return (check_choice_deadlines("mnmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mndm)
{
    return (check_choice_deadlines("mndm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mndd)
{
    return (check_choice_deadlines("mndd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mndf)
{
    return (check_choice_deadlines("mndf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mndn)
{
    return (check_choice_deadlines("mndn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnfm)
{
    return (check_choice_deadlines("mnfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnfd)
{
    return (check_choice_deadlines("mnfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnff)
{
    return (check_choice_deadlines("mnff"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnfn)
{
    return (check_choice_deadlines("mnfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnnm)
{
    return (check_choice_deadlines("mnnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnnd)
{
    return (check_choice_deadlines("mnnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnnf)
{
    return (check_choice_deadlines("mnnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_mnnn)
{
    return (check_choice_deadlines("mnnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmmm)
{
    return (check_choice_deadlines("dmmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmmd)
{
    return (check_choice_deadlines("dmmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmmf)
{
    return (check_choice_deadlines("dmmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmmn)
{
    return (check_choice_deadlines("dmmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmdm)
{
    return (check_choice_deadlines("dmdm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmdd)
{
    return (check_choice_deadlines("dmdd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmdf)
{
    return (check_choice_deadlines("dmdf"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmdn)
{
    return (check_choice_deadlines("dmdn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmfm)
{
    return (check_choice_deadlines("dmfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmfd)
{
    return (check_choice_deadlines("dmfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmff)
{
    return (check_choice_deadlines("dmff"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmfn)
{
    return (check_choice_deadlines("dmfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmnm)
{
    return (check_choice_deadlines("dmnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmnd)
{
    return (check_choice_deadlines("dmnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmnf)
{
    return (check_choice_deadlines("dmnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_dmnn)
{
    return (check_choice_deadlines("dmnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddmm)
{
    return (check_choice_deadlines("ddmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddmd)
{
    return (check_choice_deadlines("ddmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddmf)
{
    return (check_choice_deadlines("ddmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddmn)
{
    return (check_choice_deadlines("ddmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dddm)
{
    return (check_choice_deadlines("dddm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dddd)
{
    return (check_choice_deadlines("dddd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dddf)
{
    return (check_choice_deadlines("dddf"));
}

FT_TEST(test_card_game_choices_deadline_mix_dddn)
{
    return (check_choice_deadlines("dddn"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddfm)
{
    return (check_choice_deadlines("ddfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddfd)
{
    return (check_choice_deadlines("ddfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddff)
{
    return (check_choice_deadlines("ddff"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddfn)
{
    return (check_choice_deadlines("ddfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddnm)
{
    return (check_choice_deadlines("ddnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddnd)
{
    return (check_choice_deadlines("ddnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddnf)
{
    return (check_choice_deadlines("ddnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_ddnn)
{
    return (check_choice_deadlines("ddnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfmm)
{
    return (check_choice_deadlines("dfmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfmd)
{
    return (check_choice_deadlines("dfmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfmf)
{
    return (check_choice_deadlines("dfmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfmn)
{
    return (check_choice_deadlines("dfmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfdm)
{
    return (check_choice_deadlines("dfdm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfdd)
{
    return (check_choice_deadlines("dfdd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfdf)
{
    return (check_choice_deadlines("dfdf"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfdn)
{
    return (check_choice_deadlines("dfdn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dffm)
{
    return (check_choice_deadlines("dffm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dffd)
{
    return (check_choice_deadlines("dffd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfff)
{
    return (check_choice_deadlines("dfff"));
}

FT_TEST(test_card_game_choices_deadline_mix_dffn)
{
    return (check_choice_deadlines("dffn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfnm)
{
    return (check_choice_deadlines("dfnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfnd)
{
    return (check_choice_deadlines("dfnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfnf)
{
    return (check_choice_deadlines("dfnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_dfnn)
{
    return (check_choice_deadlines("dfnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnmm)
{
    return (check_choice_deadlines("dnmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnmd)
{
    return (check_choice_deadlines("dnmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnmf)
{
    return (check_choice_deadlines("dnmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnmn)
{
    return (check_choice_deadlines("dnmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dndm)
{
    return (check_choice_deadlines("dndm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dndd)
{
    return (check_choice_deadlines("dndd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dndf)
{
    return (check_choice_deadlines("dndf"));
}

FT_TEST(test_card_game_choices_deadline_mix_dndn)
{
    return (check_choice_deadlines("dndn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnfm)
{
    return (check_choice_deadlines("dnfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnfd)
{
    return (check_choice_deadlines("dnfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnff)
{
    return (check_choice_deadlines("dnff"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnfn)
{
    return (check_choice_deadlines("dnfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnnm)
{
    return (check_choice_deadlines("dnnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnnd)
{
    return (check_choice_deadlines("dnnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnnf)
{
    return (check_choice_deadlines("dnnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_dnnn)
{
    return (check_choice_deadlines("dnnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmmm)
{
    return (check_choice_deadlines("fmmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmmd)
{
    return (check_choice_deadlines("fmmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmmf)
{
    return (check_choice_deadlines("fmmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmmn)
{
    return (check_choice_deadlines("fmmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmdm)
{
    return (check_choice_deadlines("fmdm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmdd)
{
    return (check_choice_deadlines("fmdd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmdf)
{
    return (check_choice_deadlines("fmdf"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmdn)
{
    return (check_choice_deadlines("fmdn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmfm)
{
    return (check_choice_deadlines("fmfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmfd)
{
    return (check_choice_deadlines("fmfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmff)
{
    return (check_choice_deadlines("fmff"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmfn)
{
    return (check_choice_deadlines("fmfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmnm)
{
    return (check_choice_deadlines("fmnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmnd)
{
    return (check_choice_deadlines("fmnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmnf)
{
    return (check_choice_deadlines("fmnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_fmnn)
{
    return (check_choice_deadlines("fmnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdmm)
{
    return (check_choice_deadlines("fdmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdmd)
{
    return (check_choice_deadlines("fdmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdmf)
{
    return (check_choice_deadlines("fdmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdmn)
{
    return (check_choice_deadlines("fdmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fddm)
{
    return (check_choice_deadlines("fddm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fddd)
{
    return (check_choice_deadlines("fddd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fddf)
{
    return (check_choice_deadlines("fddf"));
}

FT_TEST(test_card_game_choices_deadline_mix_fddn)
{
    return (check_choice_deadlines("fddn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdfm)
{
    return (check_choice_deadlines("fdfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdfd)
{
    return (check_choice_deadlines("fdfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdff)
{
    return (check_choice_deadlines("fdff"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdfn)
{
    return (check_choice_deadlines("fdfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdnm)
{
    return (check_choice_deadlines("fdnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdnd)
{
    return (check_choice_deadlines("fdnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdnf)
{
    return (check_choice_deadlines("fdnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_fdnn)
{
    return (check_choice_deadlines("fdnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffmm)
{
    return (check_choice_deadlines("ffmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffmd)
{
    return (check_choice_deadlines("ffmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffmf)
{
    return (check_choice_deadlines("ffmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffmn)
{
    return (check_choice_deadlines("ffmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffdm)
{
    return (check_choice_deadlines("ffdm"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffdd)
{
    return (check_choice_deadlines("ffdd"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffdf)
{
    return (check_choice_deadlines("ffdf"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffdn)
{
    return (check_choice_deadlines("ffdn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fffm)
{
    return (check_choice_deadlines("fffm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fffd)
{
    return (check_choice_deadlines("fffd"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffff)
{
    return (check_choice_deadlines("ffff"));
}

FT_TEST(test_card_game_choices_deadline_mix_fffn)
{
    return (check_choice_deadlines("fffn"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffnm)
{
    return (check_choice_deadlines("ffnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffnd)
{
    return (check_choice_deadlines("ffnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffnf)
{
    return (check_choice_deadlines("ffnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_ffnn)
{
    return (check_choice_deadlines("ffnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnmm)
{
    return (check_choice_deadlines("fnmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnmd)
{
    return (check_choice_deadlines("fnmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnmf)
{
    return (check_choice_deadlines("fnmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnmn)
{
    return (check_choice_deadlines("fnmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fndm)
{
    return (check_choice_deadlines("fndm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fndd)
{
    return (check_choice_deadlines("fndd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fndf)
{
    return (check_choice_deadlines("fndf"));
}

FT_TEST(test_card_game_choices_deadline_mix_fndn)
{
    return (check_choice_deadlines("fndn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnfm)
{
    return (check_choice_deadlines("fnfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnfd)
{
    return (check_choice_deadlines("fnfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnff)
{
    return (check_choice_deadlines("fnff"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnfn)
{
    return (check_choice_deadlines("fnfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnnm)
{
    return (check_choice_deadlines("fnnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnnd)
{
    return (check_choice_deadlines("fnnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnnf)
{
    return (check_choice_deadlines("fnnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_fnnn)
{
    return (check_choice_deadlines("fnnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmmm)
{
    return (check_choice_deadlines("nmmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmmd)
{
    return (check_choice_deadlines("nmmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmmf)
{
    return (check_choice_deadlines("nmmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmmn)
{
    return (check_choice_deadlines("nmmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmdm)
{
    return (check_choice_deadlines("nmdm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmdd)
{
    return (check_choice_deadlines("nmdd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmdf)
{
    return (check_choice_deadlines("nmdf"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmdn)
{
    return (check_choice_deadlines("nmdn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmfm)
{
    return (check_choice_deadlines("nmfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmfd)
{
    return (check_choice_deadlines("nmfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmff)
{
    return (check_choice_deadlines("nmff"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmfn)
{
    return (check_choice_deadlines("nmfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmnm)
{
    return (check_choice_deadlines("nmnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmnd)
{
    return (check_choice_deadlines("nmnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmnf)
{
    return (check_choice_deadlines("nmnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_nmnn)
{
    return (check_choice_deadlines("nmnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndmm)
{
    return (check_choice_deadlines("ndmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndmd)
{
    return (check_choice_deadlines("ndmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndmf)
{
    return (check_choice_deadlines("ndmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndmn)
{
    return (check_choice_deadlines("ndmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nddm)
{
    return (check_choice_deadlines("nddm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nddd)
{
    return (check_choice_deadlines("nddd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nddf)
{
    return (check_choice_deadlines("nddf"));
}

FT_TEST(test_card_game_choices_deadline_mix_nddn)
{
    return (check_choice_deadlines("nddn"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndfm)
{
    return (check_choice_deadlines("ndfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndfd)
{
    return (check_choice_deadlines("ndfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndff)
{
    return (check_choice_deadlines("ndff"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndfn)
{
    return (check_choice_deadlines("ndfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndnm)
{
    return (check_choice_deadlines("ndnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndnd)
{
    return (check_choice_deadlines("ndnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndnf)
{
    return (check_choice_deadlines("ndnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_ndnn)
{
    return (check_choice_deadlines("ndnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfmm)
{
    return (check_choice_deadlines("nfmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfmd)
{
    return (check_choice_deadlines("nfmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfmf)
{
    return (check_choice_deadlines("nfmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfmn)
{
    return (check_choice_deadlines("nfmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfdm)
{
    return (check_choice_deadlines("nfdm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfdd)
{
    return (check_choice_deadlines("nfdd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfdf)
{
    return (check_choice_deadlines("nfdf"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfdn)
{
    return (check_choice_deadlines("nfdn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nffm)
{
    return (check_choice_deadlines("nffm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nffd)
{
    return (check_choice_deadlines("nffd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfff)
{
    return (check_choice_deadlines("nfff"));
}

FT_TEST(test_card_game_choices_deadline_mix_nffn)
{
    return (check_choice_deadlines("nffn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfnm)
{
    return (check_choice_deadlines("nfnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfnd)
{
    return (check_choice_deadlines("nfnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfnf)
{
    return (check_choice_deadlines("nfnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_nfnn)
{
    return (check_choice_deadlines("nfnn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnmm)
{
    return (check_choice_deadlines("nnmm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnmd)
{
    return (check_choice_deadlines("nnmd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnmf)
{
    return (check_choice_deadlines("nnmf"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnmn)
{
    return (check_choice_deadlines("nnmn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nndm)
{
    return (check_choice_deadlines("nndm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nndd)
{
    return (check_choice_deadlines("nndd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nndf)
{
    return (check_choice_deadlines("nndf"));
}

FT_TEST(test_card_game_choices_deadline_mix_nndn)
{
    return (check_choice_deadlines("nndn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnfm)
{
    return (check_choice_deadlines("nnfm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnfd)
{
    return (check_choice_deadlines("nnfd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnff)
{
    return (check_choice_deadlines("nnff"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnfn)
{
    return (check_choice_deadlines("nnfn"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnnm)
{
    return (check_choice_deadlines("nnnm"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnnd)
{
    return (check_choice_deadlines("nnnd"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnnf)
{
    return (check_choice_deadlines("nnnf"));
}

FT_TEST(test_card_game_choices_deadline_mix_nnnn)
{
    return (check_choice_deadlines("nnnn"));
}
