#include "../../Modules/Input/Controller/controller.hpp"
#include <windows.h>
#include <xinput.h>
#include <cstdio>
#include <cstring>

static int32_t prepare(ft_input &input, uint32_t slot)
{
    if (input.initialize() != FT_ERR_SUCCESS
        || input.bind({FT_INPUT_CONTROLLER, slot, 12U}, 0U) != FT_ERR_SUCCESS
        || input.bind({FT_INPUT_CONTROLLER, slot, 33U}, 1U) != FT_ERR_SUCCESS
        || input.bind({FT_INPUT_CONTROLLER, slot, 43U}, 2U) != FT_ERR_SUCCESS)
        return (1);
    return (0);
}

static int32_t apply_state(ft_input &input, uint32_t slot, DWORD result,
    const XINPUT_GAMEPAD &pad, ft_controller_motion &motion)
{
    if (result == ERROR_DEVICE_NOT_CONNECTED)
    {
        motion = {};
        return (input.disconnect(FT_INPUT_CONTROLLER, slot));
    }
    if (result != ERROR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_controller_sample sample = {};

    sample.buttons = pad.wButtons;
    sample.axes[0] = pad.sThumbLX;
    sample.axes[1] = pad.sThumbLY;
    sample.axes[2] = pad.sThumbRX;
    sample.axes[3] = pad.sThumbRY;
    sample.axes[4] = static_cast<int16_t>(pad.bLeftTrigger * INT16_MAX / 255);
    sample.axes[5] = static_cast<int16_t>(pad.bRightTrigger * INT16_MAX / 255);
    return (input_controller_sample(input, slot, sample, 8000, 16000, motion));
}

static int32_t replay(uint32_t slot)
{
    ft_input input;
    ft_controller_motion motion = {};
    XINPUT_GAMEPAD pad = {};

    if (prepare(input, slot))
        return (1);
    pad.sThumbLX = 8000;
    if (apply_state(input, slot, ERROR_SUCCESS, pad, motion) != FT_ERR_SUCCESS
        || motion.axes[0] || input.active_source().device != FT_INPUT_KEYBOARD)
        return (2);
    pad.wButtons = XINPUT_GAMEPAD_A;
    if (apply_state(input, slot, ERROR_SUCCESS, pad, motion) != FT_ERR_SUCCESS
        || input.consume().pressed != 1U)
        return (13);
    pad.wButtons = 0;
    pad.sThumbLX = INT16_MAX;
    if (apply_state(input, slot, ERROR_SUCCESS, pad, motion) != FT_ERR_SUCCESS
        || input.pending().released != 1U || input.consume().pressed != 2U)
        return (14);
    pad.sThumbLX = 0;
    pad.bRightTrigger = 255;
    if (apply_state(input, slot, ERROR_SUCCESS, pad, motion) != FT_ERR_SUCCESS
        || input.pending().released != 2U || input.consume().pressed != 4U)
        return (15);
    pad.bRightTrigger = 0;
    if (apply_state(input, slot, ERROR_SUCCESS, pad, motion) != FT_ERR_SUCCESS
        || input.consume().released != 4U)
        return (16);
    pad.wButtons = XINPUT_GAMEPAD_A;
    pad.sThumbLX = INT16_MAX;
    pad.sThumbLY = INT16_MIN;
    pad.sThumbRX = INT16_MIN;
    pad.sThumbRY = INT16_MAX;
    pad.bRightTrigger = 255;
    if (apply_state(input, slot, ERROR_SUCCESS, pad, motion) != FT_ERR_SUCCESS
        || input.active_source().device != FT_INPUT_CONTROLLER
        || input.active_source().instance != slot || input.consume().pressed != 7U
        || motion.axes[0] != 32767 || motion.axes[1] != -32767
        || motion.axes[2] != -32767 || motion.axes[3] != 32767
        || motion.axes[4] != 0 || motion.axes[5] != 32767)
        return (3);
    if (apply_state(input, slot, ERROR_SUCCESS, pad, motion) != FT_ERR_SUCCESS
        || input.pending().pressed || input.pending().held != 7U)
        return (4);
    if (apply_state(input, slot, ERROR_BAD_ARGUMENTS, pad, motion) == FT_ERR_SUCCESS
        || input.pending().held != 7U || motion.axes[5] != 32767)
        return (5);
    if (apply_state(input, slot, ERROR_DEVICE_NOT_CONNECTED, pad, motion) != FT_ERR_SUCCESS
        || input.consume().released != 7U || input.pending().held || motion.axes[5]
        || input.active_source().device != FT_INPUT_KEYBOARD)
        return (6);
    if (apply_state(input, slot, ERROR_SUCCESS, pad, motion) != FT_ERR_SUCCESS
        || input.consume().pressed != 7U)
        return (7);
    return (0);
}

static int32_t exercise(uint32_t slot)
{
    ft_input input;
    ft_controller_motion motion = {};
    const ULONGLONG start = GetTickCount64();
    uint64_t completed = 0U;
    ft_bool ready = FT_FALSE;

    if (prepare(input, slot))
        return (1);
    std::printf("Slot %u. Release controls, then tap A, move left stick right, "
        "squeeze right trigger fully and release all within 30 seconds.\n",
        static_cast<unsigned>(slot));
    std::fflush(stdout);
    while (GetTickCount64() - start < 30000U)
    {
        XINPUT_STATE state = {};
        const DWORD result = XInputGetState(slot, &state);
        if (apply_state(input, slot, result, state.Gamepad, motion) != FT_ERR_SUCCESS)
            return (8);
        const ft_simulation_actions actions = input.consume();
        if (result == ERROR_DEVICE_NOT_CONNECTED)
        {
            std::puts("Controller disconnected during the exercise.");
            return (9);
        }
        if (ready)
        {
            completed |= actions.pressed;
            if (completed == 7U && !actions.held)
            {
                std::puts("All three actions pressed and released.");
                return (0);
            }
        }
        if (!actions.held)
            ready = FT_TRUE;
        Sleep(4);
    }
    std::puts("Timed out before completing the exercise.");
    return (10);
}

int main(int argc, char **argv)
{
    uint32_t slot = 0U;
    while (slot < XUSER_MAX_COUNT)
    {
        const int32_t status = replay(slot);
        if (status)
            return (status);
        ++slot;
    }
    std::puts("Synthetic XInput replay passed for all slots.");
    if (argc == 1)
        return (0);
    if (argc != 2 || std::strcmp(argv[1], "--live") != 0)
        return (11);
    slot = 0U;
    while (slot < XUSER_MAX_COUNT)
    {
        XINPUT_CAPABILITIES capabilities = {};
        const DWORD result = XInputGetCapabilities(slot, 0, &capabilities);
        if (result == ERROR_SUCCESS)
            return (exercise(slot));
        if (result != ERROR_DEVICE_NOT_CONNECTED)
        {
            std::printf("XInput capability check failed with %lu.\n", result);
            return (12);
        }
        ++slot;
    }
    std::puts("SKIP: no XInput controller connected.");
    return (77);
}
