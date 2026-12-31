# Graphics/Parallax

Pass a camera rectangle and back-to-front array of `ft_parallax_layer` to
`parallax_build`. Each source tile repeats along both axes. Factor zero
locks it to the screen and one follows world scroll. Negative coordinates
wrap with floor rounding. Factors must be finite within +/-65536.
Supply a separate sprite array for Render2D or GPGR. A short buffer
returns a range error without writes. The caller validates atlas bounds.

Build with `make Graphics/Parallax` and run `make test-Graphics-Parallax`.
