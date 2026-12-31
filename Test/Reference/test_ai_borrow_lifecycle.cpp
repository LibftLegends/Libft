#include "../../Modules/AI/Navigation/navigation.hpp"
#include "../../Modules/AI/Steering/steering.hpp"
#include "../../Modules/AI/Perception/perception.hpp"
#include <csignal>
#include <cstdlib>

static void caught_abort(int signal_number)
{
    if (signal_number == SIGABRT)
        std::_Exit(77);
    std::_Exit(78);
    return ;
}

int main(int argument_count, char **arguments)
{
    if (argument_count != 4 || std::signal(SIGABRT, caught_abort) == SIG_ERR)
        return (1);
    geometry_aabb3 wall;
    const ft_bool lower = arguments[2][0] == 'l';
    const ft_bool destroyed = arguments[3][0] == 'd';
    if ((!lower || destroyed) && wall.minimum.initialize(1, -1, -1) != FT_ERR_SUCCESS)
        return (2);
    if ((lower || destroyed) && wall.maximum.initialize(2, 1, 1) != FT_ERR_SUCCESS)
        return (3);
    if (destroyed && lower && wall.minimum.destroy() != FT_ERR_SUCCESS)
        return (4);
    if (destroyed && !lower && wall.maximum.destroy() != FT_ERR_SUCCESS)
        return (5);
    ft_navigation agent = {{{}, {0.25, 0.25, 0.25}}};
    const ft_physics_vector goal = {5, 0, 0};
    ft_physics_vector velocity = {};
    ft_ai_target target = {1U, goal};
    ft_ai_observation observation = {};

    if (arguments[1][0] == 'n')
        (void)ai_navigation_step(agent, &goal, 1U, 5, &wall, 1U);
    else if (arguments[1][0] == 's')
        (void)ai_navigation_shortcut(agent, &goal, 1U, &wall, 1U);
    else if (arguments[1][0] == 'a')
        (void)ai_steer_avoid(agent.body, goal, 1, &wall, 1U, velocity);
    else if (arguments[1][0] == 'p')
        (void)ai_perceive({{}, goal, 10, 0}, 1U, &target, 1U, &wall, 1U, observation);
    return (6);
}
