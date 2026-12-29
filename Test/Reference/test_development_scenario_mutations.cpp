// Feed the same edits on every platform and keep the last published fixture live.
#include "../../Modules/Development/Scenario/scenario_file.hpp"
#include <cinttypes>
#include <cstdio>
#include <cstring>

constexpr char DOCUMENT[] = "version: 1\nname: test\nseed: 42\nscene: menu\ntick_rate: 60\n"
    "content_version: 1\nticks: 2\nactions:\n"
    "  - { tick: 0, action: accept, state: pressed }\n"
    "  - { tick: 0, action: accept, state: released }\n"
    "expect:\n  - { tick: 1, entity: menu, property: value, minimum: -0.5, maximum: 3.5 }\n";
constexpr ft_scenario_binding BINDING = {"accept", 63U};
constexpr ft_scenario_property PROPERTY = {{"menu", "value"}, FT_INSPECTION_REAL};
constexpr ft_scenario_schema SCHEMA = {"menu", 60U, 1U, &BINDING, 1U, &PROPERTY, 1U};

static uint32_t next_number(uint32_t &state) noexcept
{
    state = state * 1664525U + 1013904223U;
    return (state);
}

static ft_bool valid_result(const ft_scenario &scenario, const ft_scenario_storage &storage) noexcept
{
    if (scenario.version != FT_SCENARIO_VERSION || scenario.name != storage.name
        || scenario.scene != SCHEMA.scene || scenario.actions != storage.actions
        || scenario.checks != storage.checks || scenario.ticks == 0U
        || scenario.ticks > FT_SCENARIO_FILE_TICKS || scenario.config.tick_rate != 60U
        || scenario.config.content_version != 1U || scenario.action_count > FT_SCENARIO_FILE_ACTIONS
        || scenario.check_count > FT_SCENARIO_FILE_CHECKS || !storage.name[0]
        || !std::memchr(storage.name, 0, sizeof(storage.name)))
        return (FT_FALSE);
    ft_size_t index = 0U;

    while (index < scenario.action_count)
    {
        const auto &action = storage.actions[index];

        if (action.action_id != 63U || action.pressed > FT_TRUE
            || action.tick >= scenario.ticks || (index && action.tick < storage.actions[index - 1U].tick))
            return (FT_FALSE);
        ++index;
    }
    index = 0U;
    while (index < scenario.check_count)
    {
        const auto &check = storage.checks[index];

        if (check.tick >= scenario.ticks || (index && check.tick < storage.checks[index - 1U].tick)
            || storage.check_lines[index] == 0U || check.query.entity != PROPERTY.query.entity
            || check.query.property != PROPERTY.query.property || check.minimum.kind != PROPERTY.kind
            || check.maximum.kind != PROPERTY.kind || !(check.minimum.real_value <= check.maximum.real_value))
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

int main()
{
    ft_scenario_storage storage = {};
    ft_scenario scenario = {};
    uint32_t line = 0U;
    uint32_t state = 42U;
    uint32_t attempt = 0U;
    uint32_t accepted = 0U;
    unsigned char prior_storage[sizeof(storage)];
    unsigned char prior_scenario[sizeof(scenario)];

    if (development_parse_scenario(DOCUMENT, sizeof(DOCUMENT) - 1U, SCHEMA, storage,
            scenario, line) != FT_ERR_SUCCESS)
        return (1);
    std::memcpy(prior_storage, &storage, sizeof(storage));
    std::memcpy(prior_scenario, &scenario, sizeof(scenario));
    while (attempt < 100000U)
    {
        char text[sizeof(DOCUMENT) - 1U];
        ft_size_t length = sizeof(text);

        std::memcpy(text, DOCUMENT, sizeof(text));
        if (attempt < sizeof(text))
            length = attempt;
        else
        {
            uint32_t edits = 1U + next_number(state) % 4U;

            while (edits > 0U)
            {
                const ft_size_t offset = next_number(state) % sizeof(text);

                text[offset] = static_cast<char>(next_number(state) >> 24U);
                --edits;
            }
        }
        const int32_t status = development_parse_scenario(text, length, SCHEMA, storage, scenario, line);

        if (status == FT_ERR_SUCCESS)
        {
            std::memset(text, 0, sizeof(text));
            if (line != 0U || !valid_result(scenario, storage))
                return (2);
            ++accepted;
            std::memcpy(prior_storage, &storage, sizeof(storage));
            std::memcpy(prior_scenario, &scenario, sizeof(scenario));
        }
        else if (std::memcmp(prior_storage, &storage, sizeof(storage)) != 0
            || std::memcmp(prior_scenario, &scenario, sizeof(scenario)) != 0)
        {
            std::fprintf(stderr, "Rejected input changed live state on attempt %" PRIu32 "\n", attempt);
            return (3);
        }
        ++attempt;
    }
    if (!accepted || accepted == attempt)
        return (4);
    std::printf("%" PRIu32 " edits, %" PRIu32 " accepted, %" PRIu32 " rejected\n",
        attempt, accepted, attempt - accepted);
    return (0);
}
