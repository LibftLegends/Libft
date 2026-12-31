Physics_TARGET := Physics.a
Physics_DEBUG_TARGET := Physics_debug.a
Physics_FEATURES := Physics/Collision Physics/Character Physics/Raycast Physics/RigidBody Physics/SpatialPartition Physics/Constraint Physics/World Physics/Trigger Physics/TileCollision Physics/Platformer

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

Physics_SOURCES := $(foreach group,$(Physics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Physics_HEADERS := $(foreach group,$(Physics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
