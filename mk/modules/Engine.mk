Engine_TARGET := Engine.a
Engine_DEBUG_TARGET := Engine_debug.a
Engine_FEATURES := Engine/Core Engine/Entity Engine/Event Engine/Simulation Engine/Transform Engine/Input Engine/Prefab Engine/Resource Engine/Scene Engine/Streaming

Engine/Core_TESTS := test_engine_core_
Engine/Core_SOURCES := engine_core.cpp
Engine/Core_HEADERS := engine.hpp

Engine/Entity_TESTS := test_engine_entity_
Engine/Entity_SOURCES := engine_entity.cpp
Engine/Entity_HEADERS := entity_registry.hpp

Engine/Event_TESTS := test_engine_event_
Engine/Event_SOURCES := engine_event.cpp
Engine/Event_HEADERS := event.hpp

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

Engine/Prefab_TESTS := test_engine_prefab_
Engine/Prefab_DEPENDS := Engine/Entity Engine/Resource
Engine/Prefab_SOURCES := engine_prefab.cpp
Engine/Prefab_HEADERS := prefab.hpp

Engine/Resource_TESTS := test_engine_resource_
Engine/Resource_SOURCES := engine_resource.cpp
Engine/Resource_HEADERS := resource.hpp

Engine/Scene_TESTS := test_engine_scene_
Engine/Scene_DEPENDS := Engine/Simulation
Engine/Scene_SOURCES := engine_scene.cpp
Engine/Scene_HEADERS := scene.hpp

Engine/Streaming_TESTS := test_engine_streaming_
Engine/Streaming_SOURCES := engine_streaming.cpp engine_streaming_region.cpp
Engine/Streaming_HEADERS := streaming.hpp

Engine_SOURCES := $(foreach group,$(Engine_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Engine_HEADERS := $(foreach group,$(Engine_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
