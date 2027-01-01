# Graphics

[Renderer](Renderer/README.md) provides the frame lifecycle, a software
color buffer and a shared viewport for drawing and hit testing. It can
run without a display. The application chooses how to present each frame.

[Animation](Animation/README.md) adds `ft_sprite_animation` for variable frame
durations, pause, seek and a queued transition. Build with
`make Graphics/Animation` and run `make test-Graphics-Animation`.

[Render2D](Render2D/README.md) adds `ft_sprite_view` and `render2d_sprite`
for drawing a borrowed atlas region into an open frame. Build with
`make Graphics/Render2D` and run `make test-Graphics-Render2D`.
Use `render2d_batch` with `ft_sprite_instance` arrays to draw many regions
in order. Try the [10,000 actor demo](../../Examples/sprite_crowd/README.md).
See the [play and pause example](../../Examples/graphics_render2d/main.cpp).

[Camera](Camera/README.md) provides `ft_camera`, `camera_project`,
`camera_unproject` and `camera_pick` for perspective and orthographic views.
Use `make -j1 Graphics/Camera` and `make -j1 test-Graphics-Camera`.

[Render3D](Render3D/README.md) adds `render3d_clear` and `render3d_batch`
for drawing opaque triangles with a borrowed depth buffer. The
[example](../../Examples/graphics_render3d/scene.cpp) draws a rotating
cube and picks through a 2D crosshair in the same frame.
Use `make -j1 Graphics/Render3D` and `make -j1 test-Graphics-Render3D`.

Use `make Graphics/Renderer` for the standalone feature and `make Graphics`
for the parent archive. Run `make test-Graphics` for registered tests.
Start with the [menu example](../../Examples/graphics_renderer/main.cpp).

[Texture](Texture/README.md) supports nearest and linear sampling, clamp and repeat, and backend uploads.

[Material](Material/README.md) combines texture sampling and tint with opaque, masked or blended output.

[Mesh](Mesh/README.md) expands indexed vertices into transformed Render3D triangles.

[Shader](Shader/README.md) evaluates materials and ordered C++ fragment callbacks.

[Lighting](Lighting/README.md) applies ambient RGB and directional diffuse light to surface colors.

[Shadow](Shadow/README.md) computes filtered visibility from a Render3D depth map.

[Particle](Particle/README.md) emits and advances particles in caller storage with stable expiry order.

[PostProcessing](PostProcessing/README.md) transforms RGB in writable pixel rows and preserves alpha and padding.

[RenderTarget](RenderTarget/README.md) scales and color-transforms images between distinct targets.

- [Graphics/Culling](Culling/README.md) — cull_visible tests a sprite or chunk against a positive ft_render_rect viewport.
- [Graphics/Batching](Batching/README.md) — batch_visible culls ft_batch_item bounds and merges consecutive visible instances sharing an atlas.
- [Graphics/Lighting2D](Lighting2D/README.md) — light_sample accumulates movable ft_point_light sources over ambient darkness.
- [Graphics/Animation2D](Animation2D/README.md) — blend_skeleton interpolates local ft_bone_pose translations and shortest-angle rotations, then composes parent transforms.
- [Graphics/Particle2D](Particle2D/README.md) — emit_sparks copies an ft_spark prototype into an ft_emitter using deterministic signed velocity spread.
- [Graphics/DebugDraw](DebugDraw/README.md) — Append colored ft_debug_line segments to an ft_debug_lines buffer with debug_path for routes or debug_bounds for collision and streaming boxes.

- [Graphics/Weather](Weather/README.md) — weather_layer converts local climate into an ft_weather_layer for a rain or snow emitter and a fog overlay.

## 2D platformers

[Camera2D](Camera2D/README.md), [Parallax](Parallax/README.md), [Tilemap](Tilemap/README.md), [Sprite](Sprite/README.md), [AnimationController](AnimationController/README.md)
