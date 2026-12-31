Development_TARGET := Development.a
Development_DEBUG_TARGET := Development_debug.a
Development_FEATURES := Development/Inspector Development/Scenario Development/Replay Development/Profiler

Development/Inspector_TESTS := test_development_inspector_
Development/Inspector_DEPENDS := Engine/Simulation
Development/Inspector_SOURCES := development_inspector.cpp
Development/Inspector_HEADERS := inspector.hpp

Development/Scenario_TESTS := test_development_scenario_
Development/Scenario_DEPENDS := Development/Inspector Engine/Simulation
Development/Scenario_SOURCES := development_scenario.cpp development_scenario_file.cpp
Development/Scenario_HEADERS := scenario.hpp scenario_file.hpp

Development/Replay_TESTS := test_development_replay_
Development/Replay_DEPENDS := Engine/Simulation
Development/Replay_SOURCES := development_replay.cpp
Development/Replay_HEADERS := replay.hpp

Development/Profiler_TESTS := test_development_profiler_
Development/Profiler_SOURCES := development_profiler.cpp
Development/Profiler_HEADERS := profiler.hpp

Development_SOURCES := $(foreach group,$(Development_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Development_HEADERS := $(foreach group,$(Development_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
