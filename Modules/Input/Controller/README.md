# Input/Controller

Pass a complete `ft_controller_sample` to `input_controller_sample` for one
controller instance. Buttons use codes 0 to 31. Eight signed 16-bit axes
produce both digital actions and analog output in `ft_controller_motion`.
Zero unused axes. Each axis is independent.

A dead zone of 0 through 32766 suppresses magnitudes up to that value.
Rescale the remaining range on each side to 32767, truncating toward zero.
For axis i, bind 32 + 2*i for negative motion and 33 + 2*i for positive.
The normalized magnitude must reach the threshold (1 through 32767).
For example, axis zero at full right activates code 33 with threshold 16000
and dead zone 2000, and returns 32767 in motion.axes[0].

Invalid calibration returns FT_ERR_INVALID_ARGUMENT without changing motion
or actions. Refresh the sample after reconnecting.

See the [parent guide](../README.md) for ownership and disconnect handling.
Build with `make Input/Controller` and run `make test-Input-Controller`.

## Windows controller check

The [XInput reference](../../../Test/Reference/test_input_xinput.cpp) maps the
A button to action 0, left stick right to 1 and right trigger to 2. It uses
a dead zone of 8000 and a normalized threshold of 16000 for this exercise.
From the repository root in a MinGW shell, run the synthetic replay first.

```sh
make -j4 Input/Controller
g++ -std=c++17 -Wall -Wextra -Werror -O2 Test/Reference/test_input_xinput.cpp \
    build/features/Input/Controller.a -pthread -lxinput9_1_0 -lws2_32 -o build/input-xinput.exe
./build/input-xinput.exe
```

The default run uses synthetic states for all four slots, including a held
button during disconnect and a fresh press on reconnect. CI uses this mode.
To exercise the first connected XInput controller, run
`./build/input-xinput.exe --live`. Start with the controls released. Tap A,
move the left stick right, squeeze the right trigger fully and release all
three within 30 seconds. The check polls every 4 ms plus processing and
scheduler delays. It records no raw samples. Exit 77 means no controller
was connected. Disconnecting during the exercise or timing out fails it.
A pass verifies action delivery. Measuring physical latency requires an
independent timestamp for the actual control movement.
