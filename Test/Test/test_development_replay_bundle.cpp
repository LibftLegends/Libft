#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Replay/replay.hpp"
#include <cstring>

namespace
{
constexpr uint64_t HIGH = 1ULL << 63U;
constexpr ft_replay_field FIELDS[] = {
    {"hero", "score", UINT64_MAX, 0U},
    {"world", "stream", UINT64_MAX, 0U}
};

struct probe
{
    uint64_t score;
    uint64_t stream;
    uint64_t restores;
    int32_t read_error;
    int32_t restore_error;
    int32_t update_error;
    uint64_t extra;
};

static int32_t read_state(const void *context, uint64_t *values) noexcept
{
    const probe &state = *static_cast<const probe *>(context);

    values[0] = state.score;
    values[1] = state.stream;
    return (state.read_error);
}

static int32_t restore_state(void *context, const uint64_t *values) noexcept
{
    probe &state = *static_cast<probe *>(context);

    ++state.restores;
    state.score = values[0];
    state.stream = values[1];
    return (state.restore_error);
}

static int32_t update(void *context, const ft_simulation_tick &tick) noexcept
{
    probe &state = *static_cast<probe *>(context);

    state.score += tick.actions.held + tick.actions.pressed + state.extra;
    state.stream += tick.actions.released + tick.index;
    return (state.update_error);
}

static ft_replay_game schema(probe &state) noexcept
{
    return (ft_replay_game{17U, 2U, HIGH | 1U, FIELDS, 2U, 1U, &state, read_state, restore_state});
}

static int32_t start(ft_simulation &clock, probe &state) noexcept
{
    ft_simulation_callbacks callbacks = {};

    callbacks.update = update;
    return (clock.initialize({60U, UINT64_MAX, 3U}, callbacks, &state));
}

static int32_t write_sample(FILE *file) noexcept
{
    ft_simulation clock;
    probe state = {};
    const ft_replay_game game = schema(state);

    state.score = 41U;
    state.stream = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start(clock, state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.advance(25000000U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.submit({1U, HIGH, 1U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_replay_begin(file, clock, game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_replay_step(file, clock, game, {1U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_replay_step(file, clock, game, {0U, 0U, HIGH}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_replay_finish(file, clock, game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.destroy());
    std::rewind(file);
    return (1);
}

static int32_t run_round_trip(FILE *file)
{
    ft_simulation clock;
    probe state = {};
    ft_replay_difference difference = {};
    ft_simulation_snapshot snapshot = {};

    FT_ASSERT_EQ(1, write_sample(file));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start(clock, state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_replay_verify(file, clock, schema(state), difference));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.capture(snapshot));
    FT_ASSERT_EQ(3U, snapshot.next.index);
    FT_ASSERT_EQ(0U, snapshot.pending_ticks);
    FT_ASSERT_EQ(500000000U, snapshot.fraction);
    FT_ASSERT(snapshot.paused);
    FT_ASSERT_EQ(HIGH + 42U, state.score);
    FT_ASSERT_EQ(HIGH + 3U, state.stream);
    FT_ASSERT_EQ(1U, state.restores);
    FT_ASSERT(difference.field == ft_nullptr);
    return (1);
}

static int32_t run_difference(FILE *file)
{
    probe state = {};
    ft_simulation clock;
    ft_replay_difference difference = {};

    FT_ASSERT_EQ(1, write_sample(file));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start(clock, state));
    state.extra = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_replay_verify(file, clock, schema(state), difference));
    FT_ASSERT_EQ(2U, clock.completed_ticks());
    FT_ASSERT_EQ(1U, difference.tick);
    FT_ASSERT(difference.field == &FIELDS[0]);
    FT_ASSERT_EQ(HIGH + 42U, difference.expected);
    FT_ASSERT_EQ(HIGH + 44U, difference.actual);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start(clock, state));
    state.extra = 0U;
    std::rewind(file);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_replay_verify(file, clock, schema(state), difference));
    FT_ASSERT(difference.field == ft_nullptr);
    return (1);
}

static int32_t run_errors(FILE *file)
{
    probe state = {};
    ft_simulation clock;
    ft_replay_difference difference = {};
    ft_replay_game game = schema(state);

    FT_ASSERT_EQ(1, write_sample(file));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start(clock, state));
    game.binding++;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, development_replay_verify(file, clock, game, difference));
    FT_ASSERT_EQ(0U, state.restores);
    game.binding--;
    state.restore_error = FT_ERR_NO_MEMORY;
    std::rewind(file);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, development_replay_verify(file, clock, game, difference));
    FT_ASSERT_EQ(1U, state.restores);
    state.restore_error = FT_ERR_SUCCESS;
    state.read_error = FT_ERR_IO;
    std::rewind(file);
    FT_ASSERT_EQ(FT_ERR_IO, development_replay_verify(file, clock, game, difference));
    state.read_error = FT_ERR_SUCCESS;
    state.update_error = FT_ERR_NO_MEMORY;
    std::rewind(file);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, development_replay_verify(file, clock, game, difference));
    FT_ASSERT_EQ(1U, clock.completed_ticks());
    FT_ASSERT(difference.field == ft_nullptr);
    return (1);
}

static int32_t run_invalid(FILE *file)
{
    probe state = {};
    ft_simulation clock;
    ft_replay_game game = schema(state);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start(clock, state));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_replay_begin(ft_nullptr, clock, game));
    game.count = FT_REPLAY_MAX_FIELDS + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_replay_begin(file, clock, game));
    game.count = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_replay_begin(file, clock, game));
    game.count = 2U;
    game.streams = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_replay_begin(file, clock, game));
    game = schema(state);
    game.restore = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_replay_finish(file, clock, game));
    game = schema(state);
    game.capture = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_replay_step(file, clock, game, {}));
    game = schema(state);
    game.fields = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_replay_begin(file, clock, game));
    game = schema(state);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, development_replay_step(file, clock, game, {0U, 2U, 0U}));
    state.read_error = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, development_replay_begin(file, clock, game));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, development_replay_finish(file, clock, game));
    FT_ASSERT_EQ(0U, clock.completed_ticks());
    FT_ASSERT_EQ(0, std::ftell(file));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, development_replay_step(file, clock, game, {}));
    FT_ASSERT_EQ(1U, clock.completed_ticks());
    FT_ASSERT_EQ(0, std::ftell(file));
    return (1);
}

static int32_t with_stream(int32_t (*check)(FILE *))
{
    FILE *file = std::tmpfile();

    FT_ASSERT(file != ft_nullptr);
    const int32_t result = check(file);

    FT_ASSERT_EQ(0, std::fclose(file));
    return (result);
}
}

FT_TEST(test_development_replay_bundle_pending_edges_and_stream)
{
    return (with_stream(run_round_trip));
}

FT_TEST(test_development_replay_bundle_first_difference_and_reinitialize)
{
    return (with_stream(run_difference));
}

FT_TEST(test_development_replay_bundle_binding_and_callback_failures)
{
    return (with_stream(run_errors));
}

FT_TEST(test_development_replay_bundle_invalid_schema_and_commit_boundary)
{
    return (with_stream(run_invalid));
}

static void begin_fresh(ft_simulation &clock)
{
    probe state = {};

    (void)development_replay_begin(stderr, clock, schema(state));
    return ;
}

static void verify_destroyed(ft_simulation &clock)
{
    probe state = {};
    ft_replay_difference difference = {};

    if (start(clock, state) == FT_ERR_SUCCESS && clock.destroy() == FT_ERR_SUCCESS)
        (void)development_replay_verify(stdin, clock, schema(state), difference);
    return ;
}

FT_TEST(test_development_replay_bundle_fresh_clock_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(begin_fresh));
    return (1);
}

FT_TEST(test_development_replay_bundle_destroyed_clock_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(verify_destroyed));
    return (1);
}

static int32_t capture_maximum(const void *, uint64_t *values) noexcept
{
    ft_size_t index = 0U;

    while (index < FT_REPLAY_MAX_FIELDS)
        values[index++] = UINT64_MAX;
    return (FT_ERR_SUCCESS);
}

static int32_t run_maximum(FILE *file)
{
    probe state = {};
    ft_simulation clock;
    ft_replay_game game = schema(state);
    ft_replay_field fields[FT_REPLAY_MAX_FIELDS];
    ft_replay_difference difference = {};
    ft_size_t index = 0U;

    while (index < FT_REPLAY_MAX_FIELDS)
        fields[index++] = FIELDS[1];
    game.fields = fields;
    game.count = FT_REPLAY_MAX_FIELDS;
    game.streams = FT_REPLAY_MAX_FIELDS;
    game.capture = capture_maximum;
    game.supported_actions = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start(clock, state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_replay_begin(file, clock, game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_replay_step(file, clock, game,
        {UINT64_MAX, UINT64_MAX, UINT64_MAX}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_replay_finish(file, clock, game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start(clock, state));
    std::rewind(file);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_replay_verify(file, clock, game, difference));
    FT_ASSERT_EQ(1U, clock.completed_ticks());
    return (1);
}

FT_TEST(test_development_replay_bundle_maximum_schema_and_word_width)
{
    return (with_stream(run_maximum));
}
