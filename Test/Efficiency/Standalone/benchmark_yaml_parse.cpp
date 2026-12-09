#include "../../../Modules/YAML/yaml.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include <chrono>
#include <cstdio>
#include <cinttypes>
#include <memory>
#include <string>

int main()
{
    constexpr ft_size_t ENTRY_COUNT = 256;
    constexpr ft_size_t ITERATIONS = 16;
    std::string text;
    const std::string payload(96, 'v');
    ft_size_t index = 0;
    while (index < ENTRY_COUNT)
    {
        text += "key_" + std::to_string(index) + ": " + payload + "\n";
        ++index;
    }
    ft_string input;
    ft_string last_key;
    if (input.initialize(text.c_str()) != FT_ERR_SUCCESS
        || last_key.initialize("key_255") != FT_ERR_SUCCESS)
        return (1);
    ft_size_t before = 0;
    ft_size_t after = 0;
    if (cma_get_stats(&before, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);

    const auto start = std::chrono::steady_clock::now();
    index = 0;
    while (index < ITERATIONS)
    {
        const std::unique_ptr<yaml_value> root(yaml_read_from_string(input));
        if (!root || root->get_type() != YAML_MAP || root->get_map().size() != ENTRY_COUNT)
            return (1);
        const yaml_value *last = root->get_map().at(last_key);
        if (last == ft_nullptr || payload != last->get_scalar().c_str())
            return (1);
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    if (cma_get_stats(&after, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    std::printf("parse=%.3f us allocations=%" PRIu64 "\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS,
        static_cast<uint64_t>((after - before) / ITERATIONS));
    return (0);
}
