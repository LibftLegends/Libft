Physics_TARGET := Physics.a
Physics_DEBUG_TARGET := Physics_debug.a
Physics_FEATURES := Physics/Collision Physics/Character

Physics/Collision_TESTS := test_physics_collision_
Physics/Collision_SOURCES := physics_collision.cpp
Physics/Collision_HEADERS := collision.hpp
Physics/Collision_LIBS := Geometry Math

Physics/Character_TESTS := test_physics_character_
Physics/Character_DEPENDS := Physics/Collision
Physics/Character_SOURCES := physics_character.cpp
Physics/Character_HEADERS := character.hpp

Physics_SOURCES := $(foreach group,$(Physics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Physics_HEADERS := $(foreach group,$(Physics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
