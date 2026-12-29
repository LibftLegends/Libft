#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Scenario/scenario_file.hpp"
#include <cstring>
#include <string>

namespace
{
constexpr char HEADER[] = "version: 1\nname: tap\nseed: 42\nscene: menu\ntick_rate: 60\n"
    "content_version: 7\nticks: 2\n";
constexpr char ACTION[] = "  - { tick: 0, action: accept, state: pressed }\n";
constexpr char RELEASE[] = "  - { tick: 0, action: accept, state: released }\n";
constexpr char CHECK[] = "  - { tick: 0, entity: menu, property: clicked, minimum: true, maximum: true }\n";
constexpr ft_scenario_binding BINDINGS[] = {{"accept", 63U}, {"cancel", 0U}};
constexpr ft_scenario_property PROPERTIES[] = {
    {{"menu", "clicked"}, FT_INSPECTION_BOOLEAN},
    {{"menu", "count"}, FT_INSPECTION_UNSIGNED},
    {{"menu", "offset"}, FT_INSPECTION_SIGNED},
    {{"menu", "scale"}, FT_INSPECTION_REAL}
};
constexpr ft_scenario_schema MENU = {"menu", 60U, 7U, BINDINGS, 2U, PROPERTIES, 4U};

struct parsed_menu
{
    ft_scenario_storage storage;
    ft_scenario scenario;
    uint32_t line;
};

static std::string menu_text()
{
    return (std::string(HEADER) + "actions:\n" + ACTION + RELEASE + "expect:\n" + CHECK);
}

static int32_t parse(parsed_menu &menu, const std::string &text,
    const ft_scenario_schema &schema = MENU)
{
    return (development_parse_scenario(text.data(), text.size(), schema,
        menu.storage, menu.scenario, menu.line));
}

static int32_t changed(parsed_menu &menu, const char *before, const char *after)
{
    std::string text = menu_text();
    const auto position = text.find(before);

    if (position == std::string::npos)
        return (FT_ERR_NOT_FOUND);
    text.replace(position, std::strlen(before), after);
    return (parse(menu, text));
}

static int32_t bounds(parsed_menu &menu, const char *property, const char *lower,
    const char *upper)
{
    const std::string text = std::string(HEADER) + "actions: []\nexpect:\n"
        "  - {tick: 1, entity: menu, property: " + property + ", minimum: " + lower
        + ", maximum: " + upper + "}\n";

    return (parse(menu, text));
}

struct tap_probe
{
    uint32_t setups;
    uint32_t ticks;
    ft_bool clicked;
    int32_t setup_error;
    int32_t update_error;
};

static int32_t setup_menu(void *context, const char *scene,
    const ft_simulation_config &config) noexcept
{
    auto &probe = *static_cast<tap_probe *>(context);

    ++probe.setups;
    probe.ticks = 0U;
    probe.clicked = FT_FALSE;
    if (std::strcmp(scene, "menu") != 0 || config.content_version != 7U)
        return (FT_ERR_CONFIGURATION);
    return (probe.setup_error);
}

static int32_t update_menu(void *context, const ft_simulation_tick &tick) noexcept
{
    auto &probe = *static_cast<tap_probe *>(context);
    const uint64_t high = 1ULL << 63U;

    if (tick.index != probe.ticks || tick.actions.held != 0U)
        return (FT_ERR_INVALID_STATE);
    if (tick.index == 0U)
        probe.clicked = tick.actions.pressed == high && tick.actions.released == high;
    else if (tick.actions.pressed != 0U || tick.actions.released != 0U)
        return (FT_ERR_INVALID_STATE);
    ++probe.ticks;
    return (probe.update_error);
}

static int32_t read_menu(const void *context, const ft_inspection_query &query,
    ft_inspection_value &value) noexcept
{
    if (std::strcmp(query.entity, "menu") != 0 || std::strcmp(query.property, "clicked") != 0)
        return (FT_ERR_NOT_FOUND);
    value.kind = FT_INSPECTION_BOOLEAN;
    value.boolean_value = static_cast<const tap_probe *>(context)->clicked;
    return (FT_ERR_SUCCESS);
}

static ft_scenario_game menu_game(tap_probe &probe)
{
    ft_scenario_game game = {};

    game.context = &probe;
    game.setup = setup_menu;
    game.callbacks.update = update_menu;
    game.source = {read_menu, &probe};
    game.supported_actions = 1ULL << 63U;
    return (game);
}
}

FT_TEST(test_development_scenario_file_source_may_expire_before_run)
{
    parsed_menu menu = {};
    tap_probe probe = {};
    ft_scenario_result result = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, menu_text()));
    FT_ASSERT_EQ(0U, menu.line);
    FT_ASSERT(menu.scenario.name == menu.storage.name);
    FT_ASSERT_EQ(0, std::strcmp(menu.scenario.name, "tap"));
    FT_ASSERT(menu.scenario.actions == menu.storage.actions);
    FT_ASSERT(menu.scenario.checks == menu.storage.checks);
    FT_ASSERT_EQ(12U, menu.storage.check_lines[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_run_scenario(menu.scenario, menu_game(probe), result));
    FT_ASSERT_EQ(2U, result.completed_ticks);
    FT_ASSERT_EQ(1U, result.passed_checks);
    FT_ASSERT_EQ(FT_TRUE, probe.clicked);
    return (1);
}

FT_TEST(test_development_scenario_file_same_tick_tap_repeat_is_stable)
{
    parsed_menu menu = {};
    tap_probe probe = {};
    ft_scenario_result result = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, std::string(HEADER) + "actions:\n"
        + ACTION + ACTION + RELEASE + RELEASE + "expect:\n" + CHECK + CHECK));
    uint32_t index = 0U;
    while (index < 10U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, development_run_scenario(menu.scenario, menu_game(probe), result));
        FT_ASSERT_EQ(2U, result.passed_checks);
        FT_ASSERT_EQ(2U, probe.ticks);
        ++index;
    }
    FT_ASSERT_EQ(10U, probe.setups);
    return (1);
}

FT_TEST(test_development_scenario_file_retry_after_callback_errors)
{
    parsed_menu menu = {};
    tap_probe probe = {};
    ft_scenario_result result = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, menu_text()));
    probe.setup_error = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, development_run_scenario(menu.scenario, menu_game(probe), result));
    FT_ASSERT_EQ(0U, probe.ticks);
    probe.setup_error = FT_ERR_SUCCESS;
    probe.update_error = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, development_run_scenario(menu.scenario, menu_game(probe), result));
    FT_ASSERT_EQ(0U, result.completed_ticks);
    probe.update_error = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_run_scenario(menu.scenario, menu_game(probe), result));
    FT_ASSERT_EQ(3U, probe.setups);
    FT_ASSERT(result.failed_check == nullptr);
    return (1);
}

FT_TEST(test_development_scenario_file_failed_reload_keeps_borrowed_diagnostic)
{
    parsed_menu menu = {};
    tap_probe probe = {};
    ft_scenario_result result = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, changed(menu, "minimum: true, maximum: true",
        "minimum: false, maximum: false"));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_run_scenario(menu.scenario, menu_game(probe), result));
    FT_ASSERT(result.failed_check == menu.storage.checks);
    FT_ASSERT_EQ(FT_TRUE, result.actual.boolean_value);
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text()
        + "  - { tick: 1, entity: menu, property: missing, minimum: 0, maximum: 1 }\n"));
    FT_ASSERT_EQ(13U, menu.line);
    FT_ASSERT_EQ(1U, menu.scenario.check_count);
    FT_ASSERT_EQ(FT_FALSE, result.failed_check->maximum.boolean_value);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_run_scenario(menu.scenario, menu_game(probe), result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, menu_text()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_run_scenario(menu.scenario, menu_game(probe), result));
    return (1);
}

FT_TEST(test_development_scenario_file_empty_lists_and_shorter_reload)
{
    parsed_menu menu = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, menu_text()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, std::string(HEADER) + "expect: []\nactions: []"));
    FT_ASSERT_EQ(0U, menu.scenario.action_count);
    FT_ASSERT_EQ(0U, menu.scenario.check_count);
    FT_ASSERT_EQ(0U, menu.storage.check_lines[0]);
    FT_ASSERT_EQ(0U, menu.storage.actions[0].action_id);
    FT_ASSERT(menu.storage.checks[0].query.entity == nullptr);
    return (1);
}

FT_TEST(test_development_scenario_file_null_counted_and_binary_input)
{
    parsed_menu menu = {};
    std::string text = menu_text();

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, development_parse_scenario(nullptr, 1U,
        MENU, menu.storage, menu.scenario, menu.line));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, ""));
    text.push_back('\0');
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, text));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_parse_scenario(text.data(), text.size() - 1U,
        MENU, menu.storage, menu.scenario, menu.line));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "tap", "ta\tp"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "tap", "ta\rp"));
    return (1);
}

FT_TEST(test_development_scenario_file_byte_and_name_caps)
{
    parsed_menu menu = {};
    std::string text = menu_text();
    std::string name(FT_SCENARIO_NAME_BYTES - 1U, 'n');

    text.resize(FT_SCENARIO_FILE_BYTES, ' ');
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, text));
    text.push_back(' ');
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, parse(menu, text));
    FT_ASSERT_EQ(0U, menu.line);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, changed(menu, "tap", name.c_str()));
    name.push_back('a');
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "tap", name.c_str()));
    FT_ASSERT_EQ(2U, menu.line);
    FT_ASSERT_EQ(FT_SCENARIO_NAME_BYTES - 1U, std::strlen(menu.scenario.name));
    return (1);
}

FT_TEST(test_development_scenario_file_action_capacity_and_order)
{
    parsed_menu menu = {};
    std::string text = std::string(HEADER) + "expect: []\nactions:\n";
    ft_size_t count = 0U;

    while (count < FT_SCENARIO_FILE_ACTIONS)
    {
        text += ACTION;
        ++count;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, text));
    FT_ASSERT_EQ(FT_SCENARIO_FILE_ACTIONS, menu.scenario.action_count);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, parse(menu, text + ACTION));
    FT_ASSERT_EQ(FT_SCENARIO_FILE_ACTIONS, menu.scenario.action_count);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "tick: 0", "tick: 1"));
    FT_ASSERT_EQ(10U, menu.line);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "tick: 0", "tick: 2"));
    FT_ASSERT_EQ(9U, menu.line);
    return (1);
}

FT_TEST(test_development_scenario_file_check_capacity_and_order)
{
    parsed_menu menu = {};
    std::string text = std::string(HEADER) + "actions: []\nexpect:\n";
    ft_size_t count = 0U;

    while (count < FT_SCENARIO_FILE_CHECKS)
    {
        text += CHECK;
        ++count;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, text));
    FT_ASSERT_EQ(FT_SCENARIO_FILE_CHECKS, menu.scenario.check_count);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, parse(menu, text + CHECK));
    FT_ASSERT_EQ(FT_SCENARIO_FILE_CHECKS, menu.scenario.check_count);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, std::string(HEADER)
        + "actions: []\nexpect:\n  - {tick: 1, entity: menu, property: clicked,"
        " minimum: false, maximum: true}\n" + CHECK));
    FT_ASSERT_EQ(11U, menu.line);
    return (1);
}

FT_TEST(test_development_scenario_file_tick_and_seed_limits)
{
    parsed_menu menu = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, changed(menu, "seed: 42", "seed: 18446744073709551615"));
    FT_ASSERT_EQ(UINT64_MAX, menu.scenario.config.seed);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "seed: 42", "seed: 18446744073709551616"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "seed: 42", "seed: -1"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "seed: 42", "seed: 0x10"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "ticks: 2", "ticks: 0"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, changed(menu, "ticks: 2", "ticks: 1000000"));
    FT_ASSERT_EQ(FT_SCENARIO_FILE_TICKS, menu.scenario.ticks);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, changed(menu, "ticks: 2", "ticks: 1000001"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "tick_rate: 60", "tick_rate: 4294967296"));
    return (1);
}

FT_TEST(test_development_scenario_file_exact_signed_limits)
{
    parsed_menu menu = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, bounds(menu, "offset", "-9223372036854775808", "9223372036854775807"));
    FT_ASSERT_EQ(INT64_MIN, menu.scenario.checks[0].minimum.signed_value);
    FT_ASSERT_EQ(INT64_MAX, menu.scenario.checks[0].maximum.signed_value);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "offset", "-9223372036854775809", "0"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "offset", "0", "9223372036854775808"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "offset", "-1", "-2"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "offset", "0.5", "1"));
    return (1);
}

FT_TEST(test_development_scenario_file_exact_unsigned_limits)
{
    parsed_menu menu = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, bounds(menu, "count", "0", "18446744073709551615"));
    FT_ASSERT_EQ(0U, menu.scenario.checks[0].minimum.unsigned_value);
    FT_ASSERT_EQ(UINT64_MAX, menu.scenario.checks[0].maximum.unsigned_value);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "count", "0", "18446744073709551616"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "count", "-1", "3"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "count", "3", "2"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "count", "1e2", "200"));
    return (1);
}

FT_TEST(test_development_scenario_file_finite_real_ranges_only)
{
    parsed_menu menu = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, bounds(menu, "scale", "-1.0e-3", "7.0e2"));
    FT_ASSERT(menu.scenario.checks[0].minimum.real_value < 0.0);
    FT_ASSERT(menu.scenario.checks[0].maximum.real_value > 699.99);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "scale", "broken", "0"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "scale", "-inf", "0"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "scale", "0", "inf"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "scale", "nan", "nan"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "scale", "0", "1e9999"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "scale", "2", "1.999"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "scale", "0", "1m"));
    return (1);
}

FT_TEST(test_development_scenario_file_boolean_values_are_typed)
{
    parsed_menu menu = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, bounds(menu, "clicked", "false", "true"));
    FT_ASSERT_EQ(FT_FALSE, menu.scenario.checks[0].minimum.boolean_value);
    FT_ASSERT_EQ(FT_TRUE, menu.scenario.checks[0].maximum.boolean_value);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "clicked", "true", "false"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "clicked", "0", "1"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "clicked", "false", "TRUE"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bounds(menu, "clicked", "yes", "true"));
    return (1);
}

FT_TEST(test_development_scenario_file_rejects_bad_schema_without_writing)
{
    parsed_menu menu = {};
    ft_scenario_schema schema = MENU;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, menu_text()));
    schema.actions = nullptr;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    schema = MENU;
    schema.properties = nullptr;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    schema = MENU;
    schema.scene = nullptr;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    schema = MENU;
    schema.action_count = 65U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    schema = MENU;
    schema.property_count = FT_SCENARIO_FILE_CHECKS + 1U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    schema = MENU;
    schema.tick_rate = 0U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    schema.tick_rate = 1000000001U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    FT_ASSERT_EQ(0U, menu.line);
    FT_ASSERT_EQ(2U, menu.scenario.action_count);
    return (1);
}

FT_TEST(test_development_scenario_file_rejects_ambiguous_actions)
{
    parsed_menu menu = {};
    ft_scenario_binding names[] = {{"accept", 63U}, {"accept", 0U}};
    ft_scenario_schema schema = MENU;

    schema.actions = names;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    names[1] = {"cancel", 63U};
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    names[1] = {"cancel", 64U};
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    names[1] = {nullptr, 0U};
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    names[1] = {"", 0U};
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    names[1] = {"cancel", 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, menu_text(), schema));
    return (1);
}

FT_TEST(test_development_scenario_file_rejects_duplicate_queries_and_invalid_kind)
{
    parsed_menu menu = {};
    ft_scenario_property properties[] = {PROPERTIES[0], PROPERTIES[0]};
    ft_scenario_schema schema = MENU;

    schema.properties = properties;
    schema.property_count = 2U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    properties[1].query.entity = "other";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, menu_text(), schema));
    properties[1].kind = FT_INSPECTION_UNSET;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    properties[1] = {{nullptr, "clicked"}, FT_INSPECTION_BOOLEAN};
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    properties[1] = {{"menu", nullptr}, FT_INSPECTION_BOOLEAN};
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    return (1);
}

FT_TEST(test_development_scenario_file_config_mismatches_and_unknown_bindings)
{
    parsed_menu menu = {};

    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, changed(menu, "version: 1", "version: 2"));
    FT_ASSERT_EQ(1U, menu.line);
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, changed(menu, "scene: menu", "scene: room"));
    FT_ASSERT_EQ(4U, menu.line);
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, changed(menu, "tick_rate: 60", "tick_rate: 30"));
    FT_ASSERT_EQ(5U, menu.line);
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, changed(menu, "content_version: 7", "content_version: 8"));
    FT_ASSERT_EQ(6U, menu.line);
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, changed(menu, "accept", "reject"));
    FT_ASSERT_EQ(9U, menu.line);
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, changed(menu, "clicked", "missed"));
    FT_ASSERT_EQ(12U, menu.line);
    return (1);
}

FT_TEST(test_development_scenario_file_requires_all_root_fields_once)
{
    parsed_menu menu = {};
    const std::string source = menu_text();
    ft_size_t start = 0U;

    while (start < source.size())
    {
        const auto end = source.find('\n', start);
        FT_ASSERT(end != std::string::npos);
        if (source[start] != ' ')
        {
            const auto row = source.substr(start, end - start + 1U);

            FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, source + row));
            FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, source.substr(0U, start)
                + source.substr(end + 1U)));
        }
        start = end + 1U;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, source + "unused: 1"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, source + "no_separator"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, source + "bad field: 1"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "name: tap", " name: tap"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "name: tap", "name: 0bad"));
    return (1);
}

FT_TEST(test_development_scenario_file_requires_well_formed_sequences)
{
    parsed_menu menu = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, std::string(ACTION) + menu_text()));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, std::string(HEADER) + "actions:\nexpect: []"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu, std::string(HEADER) + "actions: []\nexpect:\n"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "actions:", "actions: []"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "expect:", "expect: {}"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "  - {", " - {"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "  - {", "  - "));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "pressed }", "pressed"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "pressed }", "pressed, }"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "action: accept,", ""));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "action: accept,", "action: ,"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "action: accept,", "action: accept, action: accept,"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "state: pressed", "state: held"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "state: pressed", "other: pressed"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "maximum: true", "minimum: true"));
    return (1);
}

FT_TEST(test_development_scenario_file_blank_lines_crlf_and_reordered_mapping)
{
    parsed_menu menu = {};
    std::string source = "expect:\r\n\r\n";
    source += "  - {maximum: true, property: clicked, tick: 0, minimum: true, entity: menu}\r\n";
    source += "   \r\n";
    source += CHECK;
    source += "actions:\r\n\r\n";
    source += ACTION;
    source += "\r\n";
    source += RELEASE;
    source += HEADER;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, source));
    FT_ASSERT_EQ(3U, menu.storage.check_lines[0]);
    FT_ASSERT_EQ(5U, menu.storage.check_lines[1]);
    FT_ASSERT_EQ(2U, menu.scenario.action_count);
    FT_ASSERT_EQ(2U, menu.scenario.check_count);
    return (1);
}

FT_TEST(test_development_scenario_file_external_action_support_checked_before_setup)
{
    parsed_menu menu = {};
    tap_probe probe = {};
    ft_scenario_result result = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, changed(menu, "accept", "cancel"));
    FT_ASSERT_EQ(0U, menu.scenario.actions[0].action_id);
    FT_ASSERT_EQ(63U, menu.scenario.actions[1].action_id);
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, development_run_scenario(menu.scenario, menu_game(probe), result));
    FT_ASSERT_EQ(0U, probe.setups);
    FT_ASSERT_EQ(0U, result.completed_ticks);
    return (1);
}

FT_TEST(test_development_scenario_file_invalid_metadata_numbers)
{
    parsed_menu menu = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "version: 1", "version: -1"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "content_version: 7", "content_version: 7.0"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "ticks: 2", "ticks: 2ticks"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "tick: 0", "tick: -1"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "action: accept", "action: -no"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "entity: menu", "entity: menu!"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "clicked", "clicked?"));
    return (1);
}

FT_TEST(test_development_scenario_file_empty_schema_and_extended_identifiers)
{
    parsed_menu menu = {};
    const ft_scenario_schema empty = {"menu", 60U, 7U, nullptr, 0U, nullptr, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, std::string(HEADER) + "actions: []\nexpect: []\n", empty));
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), empty));
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu,
        std::string(HEADER) + "actions: []\nexpect:\n" + CHECK, empty));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, changed(menu, "name: tap", "name: _Menu.Tap-9"));
    FT_ASSERT_EQ(0, std::strcmp(menu.scenario.name, "_Menu.Tap-9"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "name: tap", "name: tap{"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "version: 1", "version: 1x"));
    return (1);
}

FT_TEST(test_development_scenario_file_malformed_check_mapping)
{
    parsed_menu menu = {};
    const char *invalid[] = {
        "", "{", "tick: 0}", "{tick: 0", "{broken}", "{tick: , entity: menu}",
        "{extra: 0}", "{tick: 0, tick: 1}", "{tick: 0, entity: menu}",
        "{tick: 0, entity: menu, property: clicked, minimum: true, maximum: true,}",
        "{tick: 0, entity: menu, property: clicked, minimum: true, maximum: true, extra: 0}"
    };
    ft_size_t index = 0U;

    while (index < sizeof(invalid) / sizeof(invalid[0]))
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, parse(menu,
            std::string(HEADER) + "actions: []\nexpect:\n  - " + invalid[index] + "\n"));
        FT_ASSERT_EQ(10U, menu.line);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "tick: 0, entity", "tick: -1, entity"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "tick: 0, entity", "tick: 2, entity"));
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, changed(menu, "entity: menu", "entity: player"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "  - { tick: 0, action: accept, state: pressed }",
        "  - {broken}"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, ACTION, "  - \n"));
    return (1);
}

FT_TEST(test_development_scenario_file_rejects_empty_sections_and_unsupported_property_kind)
{
    parsed_menu menu = {};
    ft_scenario_property property = PROPERTIES[0];
    ft_scenario_schema schema = MENU;

    schema.properties = &property;
    schema.property_count = 1U;
    property.kind = static_cast<ft_inspection_kind>(255U);
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, parse(menu, menu_text(), schema));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "seed: 42", "seed: "));
    FT_ASSERT_EQ(3U, menu.line);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "tick: 0", "tick: "));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, changed(menu, "minimum: true", "minimum: "));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, parse(menu, "\n\n" + menu_text() + "\n"));
    FT_ASSERT_EQ(14U, menu.storage.check_lines[0]);
    return (1);
}
