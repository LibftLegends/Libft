# Graphics/Tilemap

Use `tilemap_build` to emit visible Render2D or GPGR sprites in layer
then row-major order. Cell IDs are one-based, zero is empty. Source frames
run horizontally with ticks per frame. Origins are world pixels. Only
visible IDs are read. Input arrays must stay stable and disjoint from
output. Failure preserves output and written count. Atlas bounds are
checked by the renderer.

Build with `make Graphics/Tilemap` and run `make test-Graphics-Tilemap`.
