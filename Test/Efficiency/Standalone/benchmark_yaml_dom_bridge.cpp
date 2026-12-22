#include "../../../Modules/YAML/yaml_dom_bridge.hpp"
#include <chrono>
#include <cstdio>
#include <memory>
#include <string>

static double measure_conversion(const yaml_value &root, ft_dom_document &document,
    ft_bool replace_existing)
{
    constexpr ft_size_t ITERATIONS = 12;
    std::chrono::steady_clock::duration elapsed{};
    ft_size_t index = 0;
    while (index < ITERATIONS)
    {
        if (replace_existing == FT_FALSE)
            document.clear();
        const auto start = std::chrono::steady_clock::now();
        if (yaml_value_to_dom(&root, document) != FT_ERR_SUCCESS)
            return (-1.0);
        elapsed += std::chrono::steady_clock::now() - start;
        ++index;
    }
    return (std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
}

int main()
{
    constexpr ft_size_t ENTRY_COUNT = 512;
    std::string text;
    ft_size_t index = 0;
    while (index < ENTRY_COUNT)
    {
        text += "key_" + std::to_string(index) + ": value\n";
        ++index;
    }
    ft_string input;
    ft_dom_document document;
    if (input.initialize(text.c_str()) != FT_ERR_SUCCESS || document.initialize() != FT_ERR_SUCCESS)
        return (1);
    const std::unique_ptr<yaml_value> root(yaml_read_from_string(input));
    if (!root)
        return (1);

    const double fresh = measure_conversion(*root, document, FT_FALSE);
    const double replace = measure_conversion(*root, document, FT_TRUE);
    if (fresh < 0.0 || replace < 0.0)
        return (1);
    const auto &children = document.get_root()->get_children();
    if (children.size() != ENTRY_COUNT || std::string(children[0]->get_name().c_str()) != "key_0"
        || std::string(children[ENTRY_COUNT - 1]->get_name().c_str()) != "key_511"
        || std::string(children[ENTRY_COUNT - 1]->get_value().c_str()) != "value")
        return (1);
    std::printf("fresh=%.3f us replace=%.3f us\n", fresh, replace);
    return (0);
}
