# Graphics

[Renderer](Renderer/README.md) provides the frame lifecycle, a software
color buffer and a shared viewport for drawing and hit testing. It can
run without a display. The application chooses how to present each frame.

Use `make Graphics/Renderer` for the standalone feature and `make Graphics`
for the parent archive. Run `make test-Graphics` for registered tests.
Start with the [menu example](../../Examples/graphics_renderer/main.cpp).
