AI_TARGET := AI.a
AI_DEBUG_TARGET := AI_debug.a
AI_FEATURES := AI/BehaviourTree AI/Pathfinding AI/Navigation AI/Steering AI/Perception AI/Decision AI/StateMachine AI/Memory AI/Relationships AI/Needs AI/Schedule AI/Utility AI/Group AI/Navigation2D AI/WorldSimulation AI/Communication

AI/BehaviourTree_TESTS := test_game_behavior,test_behavior_
AI/BehaviourTree_SOURCES := ai_behaviour_tree_behavior_action.cpp ai_behaviour_tree_behavior_profile.cpp ai_behaviour_tree_behavior_table.cpp ai_behaviour_tree_behavior_tree.cpp
AI/BehaviourTree_HEADERS := behavior_action.hpp behavior_profile.hpp behavior_table.hpp behavior_tree.hpp

AI/Pathfinding_TESTS := test_game_path,test_game_map3d,test_pathfinding,test_map3d,test_game_spatial_operand_toggle_obstacle_,test_game_spatial_operand_astar_grid_,test_game_spatial_operand_recalculate_path_,test_game_spatial_operand_dijkstra_graph_
AI/Pathfinding_SOURCES := ai_pathfinding_map3d.cpp ai_pathfinding.cpp
AI/Pathfinding_HEADERS := map3d.hpp pathfinding.hpp

AI/Navigation_TESTS := test_ai_navigation_
AI/Navigation_DEPENDS := Physics/Collision
AI/Navigation_SOURCES := ai_navigation.cpp
AI/Navigation_HEADERS := navigation.hpp

AI/Steering_TESTS := test_ai_steering_
AI/Steering_DEPENDS := Physics/Collision
AI/Steering_SOURCES := ai_steering.cpp
AI/Steering_HEADERS := steering.hpp

AI/Perception_TESTS := test_ai_perception_
AI/Perception_DEPENDS := Physics/Raycast
AI/Perception_SOURCES := ai_perception.cpp
AI/Perception_HEADERS := perception.hpp

AI/Decision_TESTS := test_ai_decision_
AI/Decision_SOURCES := ai_decision.cpp
AI/Decision_HEADERS := decision.hpp

AI/StateMachine_TESTS := test_ai_state_machine_
AI/StateMachine_SOURCES := ai_state_machine.cpp
AI/StateMachine_HEADERS := state_machine.hpp

AI/Memory_TESTS := test_ai_memory_
AI/Memory_SOURCES := ai_memory.cpp
AI/Memory_HEADERS := memory.hpp

AI/Relationships_TESTS := test_ai_relationships_
AI/Relationships_SOURCES := ai_relationships.cpp
AI/Relationships_HEADERS := relationships.hpp

AI/Needs_TESTS := test_ai_needs_
AI/Needs_SOURCES := ai_needs.cpp
AI/Needs_HEADERS := needs.hpp

AI/Schedule_TESTS := test_ai_schedule_
AI/Schedule_SOURCES := ai_schedule.cpp
AI/Schedule_HEADERS := schedule.hpp

AI/Utility_TESTS := test_ai_utility_
AI/Utility_DEPENDS := AI/Needs AI/Decision
AI/Utility_SOURCES := ai_utility.cpp
AI/Utility_HEADERS := utility.hpp

AI/Group_TESTS := test_ai_group_
AI/Group_SOURCES := ai_group.cpp
AI/Group_HEADERS := group.hpp

AI/Navigation2D_TESTS := test_ai_navigation2d_
AI/Navigation2D_SOURCES := ai_navigation2d.cpp
AI/Navigation2D_HEADERS := navigation2d.hpp

AI/WorldSimulation_TESTS := test_ai_world_simulation_
AI/WorldSimulation_SOURCES := ai_world_simulation.cpp
AI/WorldSimulation_HEADERS := world_simulation.hpp

AI/Communication_TESTS := test_ai_communication_
AI/Communication_DEPENDS := AI/Memory
AI/Communication_SOURCES := ai_communication.cpp
AI/Communication_HEADERS := communication.hpp

AI_SOURCES := $(foreach group,$(AI_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))

AI_HEADERS := $(foreach group,$(AI_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
