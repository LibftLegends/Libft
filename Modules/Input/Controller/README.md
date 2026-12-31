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
