Voxel_TARGET := Voxel.a
Voxel_DEBUG_TARGET := Voxel_debug.a
Voxel_CPP_FLAGS := -DGAME_USE_VOXEL_REGION_BACKEND=1
Voxel_FEATURES := Voxel/Block Voxel/Chunk Voxel/Generation Voxel/Lighting Voxel/Mesh Voxel/Storage Voxel/Scripting Voxel/Streaming

Voxel/Block_TESTS := test_voxel_register,test_voxel_config,test_voxel_default,test_voxel_unregister
Voxel/Block_SOURCES := voxel_block_registry.cpp
Voxel/Block_HEADERS := block_registry.hpp config.hpp types.hpp
Voxel/Block_DEPENDS := Game/Terrain

Voxel/Chunk_TESTS := test_voxel_chunk,test_chunk_,test_voxel_get
Voxel/Chunk_SOURCES := voxel_chunk_data.cpp voxel_chunk_world_coordinate.cpp
Voxel/Chunk_HEADERS := voxel_chunk_internal.hpp voxel_chunk_lifecycle_guard.hpp
Voxel/Chunk_DEPENDS := Voxel/Block
Voxel/Chunk_LIBS := Advanced

Voxel/Generation_TESTS := test_voxel_generat,test_voxel_biome,test_voxel_ore,test_voxel_layer,test_voxel_feature,test_voxel_underground
Voxel/Generation_SOURCES := voxel_generation.cpp
Voxel/Generation_HEADERS := api.hpp generation.hpp
Voxel/Generation_DEPENDS := Voxel/Chunk

Voxel/Lighting_TESTS := test_voxel_light,test_voxel_shadow
Voxel/Lighting_SOURCES := voxel_lighting.cpp voxel_lighting_shadow.cpp
Voxel/Lighting_HEADERS := lighting.hpp shadow.hpp
Voxel/Lighting_DEPENDS := Voxel/Chunk

Voxel/Mesh_TESTS := test_voxel_mesh,test_chunk_mesh
Voxel/Mesh_SOURCES := voxel_mesh.cpp voxel_mesh_frustum.cpp
Voxel/Mesh_HEADERS := mesh.hpp
Voxel/Mesh_DEPENDS := Voxel/Lighting

Voxel/Storage_TESTS := test_voxel_json,test_voxel_binary,test_voxel_world
Voxel/Storage_SOURCES := voxel_storage_json.cpp voxel_storage_save.cpp
Voxel/Storage_HEADERS := voxel_storage_save_test.hpp
Voxel/Storage_DEPENDS := Voxel/Generation

Voxel/Scripting_TESTS := test_voxel_script
Voxel/Scripting_SOURCES := voxel_scripting_bridge.cpp
Voxel/Scripting_HEADERS := scripting_bridge.hpp
Voxel/Scripting_DEPENDS := Game/Session Voxel/Generation

Voxel/Streaming_TESTS := test_voxel_streaming_
Voxel/Streaming_SOURCES := voxel_streaming.cpp
Voxel/Streaming_HEADERS := streaming.hpp

Voxel_SOURCES := $(foreach group,$(Voxel_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))

Voxel_HEADERS := $(foreach group,$(Voxel_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
