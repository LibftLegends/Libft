#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Documentation/documentation.hpp"
#include <cstring>

FT_TEST(test_development_documentation_null)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_feature_find(nullptr, result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_empty)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_feature_find("", result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_parent)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_feature_find("Engine", result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_case)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_feature_find("engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_suffix)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_feature_find("Engine/CoreX", result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_before)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_feature_find("A", result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_after)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_feature_find("Z", result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_spaces)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_feature_find(" Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_separator)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, development_feature_find("Engine.Core", result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_size)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, development_feature_at(SIZE_MAX, result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_end)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, development_feature_at(development_feature_count(), result));
    FT_ASSERT(std::strcmp(result.name, "old") == 0);
    FT_ASSERT(std::strcmp(result.guide, "file") == 0);
    FT_ASSERT(std::strcmp(result.dependencies, "deps") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "tests") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    return (1);
}

FT_TEST(test_development_documentation_engine_core)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Core", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Core") == 0);
    FT_ASSERT(std::strcmp(result.guide, "Modules/Engine/Core/README.md") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "test-Engine-Core") == 0);
    FT_ASSERT(result.dependencies != nullptr);
    return (1);
}

FT_TEST(test_development_documentation_engine_entity)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Entity", result));
    FT_ASSERT(std::strcmp(result.name, "Engine/Entity") == 0);
    FT_ASSERT(std::strcmp(result.guide, "Modules/Engine/Entity/README.md") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "test-Engine-Entity") == 0);
    FT_ASSERT(result.dependencies != nullptr);
    return (1);
}

FT_TEST(test_development_documentation_graphics_texture)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Graphics/Texture", result));
    FT_ASSERT(std::strcmp(result.name, "Graphics/Texture") == 0);
    FT_ASSERT(std::strcmp(result.guide, "Modules/Graphics/Texture/README.md") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "test-Graphics-Texture") == 0);
    FT_ASSERT(result.dependencies != nullptr);
    return (1);
}

FT_TEST(test_development_documentation_voxel_streaming)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Voxel/Streaming", result));
    FT_ASSERT(std::strcmp(result.name, "Voxel/Streaming") == 0);
    FT_ASSERT(std::strcmp(result.guide, "Modules/Voxel/Streaming/README.md") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "test-Voxel-Streaming") == 0);
    FT_ASSERT(result.dependencies != nullptr);
    return (1);
}

FT_TEST(test_development_documentation_multiplayer_session)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Multiplayer/Session", result));
    FT_ASSERT(std::strcmp(result.name, "Multiplayer/Session") == 0);
    FT_ASSERT(std::strcmp(result.guide, "Modules/Multiplayer/Session/README.md") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "test-Multiplayer-Session") == 0);
    FT_ASSERT(result.dependencies != nullptr);
    return (1);
}

FT_TEST(test_development_documentation_development_documentation)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Development/Documentation", result));
    FT_ASSERT(std::strcmp(result.name, "Development/Documentation") == 0);
    FT_ASSERT(std::strcmp(result.guide, "Modules/Development/Documentation/README.md") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "test-Development-Documentation") == 0);
    FT_ASSERT(result.dependencies != nullptr);
    return (1);
}

FT_TEST(test_development_documentation_ai_behaviourtree)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("AI/BehaviourTree", result));
    FT_ASSERT(std::strcmp(result.name, "AI/BehaviourTree") == 0);
    FT_ASSERT(std::strcmp(result.guide, "Modules/AI/BehaviourTree/README.md") == 0);
    FT_ASSERT(std::strcmp(result.test_target, "test-AI-BehaviourTree") == 0);
    FT_ASSERT(result.dependencies != nullptr);
    return (1);
}

FT_TEST(test_development_documentation_lifetime)
{
    ft_feature_help result = {"old", "file", "tests", "deps"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_find("Engine/Prefab", result));
    const ft_feature_help prior = result;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_feature_at(0U, result));
    FT_ASSERT(std::strcmp(prior.name, "Engine/Prefab") == 0);
    FT_ASSERT(std::strcmp(prior.dependencies, "Engine/Entity Engine/Resource") == 0);
    FT_ASSERT(std::strcmp(result.name, prior.name) < 0);
    return (1);
}
