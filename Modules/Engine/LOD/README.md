# Engine/LOD

Pass a near-to-far array of ft_detail_band and a per-object level initially SIZE_MAX. lod_select selects a mesh and simulation interval by distance. Each band leaves above its outer threshold and re-enters at or below its inner threshold to prevent flicker. The last band extends indefinitely.

See [lod.hpp](lod.hpp) for signatures. Build with `make Engine/LOD` and run `make test-Engine-LOD`.
