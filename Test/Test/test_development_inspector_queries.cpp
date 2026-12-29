#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Inspector/inspector.hpp"
#include "../../Modules/Core/Basic/basic.hpp"
#include <limits>

static int32_t idle_tick(void *, const ft_simulation_tick &) noexcept
{
    return (FT_ERR_SUCCESS);
}

static int32_t read_property(const void *context, const ft_inspection_query &query,
    ft_inspection_value &value) noexcept
{
    if (ft_strcmp(query.entity, "player") != 0 || ft_strcmp(query.property, "score") != 0)
        return (FT_ERR_NOT_FOUND);
    if (value.kind != FT_INSPECTION_UNSET)
        return (FT_ERR_INVALID_STATE);
    if (context == nullptr)
    {
        value.kind = FT_INSPECTION_SIGNED;
        value.signed_value = 5;
        return (FT_ERR_IO);
    }
    value = *static_cast<const ft_inspection_value *>(context);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_development_inspector_queries_full_precision_and_metadata)
{
    ft_inspection_value value = {};
    const ft_inspection_source source = {read_property, &value};
    const ft_inspection_query query = {"player", "score"};
    ft_inspection_sample sample = {};
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};

    callbacks.update = idle_tick;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({120U, UINT64_MAX, 17U}, callbacks, nullptr));
    value.kind = FT_INSPECTION_UNSIGNED;
    value.unsigned_value = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_inspect(simulation, source, query, sample));
    FT_ASSERT_EQ(FT_INSPECTION_VERSION, sample.version);
    FT_ASSERT_EQ(0U, sample.completed_ticks);
    FT_ASSERT_EQ(120U, sample.config.tick_rate);
    FT_ASSERT_EQ(UINT64_MAX, sample.config.seed);
    FT_ASSERT_EQ(17U, sample.config.content_version);
    FT_ASSERT_EQ(FT_INSPECTION_UNSIGNED, sample.value.kind);
    FT_ASSERT_EQ(UINT64_MAX, sample.value.unsigned_value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    value = {};
    value.kind = FT_INSPECTION_SIGNED;
    value.signed_value = INT64_MIN;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_inspect(simulation, source, query, sample));
    FT_ASSERT_EQ(1U, sample.completed_ticks);
    FT_ASSERT_EQ(INT64_MIN, sample.value.signed_value);
    value = {};
    value.kind = FT_INSPECTION_BOOLEAN;
    value.boolean_value = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_inspect(simulation, source, query, sample));
    FT_ASSERT_EQ(FT_TRUE, sample.value.boolean_value);
    value = {};
    value.kind = FT_INSPECTION_REAL;
    value.real_value = -4.5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_inspect(simulation, source, query, sample));
    FT_ASSERT_DOUBLE_EQ(-4.5, sample.value.real_value);
    return (1);
}

FT_TEST(test_development_inspector_queries_invalid_or_failed_reads_preserve_output)
{
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    ft_inspection_value value = {};
    const ft_inspection_source source = {read_property, &value};
    const ft_inspection_query query = {"player", "score"};
    ft_inspection_sample sample = {};

    callbacks.update = idle_tick;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({1U, 2U, 3U}, callbacks, nullptr));
    sample.version = 45U;
    sample.completed_ticks = 46U;
    sample.value.signed_value = 47;
    const ft_inspection_query invalid[] = {
        {nullptr, "score"}, {"", "score"}, {"player", nullptr}, {"player", ""}
    };
    ft_size_t index = 0U;

    while (index < sizeof(invalid) / sizeof(invalid[0]))
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_inspect(simulation, source,
            invalid[index], sample));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_inspect(simulation, {}, query, sample));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_inspect(simulation, source, {"enemy", "score"}, sample));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_inspect(simulation, source, {"player", "id"}, sample));
    FT_ASSERT_EQ(FT_ERR_IO, development_inspect(simulation, {read_property, nullptr}, query, sample));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_inspect(simulation, source, query, sample));
    value.kind = static_cast<ft_inspection_kind>(255U);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_inspect(simulation, source, query, sample));
    value.kind = FT_INSPECTION_BOOLEAN;
    value.boolean_value = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_inspect(simulation, source, query, sample));
    value.kind = FT_INSPECTION_REAL;
    value.real_value = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_inspect(simulation, source, query, sample));
    value.real_value = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_inspect(simulation, source, query, sample));
    FT_ASSERT_EQ(45U, sample.version);
    FT_ASSERT_EQ(46U, sample.completed_ticks);
    FT_ASSERT_EQ(47, sample.value.signed_value);
    return (1);
}
