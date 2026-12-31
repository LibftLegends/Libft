# Graphics/Sprite

Use `sprite_bake` once per pose and cache the returned view for software
drawing or upload. Flip before clockwise rotation in screen coordinates.
The pivot is an integer corner relative to the source rectangle, including
its edges. Subtract the returned pivot from the desired screen anchor.
Transparent pixels fill the rotated bounds. The caller owns separate
input and output buffers. Errors leave the outputs unchanged.
`sprite_order` stably sorts a small draw list by increasing layer in place.

Build with `make Graphics/Sprite` and run `make test-Graphics-Sprite`.
