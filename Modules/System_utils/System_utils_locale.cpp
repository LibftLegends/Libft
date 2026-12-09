#include "system_utils.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../CPP_class/class_string.hpp"
#include "../Errno/errno.hpp"
#include <locale>
#include <string>
#include <stdexcept>
#include <typeinfo>
#include <new>

struct locale_facets
{
    const std::ctype<char> *ctype;
    const std::collate<char> *collate;
};

static const locale_facets &get_named_facets(const char *locale_name)
{
    static thread_local std::string cached_name;
    static thread_local locale_facets cached_facets{};
    if (cached_name != locale_name)
    {
        const std::locale selected(locale_name);
        const auto &ctype = std::use_facet<std::ctype<char> >(selected);
        const auto &collate = std::use_facet<std::collate<char> >(selected);
        cached_name.assign(locale_name);
        // Keep the owner alive while either cached facet can be used.
        static thread_local std::locale cached_locale = std::locale::classic();
        cached_locale = selected;
        cached_facets = {&ctype, &collate};
    }
    return (cached_facets);
}

template <typename Facet, typename Operation>
static int32_t with_locale_facet(const char *locale_name,
    const Facet *locale_facets::*member, Operation operation)
{
    try
    {
        if (locale_name == ft_nullptr || *locale_name == '\0')
        {
            std::locale selected = std::locale::classic();
            try
            {
                selected = std::locale("");
            }
            catch (const std::runtime_error &)
            {
                // Keep the classic locale if the environment cannot be resolved.
            }
            return (operation(std::use_facet<Facet>(selected)));
        }
        if (locale_name[0] == 'C' && locale_name[1] == '\0')
        {
            static const Facet &classic_facet = std::use_facet<Facet>(std::locale::classic());
            return (operation(classic_facet));
        }

        return (operation(*(get_named_facets(locale_name).*member)));
    }
    catch (const std::bad_cast &)
    {
        return (-1);
    }
    catch (const std::bad_alloc &)
    {
        return (-1);
    }
    catch (const std::runtime_error &)
    {
        return (-1);
    }
}

int32_t su_locale_compare(const char *left, const char *right, const char *locale_name, int32_t *result)
{
    if (left == ft_nullptr || right == ft_nullptr || result == ft_nullptr)
        return (-1);
    return (with_locale_facet(locale_name, &locale_facets::collate,
        [&](const std::collate<char> &collate) -> int32_t
    {
        *result = collate.compare(left, left + ft_strlen_size_t(left),
            right, right + ft_strlen_size_t(right));
        return (0);
    }));
}

int32_t su_locale_casefold(const char *input, const char *locale_name, ft_string &output)
{
    if (input == ft_nullptr)
        return (-1);
    return (with_locale_facet(locale_name, &locale_facets::ctype,
        [&](const std::ctype<char> &ctype) -> int32_t
    {
        const ft_size_t length = ft_strlen_size_t(input);
        char stack_buffer[128];
        if (length <= sizeof(stack_buffer))
        {
            (void)ft_memcpy(stack_buffer, input, length);
            ctype.tolower(stack_buffer, stack_buffer + length);
            if (output.assign(stack_buffer, length) != FT_ERR_SUCCESS)
                return (-1);
            return (0);
        }
        std::string transformed(input, input + length);
        ctype.tolower(transformed.data(), transformed.data() + transformed.size());
        if (output.assign(transformed.data(), length) != FT_ERR_SUCCESS)
            return (-1);
        return (0);
    }));
}
