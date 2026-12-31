# Graphics/Camera2D

Call `camera2d_step` once per fixed tick with the desired world-space center.
Set `ft_camera2d` world bounds, viewport and initial top-left coordinates.
Follow is the fraction of the remaining distance moved per tick (0 to 1).
Shake is seeded and limited to 65535 pixels. It affects the rounded output
only. A viewport must fit the world. Errors preserve camera and output.

Build with `make Graphics/Camera2D` and run `make test-Graphics-Camera2D`.
