# Physics/TileCollision

Use `tile_move` with a top-left box, positive Y down and a stable list
of nearby collision tiles. Supply displacement per tick. The sweep resolves
X then Y. Solid overlaps at entry are rejected. Slopes sample the foot
center and follow descending surfaces. One-way tops and moving platforms
allow upward passage or explicit drop. Give platforms their start box and
this tick's displacement, then update the world after all actors move.
The first supporting platform carries a rider. Ladder overlap is reported
at the final position. Support is an array index or SIZE_MAX.
`box2d_valid` bounds coordinates and dimensions to one billion units.
`box2d_overlap` requires positive overlap. Errors preserve output.

Build with `make Physics/TileCollision` and run `make test-Physics-TileCollision`.
