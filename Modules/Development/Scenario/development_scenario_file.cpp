#include "scenario_file.hpp"
#include <charconv>
#include <cmath>
#include <cstring>
#include <string_view>

namespace
{
using span = std::string_view;

static span trim(span text) noexcept
{
    while (!text.empty() && text.front() == ' ')
        text.remove_prefix(1U);
    while (!text.empty() && text.back() == ' ')
        text.remove_suffix(1U);
    return (text);
}

static ft_bool identifier(span name) noexcept
{
    if (name.empty() || name.size() >= FT_SCENARIO_NAME_BYTES)
        return (FT_FALSE);
    ft_size_t index = 0U;

    while (index < name.size())
    {
        const char letter = name[index];

        if (!(letter >= 'a' && letter <= 'z') && !(letter >= 'A' && letter <= 'Z')
            && letter != '_' && (index == 0U || (!(letter >= '0' && letter <= '9')
                && letter != '.' && letter != '-')))
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

static ft_bool valid_name(const char *text) noexcept
{
    return (text != nullptr && identifier(text));
}

static ft_bool valid_schema(const ft_scenario_schema &schema) noexcept
{
    if (!valid_name(schema.scene) || schema.tick_rate == 0U
        || schema.tick_rate > FT_SIMULATION_SECOND || schema.action_count > 64U
        || schema.property_count > FT_SCENARIO_FILE_CHECKS
        || (schema.action_count && !schema.actions)
        || (schema.property_count && !schema.properties))
        return (FT_FALSE);
    ft_size_t index = 0U;

    while (index < schema.action_count)
    {
        const auto &binding = schema.actions[index];
        ft_size_t other = 0U;

        if (!valid_name(binding.name) || binding.action_id >= 64U)
            return (FT_FALSE);
        while (other < index)
        {
            if (binding.action_id == schema.actions[other].action_id
                || span(binding.name) == schema.actions[other].name)
                return (FT_FALSE);
            ++other;
        }
        ++index;
    }
    index = 0U;
    while (index < schema.property_count)
    {
        const auto &property = schema.properties[index];
        ft_size_t other = 0U;

        if (!valid_name(property.query.entity) || !valid_name(property.query.property)
            || property.kind < FT_INSPECTION_SIGNED || property.kind > FT_INSPECTION_BOOLEAN)
            return (FT_FALSE);
        while (other < index)
        {
            const auto &query = schema.properties[other].query;

            if (span(query.entity) == property.query.entity
                && span(query.property) == property.query.property)
                return (FT_FALSE);
            ++other;
        }
        ++index;
    }
    return (FT_TRUE);
}

template <typename Number>
static ft_bool number(span text, Number &value) noexcept
{
    // The root and record readers reject empty values before conversion.
    const char *end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);

    return (parsed.ec == std::errc{} && parsed.ptr == end);
}

static ft_bool limits(span lower, span upper, ft_inspection_kind kind,
    ft_scenario_check &check) noexcept
{
    ft_inspection_value &minimum = check.minimum;
    ft_inspection_value &maximum = check.maximum;

    minimum.kind = kind;
    maximum.kind = kind;
    if (kind == FT_INSPECTION_REAL)
        return (number(lower, minimum.real_value) && number(upper, maximum.real_value)
            && std::isfinite(minimum.real_value) && std::isfinite(maximum.real_value)
            && minimum.real_value <= maximum.real_value);
    if (kind == FT_INSPECTION_SIGNED)
        return (number(lower, minimum.signed_value) && number(upper, maximum.signed_value)
            && minimum.signed_value <= maximum.signed_value);
    if (kind == FT_INSPECTION_UNSIGNED)
        return (number(lower, minimum.unsigned_value) && number(upper, maximum.unsigned_value)
            && minimum.unsigned_value <= maximum.unsigned_value);
    if ((lower != "true" && lower != "false") || (upper != "true" && upper != "false"))
        return (FT_FALSE);
    minimum.boolean_value = lower == "true";
    maximum.boolean_value = upper == "true";
    return (minimum.boolean_value <= maximum.boolean_value);
}

static ft_bool split(span text, span &name, span &value) noexcept
{
    const ft_size_t colon = text.find(':');

    if (colon == span::npos)
        return (FT_FALSE);
    name = trim(text.substr(0U, colon));
    value = trim(text.substr(colon + 1U));
    return (identifier(name));
}

// Inline records use a closed set of keys. Never silently replace duplicates.
template <ft_size_t Count>
static ft_bool fields(span text, const char *const (&keys)[Count], span (&values)[Count]) noexcept
{
    if (text.size() < 2U || text.front() != '{' || text.back() != '}')
        return (FT_FALSE);
    text = text.substr(1U, text.size() - 2U);
    ft_size_t count = 0U;

    while (count < Count)
    {
        const ft_size_t comma = text.find(',');
        span key;
        span value;
        ft_size_t index = 0U;

        if (!split(text.substr(0U, comma), key, value) || value.empty())
            return (FT_FALSE);
        while (index < Count && key != keys[index])
            ++index;
        if (index == Count || !values[index].empty())
            return (FT_FALSE);
        values[index] = value;
        ++count;
        if (comma == span::npos)
            return (count == Count);
        text.remove_prefix(comma + 1U);
    }
    return (FT_FALSE);
}

static int32_t action_record(span text, const ft_scenario_schema &schema,
    uint64_t ticks, ft_scenario_action &action) noexcept
{
    const char *const keys[] = {"tick", "action", "state"};
    span values[3] = {};

    if (!fields(text, keys, values) || !number(values[0], action.tick)
        || action.tick >= ticks || !identifier(values[1])
        || (values[2] != "pressed" && values[2] != "released"))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0U;

    while (index < schema.action_count && values[1] != schema.actions[index].name)
        ++index;
    if (index == schema.action_count)
        return (FT_ERR_CONFIGURATION);
    action.action_id = schema.actions[index].action_id;
    action.pressed = values[2] == "pressed";
    return (FT_ERR_SUCCESS);
}

static int32_t check_record(span text, const ft_scenario_schema &schema,
    uint64_t ticks, ft_scenario_check &check) noexcept
{
    const char *const keys[] = {"tick", "entity", "property", "minimum", "maximum"};
    span values[5] = {};

    if (!fields(text, keys, values) || !number(values[0], check.tick)
        || check.tick >= ticks || !identifier(values[1]) || !identifier(values[2]))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0U;

    while (index < schema.property_count)
    {
        const auto &property = schema.properties[index];

        if (values[1] == property.query.entity && values[2] == property.query.property)
        {
            check.query = property.query;
            if (!limits(values[3], values[4], property.kind, check))
                return (FT_ERR_INVALID_ARGUMENT);
            return (FT_ERR_SUCCESS);
        }
        ++index;
    }
    return (FT_ERR_CONFIGURATION);
}

enum field_index : uint32_t
{
    VERSION, NAME, SEED, SCENE, RATE, CONTENT, TICKS, ACTIONS, EXPECT, FIELD_COUNT
};

struct section
{
    span value;
    uint32_t line;
    uint32_t first_record;
};

static span next_line(span &input) noexcept
{
    const ft_size_t end = input.find('\n');
    span line = input.substr(0U, end);

    if (end == span::npos)
        input = {};
    else
    {
        input.remove_prefix(end + 1U);
        if (!line.empty() && line.back() == '\r')
            line.remove_suffix(1U);
    }
    return (line);
}

// Index the root first so sections can appear in any order.
static int32_t index_sections(span input, section *sections, uint32_t &line_number) noexcept
{
    const char *const names[] = {"version", "name", "seed", "scene", "tick_rate",
        "content_version", "ticks", "actions", "expect"};
    uint32_t active = FIELD_COUNT;

    while (!input.empty())
    {
        const span line = next_line(input);

        ++line_number;
        if (line.find_first_of("\t\r\0", 0U, 3U) != span::npos)
            return (FT_ERR_INVALID_ARGUMENT);
        if (trim(line).empty())
            continue ;
        if (line.substr(0U, 4U) == "  - ")
        {
            if (active == FIELD_COUNT)
                return (FT_ERR_INVALID_ARGUMENT);
            auto &rows = sections[active].value;

            if (rows.empty())
            {
                rows = line;
                sections[active].first_record = line_number;
            }
            else
                rows = span(rows.data(), (line.data() + line.size()) - rows.data());
            continue ;
        }
        span name;
        span value;
        uint32_t index = 0U;

        if (line.front() == ' ' || !split(line, name, value))
            return (FT_ERR_INVALID_ARGUMENT);
        while (index < FIELD_COUNT && name != names[index])
            ++index;
        if (index == FIELD_COUNT || sections[index].line != 0U)
            return (FT_ERR_INVALID_ARGUMENT);
        sections[index] = {value, line_number, 0U};
        active = FIELD_COUNT;
        if (index == ACTIONS || index == EXPECT)
        {
            if (value.empty())
                active = index;
            else if (value != "[]")
                return (FT_ERR_INVALID_ARGUMENT);
        }
    }
    uint32_t index = 0U;

    while (index < FIELD_COUNT)
    {
        if (sections[index].value.empty())
        {
            if (sections[index].line != 0U)
                line_number = sections[index].line;
            return (FT_ERR_INVALID_ARGUMENT);
        }
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static int32_t metadata(const section *sections, const ft_scenario_schema &schema,
    ft_scenario &scenario, uint32_t &line) noexcept
{
    line = sections[VERSION].line;
    if (!number(sections[VERSION].value, scenario.version))
        return (FT_ERR_INVALID_ARGUMENT);
    if (scenario.version != FT_SCENARIO_VERSION)
        return (FT_ERR_CONFIGURATION);
    line = sections[NAME].line;
    if (!identifier(sections[NAME].value))
        return (FT_ERR_INVALID_ARGUMENT);
    line = sections[SEED].line;
    if (!number(sections[SEED].value, scenario.config.seed))
        return (FT_ERR_INVALID_ARGUMENT);
    line = sections[SCENE].line;
    if (sections[SCENE].value != schema.scene)
        return (FT_ERR_CONFIGURATION);
    scenario.scene = schema.scene;
    line = sections[RATE].line;
    if (!number(sections[RATE].value, scenario.config.tick_rate))
        return (FT_ERR_INVALID_ARGUMENT);
    if (scenario.config.tick_rate != schema.tick_rate)
        return (FT_ERR_CONFIGURATION);
    line = sections[CONTENT].line;
    if (!number(sections[CONTENT].value, scenario.config.content_version))
        return (FT_ERR_INVALID_ARGUMENT);
    if (scenario.config.content_version != schema.content_version)
        return (FT_ERR_CONFIGURATION);
    line = sections[TICKS].line;
    if (!number(sections[TICKS].value, scenario.ticks) || scenario.ticks == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (scenario.ticks > FT_SCENARIO_FILE_TICKS)
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

static int32_t records(const section &list, ft_bool actions,
    const ft_scenario_schema &schema, ft_scenario_storage &storage,
    ft_scenario &scenario, uint32_t &line) noexcept
{
    span input = list.value;
    uint64_t previous = 0U;

    if (input == "[]")
        return (FT_ERR_SUCCESS);
    line = list.first_record - 1U;
    while (!input.empty())
    {
        const span row = next_line(input);

        ++line;
        if (trim(row).empty())
            continue ;
        const span text = trim(row.substr(4U));
        int32_t status;
        uint64_t tick;

        if (actions)
        {
            if (scenario.action_count == FT_SCENARIO_FILE_ACTIONS)
                return (FT_ERR_OUT_OF_RANGE);
            auto &action = storage.actions[scenario.action_count++];

            status = action_record(text, schema, scenario.ticks, action);
            tick = action.tick;
        }
        else
        {
            if (scenario.check_count == FT_SCENARIO_FILE_CHECKS)
                return (FT_ERR_OUT_OF_RANGE);
            storage.check_lines[scenario.check_count] = line;
            auto &check = storage.checks[scenario.check_count++];

            status = check_record(text, schema, scenario.ticks, check);
            tick = check.tick;
        }
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (tick < previous)
            return (FT_ERR_INVALID_ARGUMENT);
        previous = tick;
    }
    return (FT_ERR_SUCCESS);
}
}

int32_t development_parse_scenario(const char *text, ft_size_t length,
    const ft_scenario_schema &schema, ft_scenario_storage &storage,
    ft_scenario &output, uint32_t &error_line) noexcept
{
    error_line = 0U;
    if (text == nullptr)
        return (FT_ERR_INVALID_POINTER);
    if (length > FT_SCENARIO_FILE_BYTES)
        return (FT_ERR_OUT_OF_RANGE);
    if (!valid_schema(schema))
        return (FT_ERR_CONFIGURATION);
    section sections[FIELD_COUNT] = {};
    ft_scenario scenario = {};
    int32_t status = index_sections(span(text, length), sections, error_line);

    if (status == FT_ERR_SUCCESS)
        status = metadata(sections, schema, scenario, error_line);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_scenario_storage candidate = {};

    status = records(sections[ACTIONS], FT_TRUE, schema, candidate, scenario, error_line);
    if (status == FT_ERR_SUCCESS)
        status = records(sections[EXPECT], FT_FALSE, schema, candidate, scenario, error_line);
    if (status != FT_ERR_SUCCESS)
        return (status);
    const span name = sections[NAME].value;

    std::memcpy(candidate.name, name.data(), name.size());
    storage = candidate;
    scenario.name = storage.name;
    scenario.actions = storage.actions;
    scenario.checks = storage.checks;
    output = scenario;
    error_line = 0U;
    return (FT_ERR_SUCCESS);
}
