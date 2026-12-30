// Standalone recorder and verifier. Playback never calls the route generator.
#include "replay.hpp"
#include "route.hpp"
#include <charconv>
#include <cinttypes>
#include <cstdio>
#include <cstring>

#include "../../Modules/Development/Replay/replay.hpp"

constexpr ft_replay_field FIELDS[] = {
    {"player", "horizontal", 1550U, 775U},
    {"player", "depth", 950U, 475U},
    {"player", "keys", 3U, 0U}
};

struct vault_binding
{
    const vault &source;
    vault *target;
};

static int32_t capture_room(const void *context, uint64_t *values) noexcept
{
    const vault &room = static_cast<const vault_binding *>(context)->source;
    uint32_t keys;
    const int32_t status = vault_keys(room, keys);

    if (status != FT_ERR_SUCCESS)
        return (status);
    values[0] = static_cast<uint64_t>(room.horizontal) + 775U;
    values[1] = static_cast<uint64_t>(room.depth) + 475U;
    values[2] = keys;
    return (FT_ERR_SUCCESS);
}

static int32_t restore_room(void *context, const uint64_t *values) noexcept
{
    vault *room = static_cast<vault_binding *>(context)->target;

    if (!room)
        return (FT_ERR_INVALID_ARGUMENT);
    return (vault_restore(*room, static_cast<int32_t>(values[0]) - 775,
        static_cast<int32_t>(values[1]) - 475, static_cast<uint32_t>(values[2])));
}

static ft_replay_game schema(vault_binding &binding) noexcept
{
    return (ft_replay_game{1U, 1U, NORTH | SOUTH | EAST | WEST, FIELDS, 3U, 0U,
        &binding, capture_room, restore_room});
}

ft_bool vault_replay_begin(FILE *file, const vault &room) noexcept
{
    vault_binding binding = {room, ft_nullptr};

    return (development_replay_begin(file, room.clock, schema(binding)) == FT_ERR_SUCCESS);
}

static ft_bool record_tick(FILE *file, vault &room, uint64_t held) noexcept
{
    ft_simulation_snapshot before = {};

    if (room.clock.capture(before) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const uint64_t previous = before.next.actions.held;
    const ft_simulation_actions actions = {held, held & ~previous, previous & ~held};
    vault_binding binding = {room, ft_nullptr};

    if (!file)
        return (room.clock.submit(actions) == FT_ERR_SUCCESS && room.clock.step() == FT_ERR_SUCCESS);
    return (development_replay_step(file, room.clock, schema(binding), actions) == FT_ERR_SUCCESS);
}

ft_bool vault_replay_step(FILE *file, vault &room, uint64_t held) noexcept
{
    return (file != ft_nullptr && record_tick(file, room, held));
}

ft_bool vault_replay_finish(FILE *file, const vault &room) noexcept
{
    vault_binding binding = {room, ft_nullptr};

    return (development_replay_finish(file, room.clock, schema(binding)) == FT_ERR_SUCCESS);
}

static ft_bool number(const char *&cursor, uint64_t &value) noexcept
{
    const char *end = cursor + std::strlen(cursor);
    const auto parsed = std::from_chars(cursor, end, value);

    if (parsed.ec != std::errc() || (cursor[0] == '0' && parsed.ptr > cursor + 1))
        return (FT_FALSE);
    cursor = parsed.ptr;
    return (FT_TRUE);
}

static ft_bool read_input(uint64_t &held) noexcept
{
    if (std::fgetc(stdin) != 'I' || std::fgetc(stdin) != ' ')
        return (FT_FALSE);
    char digits[4] = {};

    if (!std::fgets(digits, sizeof(digits), stdin))
        return (FT_FALSE);
    const char *cursor = digits;

    return (number(cursor, held) && *cursor == '\n' && held <= 15U);
}

static ft_bool record(FILE *file, uint64_t side, uint64_t checkpoint,
    uint64_t count) noexcept
{
    vault room;
    uint64_t index = 0U;

    if (vault_initialize(room) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    while (index <= count)
    {
        if (index == checkpoint)
        {
            // Exercise a pending press and fractional tick at a route boundary.
            if (side != 0U && (room.clock.advance(5000000U, 0U) != FT_ERR_SUCCESS
                || room.clock.submit({side, side, 0U}) != FT_ERR_SUCCESS))
                return (FT_FALSE);
            if (!vault_replay_begin(file, room))
                return (FT_FALSE);
        }
        if (index == count)
            break ;
        uint64_t held;
        FILE *destination = ft_nullptr;

        if (side == 0U)
        {
            if (!read_input(held))
                return (FT_FALSE);
        }
        else
            held = vault_route_action(static_cast<uint32_t>(index), side);
        if (index >= checkpoint)
            destination = file;
        if (!record_tick(destination, room, held))
            return (FT_FALSE);
        ++index;
    }
    if (side == 0U && (std::fgetc(stdin) != EOF || std::ferror(stdin)))
        return (FT_FALSE);
    uint32_t keys;

    if (vault_keys(room, keys) != FT_ERR_SUCCESS
        || (side != 0U && !vault_won(room, keys)))
        return (FT_FALSE);
    return (vault_replay_finish(file, room));
}

static void report(const ft_replay_difference &difference) noexcept
{
    const ft_replay_field &field = *difference.field;

    std::fprintf(stderr, "tick=%" PRIu64 " entity=player field=%s ",
        difference.tick, field.name);
    if (field.origin)
        std::fprintf(stderr, "expected=%" PRId64 " actual=%" PRId64 "\n",
            static_cast<int64_t>(difference.expected) - field.origin,
            static_cast<int64_t>(difference.actual) - field.origin);
    else
        std::fprintf(stderr, "expected=%" PRIu64 " actual=%" PRIu64 "\n",
            difference.expected, difference.actual);
    return ;
}

ft_bool vault_replay_verify(FILE *file, vault_replay_result &output) noexcept
{
    vault room;
    vault_binding binding = {room, &room};
    ft_replay_difference difference = {};
    uint32_t keys;

    if (!file || vault_initialize(room) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const int32_t status = development_replay_verify(file, room.clock, schema(binding), difference);

    if (status == FT_ERR_CONFIGURATION)
        std::fputs("Incompatible Vault replay configuration\n", stderr);
    if (difference.field)
        report(difference);
    if (status != FT_ERR_SUCCESS || vault_keys(room, keys) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    output = {room.clock.completed_ticks(), room.horizontal, room.depth, keys, vault_won(room, keys)};
    return (FT_TRUE);
}

static ft_bool parse_count(const char *text, uint64_t &value) noexcept
{
    return (number(text, value) && *text == '\0' && value <= FT_REPLAY_MAX_TICKS);
}

static int32_t usage() noexcept
{
    std::fputs("Usage: vault-replay record FILE west|east CHECKPOINT\n"
        "       vault-replay record FILE stdin CHECKPOINT COUNT\n"
        "       vault-replay replay FILE\n", stderr);
    return (2);
}

int32_t vault_replay_command(int32_t count, char **arguments) noexcept
{
    if (count == 3 && std::strcmp(arguments[1], "replay") == 0)
    {
        FILE *file = std::fopen(arguments[2], "rb");

        if (file == ft_nullptr)
        {
            std::perror(arguments[2]);
            return (2);
        }
        vault_replay_result result = {};
        const ft_bool matched = vault_replay_verify(file, result);

        if (std::fclose(file) != 0 || !matched)
        {
            std::fprintf(stderr, "Replay failed. Repeat: \"%s\" replay \"%s\"\n",
                arguments[0], arguments[2]);
            return (1);
        }
        if (std::printf("ticks=%" PRIu64 " horizontal=%" PRId32 " depth=%" PRId32
                " keys=%" PRIu32 " won=%" PRIu32 "\n", result.ticks, result.horizontal,
                result.depth, result.keys, static_cast<uint32_t>(result.won)) < 0
            || std::fflush(stdout) != 0)
            return (1);
        return (0);
    }
    uint64_t checkpoint;
    uint64_t ticks = ROUTE_FRAMES;
    uint64_t side = 0U;

    if (count < 5 || std::strcmp(arguments[1], "record") != 0
        || !parse_count(arguments[4], checkpoint))
        return (usage());
    if (count == 5 && std::strcmp(arguments[3], "west") == 0)
        side = WEST;
    else if (count == 5 && std::strcmp(arguments[3], "east") == 0)
        side = EAST;
    else if (count != 6 || std::strcmp(arguments[3], "stdin") != 0
        || !parse_count(arguments[5], ticks))
        return (usage());
    if (checkpoint > ticks)
        return (usage());
    FILE *file = std::fopen(arguments[2], "wbx");

    if (file == ft_nullptr)
    {
        std::perror(arguments[2]);
        return (2);
    }
    const ft_bool recorded = record(file, side, checkpoint, ticks);

    if (std::fclose(file) != 0 || !recorded)
    {
        std::fputs("Recording failed\n", stderr);
        if (std::remove(arguments[2]) != 0)
            std::perror(arguments[2]);
        return (1);
    }
    return (0);
}
