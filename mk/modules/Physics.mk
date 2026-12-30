Physics_TARGET := Physics.a
Physics_DEBUG_TARGET := Physics_debug.a
Physics_FEATURES := Physics/Collision Physics/Character Physics/Raycast Physics/RigidBody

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

Physics_SOURCES := $(foreach group,$(Physics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Physics_HEADERS := $(foreach group,$(Physics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
