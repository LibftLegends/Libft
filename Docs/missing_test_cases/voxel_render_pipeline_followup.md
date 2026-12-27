# Voxel Mesh, Shadow, and Lighting Follow-up

[Completed implementation and verification](voxel_implementation_batch.md) / [Test names by case ID](voxel_implementation_index.md)

The original review below records the planning baseline.

Bounded API and FT_TEST inventory for `chunk_mesh`, `voxel_shadow`, and `voxel_light_*` rendering support only. Reviewed `Libft/AGENTS.md`, the public headers and implementations under `Modules/Voxel`, `voxel_registration_and_placement.md`, and every direct mesh, shadow, and lighting test body. Direct bodies inspected: `test_voxel_mesh.cpp` (26 registrations), `test_voxel_shadow.cpp` (3), `test_voxel_lighting.cpp` (19), and `test_voxel_lighting_mesh_boundaries.cpp` (4). No tests, builds, source, or rollups were changed.

Each row is one independent missing FT_TEST outcome. Lifecycle rows use ordinary stack receivers and distinguish U (uninitialized) from D (destroyed) explicitly; where current code conflicts with the shared lifecycle contract, mark the row provisional until the source contract is reconciled. Ordinary rows are valid initialized fixtures or bounded input/fault scenarios.

## Existing coverage credited

- Mesh bodies cover face visibility and greedy geometry, solid/water partitions, section/chunk boundaries, empty and air-skipping chunks, in-bounds generation/stability, occupied bounds/frustum culling, clear and replacement, and transactional partial-mesh replacement errors (outside replacement, unexpanded greedy geometry, bad late partition). Lighting integration covers solver-to-vertex mapping, cave/ceiling samples, distinct-light greedy merge behavior, emissive light, and four neighbor-face samples from a world-light callback.
- Shadow bodies cover nearest receiver selection, not-found distance, negative distance/null callback/null output rejection, low-height/mid-height/high-height fade, zero-height fade, and the `INT32_MIN` scan boundary.
- Lighting bodies cover nibble packing/clamping/unpack/darkening, update-config default/boundary checks, local and halo propagation, opaque roof/leaves, multiple emitters, deterministic source order, vertical attenuation, workspace reuse, step budgets/cumulative stats, section publication, solver lookup completed/uncompleted/out-of-range behavior, and neighbor-face sampling.
- No direct receiver-state matrix exists for the mesh/light lifecycle entry points. Existing setup/teardown assertions are positive initialized-path assertions only. No `voxel_light_section` standalone lifecycle or dense-storage test exists.

## Lifecycle and ownership cases — 82

The state-guard cases below are contract-driven. Most of these low-level implementations do not currently abort on U/D receiver misuse: `chunk_mesh` delegates to vector state, `voxel_light_section` and `voxel_light_chunk` access storage directly, and the build operation returns status codes. Do not write tests that bless an accidental current return or crash as the contract. Resolve the guard implementation or document a narrow exception before making these passing cases executable.

### `chunk_mesh` (28)

| ID | Receiver / method-state case |
|---|---|
| VMR-L01 | `chunk_mesh_destroy`: call on a fresh U mesh; success and all four vectors remain destroyable. |
| VMR-L02 | `chunk_mesh_destroy`: call twice after initialized destruction; second call succeeds. |
| VMR-L03 | `chunk_mesh_initialize`: repeated initialize on I mesh follows lifecycle duplicate-init contract. |
| VMR-L04 | `chunk_mesh_initialize`: direct reinitialize after destroy produces clean empty initialized vectors and reset bounds. |
| VMR-L05 | `chunk_mesh_clear`: U receiver with valid initialized chunk input. |
| VMR-L06 | `chunk_mesh_clear`: D receiver with valid initialized chunk input. |
| VMR-L07 | `chunk_mesh_generate_from_chunk`: U receiver. |
| VMR-L08 | `chunk_mesh_generate_from_chunk`: D receiver. |
| VMR-L09 | `chunk_mesh_generate_from_chunk_with_light`: U receiver. |
| VMR-L10 | `chunk_mesh_generate_from_chunk_with_light`: D receiver. |
| VMR-L11 | `chunk_mesh_generate_from_chunk_in_bounds`: U receiver. |
| VMR-L12 | `chunk_mesh_generate_from_chunk_in_bounds`: D receiver. |
| VMR-L13 | `chunk_mesh_generate_from_chunk_with_light_in_bounds`: U receiver. |
| VMR-L14 | `chunk_mesh_generate_from_chunk_with_light_in_bounds`: D receiver. |
| VMR-L15 | `chunk_mesh_generate_from_chunk_with_neighbors`: U receiver. |
| VMR-L16 | `chunk_mesh_generate_from_chunk_with_neighbors`: D receiver. |
| VMR-L17 | `chunk_mesh_generate_from_chunk_with_neighbors_in_bounds`: U receiver. |
| VMR-L18 | `chunk_mesh_generate_from_chunk_with_neighbors_in_bounds`: D receiver. |
| VMR-L19 | `chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup`: U receiver. |
| VMR-L20 | `chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup`: D receiver. |
| VMR-L21 | `chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds`: U receiver. |
| VMR-L22 | `chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds`: D receiver. |
| VMR-L23 | `chunk_mesh_apply_light`: U receiver. |
| VMR-L24 | `chunk_mesh_apply_light`: D receiver. |
| VMR-L25 | `chunk_mesh_replace_in_bounds`: U destination with valid initialized replacement. |
| VMR-L26 | `chunk_mesh_replace_in_bounds`: D destination with valid initialized replacement. |
| VMR-L27 | `chunk_mesh_replace_in_bounds`: initialized destination with U replacement. |
| VMR-L28 | `chunk_mesh_replace_in_bounds`: initialized destination with D replacement. |

### `voxel_light_section` (22)

| ID | Receiver / lifecycle-argument case |
|---|---|
| VMR-L29 | `destroy` on default U section returns success. |
| VMR-L30 | Repeated `destroy` on D section returns success. |
| VMR-L31 | `initialize` twice on I section follows duplicate-init contract. |
| VMR-L32 | `initialize` after destroy succeeds and restores uniform zero storage. |
| VMR-L33 | `get` on U receiver. |
| VMR-L34 | `get` on D receiver. |
| VMR-L35 | `set` on U receiver. |
| VMR-L36 | `set` on D receiver. |
| VMR-L37 | `fill` on U receiver. |
| VMR-L38 | `fill` on D receiver. |
| VMR-L39 | `assign_dense` on U receiver. |
| VMR-L40 | `assign_dense` on D receiver. |
| VMR-L41 | `is_uniform` on U receiver. |
| VMR-L42 | `is_uniform` on D receiver. |
| VMR-L43 | `get_uniform` on U receiver. |
| VMR-L44 | `get_uniform` on D receiver. |
| VMR-L45 | Destination `move` from distinct U source. |
| VMR-L46 | Destination `move` from distinct D source. |
| VMR-L47 | Self `move` on initialized dense section preserves contents. |
| VMR-L48 | Move into an initialized dense destination releases old dense storage and adopts source. |
| VMR-L49 | Move into a D destination adopts initialized source state and contents. |
| VMR-L50 | Move into U destination adopts initialized source state and contents. |

### `voxel_light_chunk` (18)

| ID | Receiver / lifecycle-argument case |
|---|---|
| VMR-L51 | `destroy` on default U chunk returns success. |
| VMR-L52 | Repeated `destroy` on D chunk returns success. |
| VMR-L53 | `initialize` twice on I chunk follows duplicate-init contract. |
| VMR-L54 | `initialize` after destroy succeeds with all 16 sections uniform at requested value. |
| VMR-L55 | `get` on U receiver. |
| VMR-L56 | `get` on D receiver. |
| VMR-L57 | `set` on U receiver. |
| VMR-L58 | `set` on D receiver. |
| VMR-L59 | Mutable `get_section` on U receiver. |
| VMR-L60 | Mutable `get_section` on D receiver. |
| VMR-L61 | Const `get_section` on U receiver. |
| VMR-L62 | Const `get_section` on D receiver. |
| VMR-L63 | Destination `move` from distinct U source. |
| VMR-L64 | Destination `move` from distinct D source. |
| VMR-L65 | Self `move` on initialized chunk preserves sampled light. |
| VMR-L66 | Move into initialized destination replaces its section data. |
| VMR-L67 | Move into D destination adopts initialized source sections. |
| VMR-L68 | Move into U destination adopts initialized source sections. |

### `voxel_light_build_operation` (14)

| ID | Receiver / lifecycle-argument case |
|---|---|
| VMR-L69 | `destroy` on default U operation returns success. |
| VMR-L70 | Repeated `destroy` on D operation returns success. |
| VMR-L71 | `initialize` twice on I operation follows duplicate-init contract. |
| VMR-L72 | Reinitialize after destroy succeeds with a valid callback and target chunk. |
| VMR-L73 | `step` on U receiver with valid config/output. |
| VMR-L74 | `step` on D receiver with valid config/output. |
| VMR-L75 | `is_complete` on U receiver. |
| VMR-L76 | `is_complete` on D receiver. |
| VMR-L77 | `get_packed_light` on U receiver with valid output pointer. |
| VMR-L78 | `get_packed_light` on D receiver with valid output pointer. |
| VMR-L79 | Destination `move` from distinct U source. |
| VMR-L80 | Destination `move` from distinct D source. |
| VMR-L81 | Self `move` on initialized operation preserves progress/workspace. |
| VMR-L82 | Move into initialized operation destroys prior workspace and adopts source progress. |

Lifecycle subtotal: **82** (28 mesh, 22 section, 18 light chunk, 14 build operation). These rows include no public `chunk_mesh_intersects_frustum` lifecycle case because its arguments are plain geometry/mesh observations and it does not operate through initialized vector storage. `voxel_light_build_operation_lookup` is covered separately below as an adapter ordinary path.

## Ordinary cases — 33 listed, one held

| ID | Method / independent ordinary case |
|---|---|
| VMR-O01 | `chunk_mesh_bounds_is_valid`: negative minimum Y is invalid; existing body only checks negative X. |
| VMR-O02 | `chunk_mesh_bounds_is_valid`: maximum X beyond chunk width is invalid. |
| VMR-O03 | `chunk_mesh_bounds_is_valid`: negative minimum Z is invalid; existing body only checks negative X. |
| VMR-O04 | `chunk_mesh_replace_in_bounds`: destination and replacement alias returns invalid argument and preserves mesh. |
| VMR-O05 | `chunk_mesh_apply_light`: valid generated mesh receives packed samples from interior light cells. |
| VMR-O06 | `chunk_mesh_apply_light`: existing halo/boundary packed samples remain unchanged while interior samples update. |
| VMR-O07 | Neighbor mesh generation with null block lookup returns invalid argument before geometry changes. |
| VMR-O08 | Neighbor mesh generation propagates block-lookup failure from a controlled boundary callback. |
| VMR-O09 | Neighbor+light-lookup mesh generation propagates light lookup failure. |
| VMR-O10 | `voxel_shadow_find_receiver`: max distance zero with a solid start cell returns the start height. |
| VMR-O11 | `voxel_shadow_find_receiver`: max distance zero with air returns not-found and preserves receiver sentinel. |
| VMR-O12 | `voxel_shadow_find_receiver`: only surface at exactly `start_y - max_distance` is found, confirming inclusive endpoint. |
| VMR-O13 | `voxel_shadow_height_fade`: negative max height returns zero. |
| VMR-O15 | `voxel_light_section::initialize(nonzero)`: section reports uniform value and returns it for first and last cell indices. |
| VMR-O16 | `voxel_light_section::set`: changing one cell materializes dense storage while preserving other uniform cells. |
| VMR-O17 | `voxel_light_section::set`: setting a value equal to uniform value leaves representation uniform. |
| VMR-O18 | `voxel_light_section::fill`: after dense edits, returns to uniform representation and clears old per-cell values. |
| VMR-O19 | `voxel_light_section::assign_dense`: values at index 0 and 4095 are copied and section becomes nonuniform. |
| VMR-O20 | `voxel_light_section::assign_dense`: allocation failure returns no-memory and preserves existing uniform data. |
| VMR-O21 | `voxel_light_chunk::set`: X below range is rejected without changing valid samples. |
| VMR-O22 | `voxel_light_chunk::set`: Y below range is rejected without changing valid samples. |
| VMR-O23 | `voxel_light_chunk::set`: Z below range is rejected without changing valid samples. |
| VMR-O24a | `voxel_light_chunk::set`: X at the exclusive upper edge is rejected without changing valid samples. |
| VMR-O24b | `voxel_light_chunk::set`: Y at the exclusive upper edge is rejected without changing valid samples. |
| VMR-O24c | `voxel_light_chunk::set`: Z at the exclusive upper edge is rejected without changing valid samples. |
| VMR-O25 | `voxel_light_chunk::get_section(16)` documents/tests the current modulo-16 alias to section 0, or is changed to explicit out-of-range behavior first. |
| VMR-O26 | `voxel_light_build_operation::step`: callback error during scan propagates `FT_ERR_INVALID_OPERATION` and leaves `complete` false; use deterministic callback failure. |
| VMR-O27 | `voxel_light_build_operation::initialize`: null block callback is rejected and leaves the operation retryable. |
| VMR-O28 | `voxel_light_build_operation::step`: invalid configuration is rejected before scan progress changes. |
| VMR-O29 | `voxel_light_build_chunk_local`: null block callback is rejected. |
| VMR-O30 | `chunk_mesh_bounds_is_valid`: maximum Y above chunk height is invalid. |
| VMR-O31 | `chunk_mesh_bounds_is_valid`: maximum Z above chunk depth is invalid. |
| VMR-O32 | `voxel_light_build_chunk`: null block callback is rejected. |

The former grouped O-24 is now three independent registrations, one for each coordinate. The table lists **33 ordinary cases**, including one held index-policy case (VMR-O25). The [related argument review](voxel_render_argument_followup.md) explains the hold.

## Count

- **Lifecycle/ownership: 82 missing cases.**
- **Ordinary behavior, fault and boundary coverage: 32 accepted cases and one held case**.
- **Existing-body corrections: 0** found in the direct bodies reviewed.
- **Total: 114 accepted additions**.

The repeated-destroy and receiver-state transitions are separate from ordinary rendering outcomes. Current implementation state handling conflicts with the shared lifecycle contract for several low-level types; keep those cases visible as contract/source work and do not encode incidental U/D return behavior as expected results. No historical Voxel grouped row is retired here.






