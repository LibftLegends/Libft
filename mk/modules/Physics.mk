Physics_TARGET := Physics.a
Physics_DEBUG_TARGET := Physics_debug.a
Physics_FEATURES := Physics/Collision Physics/Character Physics/Raycast Physics/RigidBody Physics/SpatialPartition Physics/Constraint Physics/World Physics/Trigger Physics/TileCollision Physics/Platformer Physics/ContinuousCollision Physics/PlatformNavigation Physics/Rope Physics/Fluid Physics/Destruction Physics/Material

Physics/Collision_TESTS := test_physics_collision_
Physics/Collision_SOURCES := physics_collision.cpp
Physics/Collision_HEADERS := collision.hpp
Physics/Collision_LIBS := Geometry Math

Physics/Character_TESTS := test_physics_character_
Physics/Character_DEPENDS := Physics/Collision
Physics/Character_SOURCES := physics_character.cpp
Physics/Character_HEADERS := character.hpp

Physics/Raycast_TESTS := test_physics_raycast_
Physics/Raycast_DEPENDS := Physics/Collision
Physics/Raycast_SOURCES := physics_raycast.cpp
Physics/Raycast_HEADERS := raycast.hpp

Physics/RigidBody_TESTS := test_physics_rigid_body_
Physics/RigidBody_DEPENDS := Physics/Collision
Physics/RigidBody_SOURCES := physics_rigid_body.cpp
Physics/RigidBody_HEADERS := rigid_body.hpp

Physics/SpatialPartition_TESTS := test_physics_spatial_partition_
Physics/SpatialPartition_DEPENDS := Physics/Collision
Physics/SpatialPartition_SOURCES := physics_spatial_partition.cpp
Physics/SpatialPartition_HEADERS := spatial_partition.hpp

Physics/Constraint_TESTS := test_physics_constraint_
Physics/Constraint_DEPENDS := Physics/RigidBody
Physics/Constraint_SOURCES := physics_constraint.cpp
Physics/Constraint_HEADERS := constraint.hpp

Physics/World_TESTS := test_physics_world_
Physics/World_DEPENDS := Physics/Constraint
Physics/World_SOURCES := physics_world.cpp
Physics/World_HEADERS := world.hpp

Physics/Trigger_TESTS := test_physics_trigger_
Physics/Trigger_DEPENDS := Physics/SpatialPartition
Physics/Trigger_SOURCES := physics_trigger.cpp
Physics/Trigger_HEADERS := trigger.hpp

Physics/TileCollision_TESTS := test_physics_tile_collision_
Physics/TileCollision_SOURCES := physics_tile_collision.cpp
Physics/TileCollision_HEADERS := tile_collision.hpp

Physics/Platformer_TESTS := test_physics_platformer_
Physics/Platformer_DEPENDS := Physics/TileCollision
Physics/Platformer_SOURCES := physics_platformer.cpp
Physics/Platformer_HEADERS := platformer.hpp

Physics/ContinuousCollision_TESTS := test_physics_continuous_collision_
Physics/ContinuousCollision_DEPENDS := Physics/TileCollision
Physics/ContinuousCollision_SOURCES := physics_continuous_collision.cpp
Physics/ContinuousCollision_HEADERS := continuous_collision.hpp

Physics/PlatformNavigation_TESTS := test_physics_platform_navigation_
Physics/PlatformNavigation_DEPENDS := Physics/TileCollision
Physics/PlatformNavigation_SOURCES := physics_platform_navigation.cpp
Physics/PlatformNavigation_HEADERS := platform_navigation.hpp

Physics/Rope_TESTS := test_physics_rope_
Physics/Rope_SOURCES := physics_rope.cpp
Physics/Rope_HEADERS := rope.hpp

Physics/Fluid_TESTS := test_physics_fluid_
Physics/Fluid_DEPENDS := Physics/TileCollision
Physics/Fluid_SOURCES := physics_fluid.cpp
Physics/Fluid_HEADERS := fluid.hpp

Physics/Destruction_TESTS := test_physics_destruction_
Physics/Destruction_SOURCES := physics_destruction.cpp
Physics/Destruction_HEADERS := destruction.hpp

Physics/Material_TESTS := test_physics_material_
Physics/Material_SOURCES := physics_material.cpp
Physics/Material_HEADERS := material.hpp

Physics_SOURCES := $(foreach group,$(Physics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Physics_HEADERS := $(foreach group,$(Physics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
