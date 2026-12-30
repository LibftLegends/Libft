# Audio/Spatial

Use [spatial.hpp](spatial.hpp) to position a playing voice from world
coordinates. The feature depends only on [Audio/Mixer](../Mixer/README.md).
It does not retain references, allocate memory or require a camera or device.

## Position a voice

```cpp
#include "Modules/Audio/Spatial/spatial.hpp"

int32_t update_footstep(ft_audio_mixer &mixer, uint64_t voice, double x)
{
    const ft_audio_listener listener = {{0, 0, 0}, {1, 0, 0}};
    const ft_audio_source footstep = {{x, 0, -4}, 2.0, 10.0};

    return (audio_position_voice(mixer, voice, listener, footstep));
}
```

Start the voice on an initialized mixer first, using either `mixer.play`
or [ft_sound::play](../Sound/README.md). Update its position before the
next mix or device submission whenever the listener or source moves.
An update affects future samples only. It preserves the playback cursor,
pause state, base gain and loop mode. Use `mixer.set_channel_gain(id, {})`
to restore full output to both channels.

## World coordinates

Use the same linear units for positions and radii. For 2D use zero Z.
The listener looks across the stereo field with positive X to the right by
default. For a camera pose, copy its world position and pass the first
basis column `{pose.xx, pose.yx, pose.zx}` as the right axis. The axis need
not have unit length. The listener and source have no implicit orientation
or distance updates.

- The level is one up to the inner radius. It decreases linearly to zero at
  the outer radius. A silent voice still advances unless paused.
- The projection onto the listener's right axis sets the balance. A source
  to the right reduces the left channel. Inside the inner radius, the pan
  scales with distance to reach the center smoothly. At zero distance both
  channels receive full gain, including when the inner radius is zero.
- Left and right gains are rounded to the nearest thousandth. For example,
  `x = 3` above gives distance 5 and channel gains `{250, 625}`. Call
  `audio_spatial_gains(listener, source, output)` to inspect them without
  a mixer. Each gain is applied to its own input channel. Use a mono source
  duplicated to stereo for a point effect. This is stereo balance, without
  crossfeed, delay, occlusion or front/back localization.
- A zero right axis, nonfinite input, negative inner radius or outer radius
  at or below the inner radius returns `FT_ERR_INVALID_ARGUMENT`. An
  unrepresentable coordinate difference returns `FT_ERR_OUT_OF_RANGE`.
  Errors preserve the previous gains. Unknown voice IDs return
  `FT_ERR_NOT_FOUND`, and ID zero is invalid.

For a moving source, pass a transition length in stereo frames, for example
`audio_position_voice(mixer, id, listener, source, 480U)` for 10 ms at
48 kHz. The [mixer](../Mixer/README.md) interpolates the two channel gains
from their current values. Positions and radii are evaluated once per call.
Omitting the length applies the new balance immediately. Both forms preserve
any volume fade and automatic stop.

## Verification

Run the [left-to-right example](../../../Examples/audio_spatial/main.cpp)
without a sound device. The [reference test](../../../Test/Reference/test_audio_spatial.cpp)
compares 100,000 poses with an independent angular calculation.

```sh
make Audio/Spatial
make test-Audio-Spatial
g++ -std=c++17 Examples/audio_spatial/main.cpp build/features/Audio/Spatial.a -pthread -o build/spatial-example
./build/spatial-example
```
