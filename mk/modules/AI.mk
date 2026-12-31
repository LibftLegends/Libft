AI_TARGET := AI.a
AI_DEBUG_TARGET := AI_debug.a
AI_FEATURES := AI/BehaviourTree AI/Pathfinding AI/Navigation AI/Steering AI/Perception AI/Decision AI/StateMachine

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

AI_SOURCES := $(foreach group,$(AI_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))

AI_HEADERS := $(foreach group,$(AI_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
