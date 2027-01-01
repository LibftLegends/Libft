Development_TARGET := Development.a
Development_DEBUG_TARGET := Development_debug.a
Development_FEATURES := Development/Inspector Development/Scenario Development/Replay Development/Profiler Development/Capture Development/Validation Development/Documentation Development/AssetPipeline Development/HotReload Development/WorldInspector Development/PerformanceBudget Development/ScenarioBuilder Development/Headless Development/Regression Development/AssetValidation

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

Development/Capture_TESTS := test_development_capture_
Development/Capture_DEPENDS := Graphics/Renderer
Development/Capture_SOURCES := development_capture.cpp
Development/Capture_HEADERS := capture.hpp

Development/Validation_TESTS := test_development_validation_
Development/Validation_SOURCES := development_validation.cpp
Development/Validation_HEADERS := validation.hpp

Development/Documentation_TESTS := test_development_documentation_
Development/Documentation_SOURCES := development_documentation.cpp
Development/Documentation_HEADERS := documentation.hpp

Development/AssetPipeline_TESTS := test_development_asset_pipeline_
Development/AssetPipeline_DEPENDS := Graphics/Tilemap
Development/AssetPipeline_SOURCES := development_asset_pipeline.cpp
Development/AssetPipeline_HEADERS := asset_pipeline.hpp

Development/HotReload_TESTS := test_development_hot_reload_
Development/HotReload_DEPENDS := Engine/Resource
Development/HotReload_SOURCES := development_hot_reload.cpp
Development/HotReload_HEADERS := hot_reload.hpp

Development/WorldInspector_TESTS := test_development_world_inspector_
Development/WorldInspector_DEPENDS := Engine/EntityStreaming
Development/WorldInspector_SOURCES := development_world_inspector.cpp
Development/WorldInspector_HEADERS := world_inspector.hpp

Development/PerformanceBudget_TESTS := test_development_performance_budget_
Development/PerformanceBudget_SOURCES := development_performance_budget.cpp
Development/PerformanceBudget_HEADERS := performance_budget.hpp

Development/ScenarioBuilder_TESTS := test_development_scenario_builder_
Development/ScenarioBuilder_DEPENDS := Development/Scenario
Development/ScenarioBuilder_SOURCES := development_scenario_builder.cpp
Development/ScenarioBuilder_HEADERS := scenario_builder.hpp

Development/Headless_TESTS := test_development_headless_
Development/Headless_DEPENDS := Engine/Simulation
Development/Headless_SOURCES := development_headless.cpp
Development/Headless_HEADERS := headless.hpp

Development/Regression_TESTS := test_development_regression_
Development/Regression_SOURCES := development_regression.cpp
Development/Regression_HEADERS := regression.hpp

Development/AssetValidation_TESTS := test_development_asset_validation_
Development/AssetValidation_DEPENDS := Development/Validation
Development/AssetValidation_SOURCES := development_asset_validation.cpp
Development/AssetValidation_HEADERS := asset_validation.hpp

Development_SOURCES := $(foreach group,$(Development_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Development_HEADERS := $(foreach group,$(Development_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
