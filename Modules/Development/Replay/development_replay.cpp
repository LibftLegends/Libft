#include "replay.hpp"
#include <charconv>
#include <cinttypes>
#include <cstring>

static constexpr uint64_t FORMAT_VERSION = 1U;
static constexpr ft_replay_field TICK = {"simulation", "tick", UINT64_MAX, 0U};
static constexpr ft_replay_field HASH = {"simulation", "fingerprint", UINT64_MAX, 0U};

static ft_bool number(const char *&cursor, uint64_t &value) noexcept
{
    const char *end = cursor + std::strlen(cursor);
    const auto parsed = std::from_chars(cursor, end, value);

    if (parsed.ec != std::errc() || (cursor[0] == '0' && parsed.ptr > cursor + 1))
        return (FT_FALSE);
    cursor = parsed.ptr;
    return (FT_TRUE);
}

static ft_bool read_row(FILE *file, char tag, uint64_t *values, ft_size_t count) noexcept
{
    char line[1024];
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

    while (index < count)
    {
        if (*cursor++ != ' ' || !number(cursor, values[index]))
            return (FT_FALSE);
        ++index;
    }
    return (*cursor == '\0');
}

static ft_bool write_row(FILE *file, char tag, const uint64_t *values, ft_size_t count) noexcept
{
    ft_size_t index = 0U;

    if (std::fputc(tag, file) == EOF)
        return (FT_FALSE);
    while (index < count)
    {
        if (std::fprintf(file, " %" PRIu64, values[index]) < 0)
            return (FT_FALSE);
        ++index;
    }
    return (std::fputc('\n', file) != EOF);
}

static ft_bool valid(FILE *file, const ft_replay_game &game) noexcept
{
    if (!file || !game.binding || !game.revision || !game.fields || !game.count
        || game.count > FT_REPLAY_MAX_FIELDS || game.streams > game.count
        || !game.capture || !game.restore)
        return (FT_FALSE);
    ft_size_t index = 0U;

    while (index < game.count)
    {
        const ft_replay_field &field = game.fields[index];

        if (!field.entity || !*field.entity || !field.name || !*field.name
            || field.origin > field.maximum || (field.origin && field.maximum > UINT32_MAX))
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

static ft_bool supported(const ft_replay_game &game,
    const ft_simulation_actions &actions) noexcept
{
    return (((actions.held | actions.pressed | actions.released)
        & ~game.supported_actions) == 0U);
}

static int32_t check_values(const ft_replay_game &game, const uint64_t *values) noexcept
{
    ft_size_t index = 0U;

    while (index < game.count)
    {
        if (values[index] > game.fields[index].maximum)
            return (FT_ERR_OUT_OF_RANGE);
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static int32_t capture(const ft_replay_game &game, uint64_t *values) noexcept
{
    const int32_t status = game.capture(game.context, values);

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (check_values(game, values));
}

static uint64_t fold(uint64_t hash, uint64_t word) noexcept
{
    return ((hash ^ word) * 1099511628211ULL);
}

static uint64_t fingerprint(const ft_simulation_snapshot &state,
    const ft_replay_game &game, const uint64_t *values,
    const ft_simulation_actions &actions) noexcept
{
    uint64_t hash = fold(14695981039346656037ULL, state.next.index);

    hash = fold(hash, state.pending_ticks);
    hash = fold(hash, state.fraction);
    hash = fold(hash, state.paused);
    hash = fold(hash, state.next.actions.held);
    hash = fold(hash, state.next.actions.pressed);
    hash = fold(hash, state.next.actions.released);
    ft_size_t index = 0U;

    while (index < game.count)
    {
        uint64_t word = values[index];
        const uint32_t origin = game.fields[index].origin;

        if (origin)
            word = static_cast<uint32_t>(word - origin);
        hash = fold(hash, word);
        ++index;
    }
    return (fold(fold(fold(hash, actions.held), actions.pressed), actions.released));
}

static int32_t snapshot(FILE *file, const ft_simulation &clock,
    const ft_replay_game &game, ft_simulation_snapshot &state) noexcept
{
    if (!valid(file, game))
        return (FT_ERR_INVALID_ARGUMENT);
    const int32_t status = clock.capture(state);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (state.next.index > FT_REPLAY_MAX_TICKS || !supported(game, state.next.actions))
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

int32_t development_replay_begin(FILE *file, const ft_simulation &clock,
    const ft_replay_game &game) noexcept
{
    ft_simulation_snapshot state = {};
    int32_t status = snapshot(file, clock, game, state);

    if (status != FT_ERR_SUCCESS)
        return (status);
    const ft_simulation_tick &tick = state.next;
    const uint64_t header[] = {FORMAT_VERSION, state.version, game.revision,
        tick.config.content_version, game.binding, tick.config.tick_rate,
        tick.config.seed, game.streams};
    uint64_t row[8 + FT_REPLAY_MAX_FIELDS] = {tick.index, tick.actions.held,
        tick.actions.pressed, tick.actions.released, state.pending_ticks, state.fraction,
        state.paused};

    status = capture(game, row + 7);
    if (status != FT_ERR_SUCCESS)
        return (status);
    row[7 + game.count] = fingerprint(state, game, row + 7, {});
    if (!write_row(file, 'V', header, 8U) || !write_row(file, 'S', row, 8U + game.count))
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

int32_t development_replay_step(FILE *file, ft_simulation &clock,
    const ft_replay_game &game, const ft_simulation_actions &actions) noexcept
{
    ft_simulation_snapshot state = {};
    int32_t status = snapshot(file, clock, game, state);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (state.next.index == FT_REPLAY_MAX_TICKS || !supported(game, actions))
        return (FT_ERR_OUT_OF_RANGE);
    status = clock.submit(actions);
    if (status == FT_ERR_SUCCESS)
        status = clock.capture(state);
    if (status != FT_ERR_SUCCESS)
        return (status);
    uint64_t row[5 + FT_REPLAY_MAX_FIELDS] = {state.next.index, state.next.actions.held,
        state.next.actions.pressed, state.next.actions.released};
    const ft_simulation_actions dispatched = state.next.actions;

    status = clock.step();
    if (status == FT_ERR_SUCCESS)
        status = clock.capture(state);
    if (status == FT_ERR_SUCCESS)
        status = capture(game, row + 4);
    if (status != FT_ERR_SUCCESS)
        return (status);
    row[4 + game.count] = fingerprint(state, game, row + 4, dispatched);
    if (!write_row(file, 'T', row, 5U + game.count))
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

int32_t development_replay_finish(FILE *file, const ft_simulation &clock,
    const ft_replay_game &game) noexcept
{
    ft_simulation_snapshot state = {};
    uint64_t values[FT_REPLAY_MAX_FIELDS] = {};
    int32_t status = snapshot(file, clock, game, state);

    if (status == FT_ERR_SUCCESS)
        status = capture(game, values);
    if (status != FT_ERR_SUCCESS)
        return (status);
    const uint64_t footer[] = {state.next.index, fingerprint(state, game, values, {})};

    if (!write_row(file, 'E', footer, 2U) || std::fflush(file) != 0)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

static int32_t mismatch(ft_replay_difference &difference, uint64_t tick,
    const ft_replay_field &field, uint64_t expected, uint64_t actual) noexcept
{
    difference = {tick, &field, expected, actual};
    return (FT_ERR_INVALID_STATE);
}

static int32_t compare_state(const ft_simulation &clock, const ft_replay_game &game,
    const uint64_t *expected, uint64_t tick, const ft_simulation_actions &actions,
    ft_replay_difference &difference) noexcept
{
    ft_simulation_snapshot state = {};
    uint64_t actual[FT_REPLAY_MAX_FIELDS] = {};
    int32_t status = clock.capture(state);

    if (status == FT_ERR_SUCCESS)
        status = game.capture(game.context, actual);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_size_t index = 0U;

    while (index < game.count)
    {
        if (expected[index] != actual[index])
            return (mismatch(difference, tick, game.fields[index], expected[index], actual[index]));
        ++index;
    }
    const uint64_t hash = fingerprint(state, game, actual, actions);

    if (hash != expected[game.count])
        return (mismatch(difference, tick, HASH, expected[game.count], hash));
    return (FT_ERR_SUCCESS);
}

static int32_t restore(FILE *file, ft_simulation &clock, const ft_replay_game &game,
    ft_replay_difference &difference) noexcept
{
    uint64_t header[8];
    uint64_t row[8 + FT_REPLAY_MAX_FIELDS];
    ft_simulation_snapshot state = {};
    int32_t status = clock.capture(state);

    if (status != FT_ERR_SUCCESS)
        return (status);
    const ft_simulation_config &config = state.next.config;

    if (!read_row(file, 'V', header, 8U) || header[0] != FORMAT_VERSION
        || header[1] != state.version || header[2] != game.revision
        || header[3] != config.content_version || header[4] != game.binding
        || header[5] != config.tick_rate || header[6] != config.seed
        || header[7] != game.streams)
        return (FT_ERR_CONFIGURATION);
    if (!read_row(file, 'S', row, 8U + game.count) || row[0] > FT_REPLAY_MAX_TICKS
        || row[6] > 1U || check_values(game, row + 7) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    state.next.index = row[0];
    state.next.actions = {row[1], row[2], row[3]};
    state.pending_ticks = row[4];
    state.fraction = row[5];
    state.paused = static_cast<ft_bool>(row[6]);
    if (!supported(game, state.next.actions)
        || fingerprint(state, game, row + 7, {}) != row[7 + game.count])
        return (FT_ERR_INVALID_ARGUMENT);
    status = clock.restore(state);
    if (status == FT_ERR_SUCCESS)
        status = game.restore(game.context, row + 7);
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (compare_state(clock, game, row + 7, row[0], {}, difference));
}

static int32_t verify_tick(FILE *file, ft_simulation &clock, const ft_replay_game &game,
    ft_replay_difference &difference) noexcept
{
    uint64_t row[5 + FT_REPLAY_MAX_FIELDS];
    ft_simulation_snapshot state = {};
    int32_t status = clock.capture(state);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (!read_row(file, 'T', row, 5U + game.count) || row[0] >= FT_REPLAY_MAX_TICKS
        || check_values(game, row + 4) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    if (row[0] != state.next.index)
        return (mismatch(difference, state.next.index, TICK, state.next.index, row[0]));
    state.next.actions = {row[1], row[2], row[3]};
    if (!supported(game, state.next.actions))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_simulation_difference unused = {};

    status = clock.replay({state.version, state.next, FT_FALSE, 0U}, unused);
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (compare_state(clock, game, row + 4, row[0], state.next.actions, difference));
}

int32_t development_replay_verify(FILE *file, ft_simulation &clock,
    const ft_replay_game &game, ft_replay_difference &difference) noexcept
{
    difference = {};
    if (!valid(file, game))
        return (FT_ERR_INVALID_ARGUMENT);
    int32_t status = restore(file, clock, game, difference);

    while (status == FT_ERR_SUCCESS)
    {
        const int32_t tag = std::fgetc(file);

        if (tag == EOF || std::ungetc(tag, file) == EOF)
            return (FT_ERR_IO);
        if (tag == 'E')
            break ;
        status = verify_tick(file, clock, game, difference);
    }
    if (status != FT_ERR_SUCCESS)
        return (status);
    uint64_t footer[2];
    ft_simulation_snapshot state = {};
    uint64_t values[FT_REPLAY_MAX_FIELDS] = {};

    if (!read_row(file, 'E', footer, 2U) || std::fgetc(file) != EOF || std::ferror(file))
        return (FT_ERR_INVALID_ARGUMENT);
    status = clock.capture(state);
    if (status == FT_ERR_SUCCESS)
        status = capture(game, values);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (footer[0] != state.next.index)
        return (mismatch(difference, state.next.index, TICK, state.next.index, footer[0]));
    const uint64_t hash = fingerprint(state, game, values, {});

    if (footer[1] != hash)
        return (mismatch(difference, state.next.index, HASH, footer[1], hash));
    return (FT_ERR_SUCCESS);
}
