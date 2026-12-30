// Standalone recorder and verifier. Playback never calls the route generator.
#include "replay.hpp"
#include "route.hpp"
#include <charconv>
#include <cinttypes>
#include <cstdio>
#include <cstring>

constexpr uint64_t MAX_TICKS = 1000000U;
constexpr uint64_t FORMAT_VERSION = 1U;
constexpr uint64_t GAME_REVISION = 1U;
constexpr uint64_t WALK_BINDING = 1U;

struct replay_state
{
    ft_simulation_snapshot clock;
    int32_t horizontal;
    int32_t depth;
    uint32_t keys;
};

static ft_bool capture(const vault &room, replay_state &state) noexcept
{
    state.horizontal = room.horizontal;
    state.depth = room.depth;
    return (room.clock.capture(state.clock) == FT_ERR_SUCCESS
        && vault_keys(room, state.keys) == FT_ERR_SUCCESS);
}

// Fold numerical fields in a fixed order, never object bytes.
static uint64_t fingerprint(const replay_state &state,
    const ft_simulation_actions &actions) noexcept
{
    const uint64_t fields[] = {
        state.clock.next.index, state.clock.pending_ticks, state.clock.fraction,
        state.clock.paused, state.clock.next.actions.held,
        state.clock.next.actions.pressed, state.clock.next.actions.released,
        static_cast<uint32_t>(state.horizontal), static_cast<uint32_t>(state.depth),
        state.keys, actions.held, actions.pressed, actions.released
    };
    uint64_t result = 14695981039346656037ULL;
    ft_size_t index = 0U;

    while (index < sizeof(fields) / sizeof(fields[0]))
    {
        result = (result ^ fields[index]) * 1099511628211ULL;
        ++index;
    }
    return (result);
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

template <ft_size_t COUNT>
static ft_bool read_row(FILE *file, char tag, uint64_t (&values)[COUNT]) noexcept
{
    char line[320];
    ft_size_t length = 0U;
    int32_t character = std::fgetc(file);

    while (character != '\n')
    {
        if (character <= 0 || length == sizeof(line) - 1U)
            return (FT_FALSE);
        line[length++] = static_cast<char>(character);
        character = std::fgetc(file);
    }
    line[length] = '\0';
    if (line[0] != tag)
        return (FT_FALSE);
    const char *cursor = line + 1;
    ft_size_t index = 0U;

    while (index < COUNT)
    {
        if (*cursor++ != ' ' || !number(cursor, values[index]))
            return (FT_FALSE);
        ++index;
    }
    return (*cursor == '\0');
}

template <ft_size_t COUNT>
static ft_bool write_row(FILE *file, char tag, const uint64_t (&values)[COUNT]) noexcept
{
    ft_size_t index = 0U;

    if (std::fputc(tag, file) == EOF)
        return (FT_FALSE);
    while (index < COUNT)
    {
        if (std::fprintf(file, " %" PRIu64, values[index]) < 0)
            return (FT_FALSE);
        ++index;
    }
    return (std::fputc('\n', file) != EOF);
}

ft_bool vault_replay_begin(FILE *file, const vault &room) noexcept
{
    replay_state state = {};

    if (file == ft_nullptr || !capture(room, state) || state.clock.next.index > MAX_TICKS
        || (state.clock.next.actions.held | state.clock.next.actions.pressed
            | state.clock.next.actions.released) > 15U)
        return (FT_FALSE);
    const ft_simulation_tick &tick = state.clock.next;
    const uint64_t header[] = {
        FORMAT_VERSION, state.clock.version, GAME_REVISION, tick.config.content_version,
        WALK_BINDING, tick.config.tick_rate, tick.config.seed, 0U
    };
    const uint64_t checkpoint[] = {
        tick.index, tick.actions.held, tick.actions.pressed, tick.actions.released,
        state.clock.pending_ticks, state.clock.fraction, state.clock.paused,
        static_cast<uint64_t>(state.horizontal + 775),
        static_cast<uint64_t>(state.depth + 475), state.keys, fingerprint(state, {})
    };

    return (write_row(file, 'V', header) && write_row(file, 'S', checkpoint));
}

static ft_bool restore_checkpoint(FILE *file, vault &room) noexcept
{
    uint64_t header[8];
    uint64_t fields[11];
    replay_state state = {};

    if (!capture(room, state) || !read_row(file, 'V', header))
        return (FT_FALSE);
    ft_simulation_tick &tick = state.clock.next;
    if (header[0] != FORMAT_VERSION || header[1] != state.clock.version
        || header[2] != GAME_REVISION || header[3] != tick.config.content_version
        || header[4] != WALK_BINDING || header[5] != tick.config.tick_rate
        || header[6] != tick.config.seed || header[7] != 0U)
    {
        std::fputs("Incompatible Vault replay configuration\n", stderr);
        return (FT_FALSE);
    }
    if (!read_row(file, 'S', fields) || fields[0] > MAX_TICKS
        || (fields[1] | fields[2] | fields[3]) > 15U || fields[6] > 1U
        || fields[7] > 1550U || fields[8] > 950U || fields[9] > 3U)
        return (FT_FALSE);
    tick.index = fields[0];
    tick.actions = {fields[1], fields[2], fields[3]};
    state.clock.pending_ticks = fields[4];
    state.clock.fraction = fields[5];
    state.clock.paused = static_cast<ft_bool>(fields[6]);
    state.horizontal = static_cast<int32_t>(fields[7]) - 775;
    state.depth = static_cast<int32_t>(fields[8]) - 475;
    state.keys = static_cast<uint32_t>(fields[9]);
    if (fingerprint(state, {}) != fields[10]
        || room.clock.restore(state.clock) != FT_ERR_SUCCESS
        || vault_restore(room, state.horizontal, state.depth, state.keys) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    replay_state restored = {};

    return (capture(room, restored) && fingerprint(restored, {}) == fields[10]);
}

static ft_bool record_tick(FILE *file, vault &room, uint64_t held) noexcept
{
    ft_simulation_snapshot before = {};
    replay_state after = {};

    if (held > 15U || room.clock.capture(before) != FT_ERR_SUCCESS
        || before.next.index >= MAX_TICKS)
        return (FT_FALSE);
    const uint64_t previous = before.next.actions.held;
    if (room.clock.submit({held, held & ~previous, previous & ~held}) != FT_ERR_SUCCESS
        || room.clock.capture(before) != FT_ERR_SUCCESS || room.clock.step() != FT_ERR_SUCCESS)
        return (FT_FALSE);
    if (file == ft_nullptr)
        return (FT_TRUE);
    if (!capture(room, after))
        return (FT_FALSE);
    const ft_simulation_actions &actions = before.next.actions;
    const uint64_t fields[] = {
        before.next.index, actions.held, actions.pressed, actions.released,
        static_cast<uint64_t>(after.horizontal + 775),
        static_cast<uint64_t>(after.depth + 475), after.keys, fingerprint(after, actions)
    };

    return (write_row(file, 'T', fields));
}

ft_bool vault_replay_step(FILE *file, vault &room, uint64_t held) noexcept
{
    return (file != ft_nullptr && record_tick(file, room, held));
}

ft_bool vault_replay_finish(FILE *file, const vault &room) noexcept
{
    replay_state final_state = {};

    if (file == ft_nullptr || !capture(room, final_state))
        return (FT_FALSE);
    const uint64_t footer[] = {final_state.clock.next.index, fingerprint(final_state, {})};

    return (write_row(file, 'E', footer) && std::fflush(file) == 0);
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
            uint64_t input[1];

            if (!read_row(stdin, 'I', input) || input[0] > 15U)
                return (FT_FALSE);
            held = input[0];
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
    replay_state final_state = {};

    if (!capture(room, final_state)
        || (side != 0U && !vault_won(room, final_state.keys)))
        return (FT_FALSE);
    return (vault_replay_finish(file, room));
}

template <typename Value>
static ft_bool same(uint64_t index, const char *field, Value expected,
    Value actual) noexcept
{
    if (expected == actual)
        return (FT_TRUE);
    char left[32] = {};
    char right[32] = {};

    std::to_chars(left, left + sizeof(left), expected);
    std::to_chars(right, right + sizeof(right), actual);
    std::fprintf(stderr, "tick=%" PRIu64 " entity=player field=%s expected=%s actual=%s\n",
        index, field, left, right);
    return (FT_FALSE);
}

static ft_bool verify_tick(FILE *file, vault &room) noexcept
{
    uint64_t fields[8];
    ft_simulation_snapshot before = {};
    ft_simulation_difference difference = {};
    replay_state after = {};

    if (!read_row(file, 'T', fields) || fields[0] >= MAX_TICKS
        || (fields[1] | fields[2] | fields[3]) > 15U
        || fields[4] > 1550U || fields[5] > 950U || fields[6] > 3U
        || room.clock.capture(before) != FT_ERR_SUCCESS
        || !same(before.next.index, "tick", before.next.index, fields[0]))
        return (FT_FALSE);
    const ft_simulation_actions actions = {fields[1], fields[2], fields[3]};
    const ft_simulation_record entry = {before.version,
        {fields[0], before.next.config, actions}, FT_FALSE, 0U};

    if (room.clock.replay(entry, difference) != FT_ERR_SUCCESS || !capture(room, after))
        return (FT_FALSE);
    return (same(fields[0], "horizontal", static_cast<int32_t>(fields[4]) - 775,
            after.horizontal)
        && same(fields[0], "depth", static_cast<int32_t>(fields[5]) - 475, after.depth)
        && same(fields[0], "keys", static_cast<uint32_t>(fields[6]), after.keys)
        && same(fields[0], "fingerprint", fields[7], fingerprint(after, actions)));
}

ft_bool vault_replay_verify(FILE *file, vault_replay_result &output) noexcept
{
    vault room;
    uint64_t footer[2];
    replay_state final_state = {};

    if (file == ft_nullptr || vault_initialize(room) != FT_ERR_SUCCESS
        || !restore_checkpoint(file, room))
        return (FT_FALSE);
    while (FT_TRUE)
    {
        const int32_t tag = std::fgetc(file);

        if (tag == EOF || std::ungetc(tag, file) == EOF)
            return (FT_FALSE);
        if (tag == 'E')
            break ;
        if (!verify_tick(file, room))
            return (FT_FALSE);
    }
    if (!read_row(file, 'E', footer) || std::fgetc(file) != EOF || std::ferror(file)
        || !capture(room, final_state) || footer[0] != final_state.clock.next.index
        || footer[1] != fingerprint(final_state, {}))
        return (FT_FALSE);
    output = {footer[0], room.horizontal, room.depth, final_state.keys,
        vault_won(room, final_state.keys)};
    return (FT_TRUE);
}

static ft_bool parse_count(const char *text, uint64_t &value) noexcept
{
    return (number(text, value) && *text == '\0' && value <= MAX_TICKS);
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
