Engine_TARGET := Engine.a
Engine_DEBUG_TARGET := Engine_debug.a
Engine_FEATURES := Engine/Core Engine/Simulation Engine/Transform Engine/Input Engine/Resource

Engine/Core_TESTS := test_engine_core_
Engine/Core_SOURCES := engine_core.cpp
Engine/Core_HEADERS := engine.hpp

Engine/Simulation_TESTS := test_engine_simulation_
Engine/Simulation_SOURCES := engine_simulation.cpp
Engine/Simulation_HEADERS := simulation.hpp

Engine/Transform_TESTS := test_engine_transform_
Engine/Transform_SOURCES := engine_transform.cpp
Engine/Transform_HEADERS := transform.hpp

Engine/Input_TESTS := test_engine_input_
Engine/Input_DEPENDS := Engine/Simulation
Engine/Input_SOURCES := engine_input.cpp
Engine/Input_HEADERS := input.hpp

Engine/Resource_TESTS := test_engine_resource_
Engine/Resource_SOURCES := engine_resource.cpp
Engine/Resource_HEADERS := resource.hpp

Engine_SOURCES := $(foreach group,$(Engine_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Engine_HEADERS := $(foreach group,$(Engine_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
