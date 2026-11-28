#include "../../../Modules/Regex/regex.hpp"
#include <locale>

class regex_test_ctype : public std::ctype<char>
{
    public:
        explicit regex_test_ctype(const mask *table);
        ~regex_test_ctype() override;
};

regex_test_ctype::regex_test_ctype(const mask *table)
    : std::ctype<char>(table, FT_FALSE, 1U)
{
    return ;
}

regex_test_ctype::~regex_test_ctype()
{
    return ;
}

int main()
{
    using character_class = std::ctype<char>;
    character_class::mask table[character_class::table_size];
    const character_class::mask *classic_table = character_class::classic_table();
    ft_size_t index = 0U;
    while (index < character_class::table_size)
    {
        table[index] = classic_table[index];
        ++index;
    }
    table[static_cast<unsigned char>('@')] |= character_class::alpha;
    regex_test_ctype facet(table);
    const std::locale custom(std::locale::classic(), &facet);
    const std::locale previous = std::locale::global(std::locale::classic());
    const char *pattern = "[[:alpha:]]";
    ft_bool classic_matches = FT_TRUE;
    ft_bool custom_matches = FT_FALSE;
    ft_bool restored_matches = FT_TRUE;
    const int32_t classic_status = regex_is_match(pattern, "@", &classic_matches);
    std::locale::global(custom);
    const int32_t custom_status = regex_is_match(pattern, "@", &custom_matches);
    std::locale::global(std::locale::classic());
    const int32_t restored_status = regex_is_match(pattern, "@", &restored_matches);
    std::locale::global(previous);

    if (classic_status != FT_ERR_SUCCESS || custom_status != FT_ERR_SUCCESS
        || restored_status != FT_ERR_SUCCESS || classic_matches != FT_FALSE
        || custom_matches != FT_TRUE || restored_matches != FT_FALSE)
        return (1);
    return (0);
}
