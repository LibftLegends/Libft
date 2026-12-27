#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/System_utils/system_utils_locale_test_hooks.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include <stdexcept>
#include <thread>

static thread_local uint32_t selections = 0U;
static thread_local const char *selected_name = ft_nullptr;

static std::locale scripted_locale(const char *name)
{
    ++selections;
    if (selected_name == ft_nullptr || std::strcmp(name, selected_name) != 0)
        throw std::runtime_error("unexpected locale");
    // The test machine may have no usable ambient locale. Supply a known
    // environment facet after checking which selection path was requested.
    if (name[0] == '\0')
        return (std::locale("C"));
    return (std::locale::classic());
}

static std::locale reject_environment(const char *name)
{
    if (name[0] == '\0')
        ++selections;
    throw std::runtime_error("environment unavailable");
}

struct locale_scope
{
    su_locale_factory previous = su_locale_factory_for_test;

    explicit locale_scope(su_locale_factory factory, const char *name = "")
    {
        selected_name = name;
        selections = 0U;
        su_locale_factory_for_test = factory;
    }

    ~locale_scope()
    {
        selected_name = ft_nullptr;
        su_locale_factory_for_test = previous;
    }
};

static int32_t reference_order(const std::locale &locale)
{
    const char left[] = "abc";
    const char right[] = "xyz";
    const auto &order = std::use_facet<std::collate<char>>(locale);
    return (order.compare(left, left + 3, right, right + 3));
}

// SHL-11
FT_TEST(test_system_utils_locale_null_right)
{
    int32_t result = 71;
    FT_ASSERT_EQ(-1, su_locale_compare("left", ft_nullptr, "C", &result));
    FT_ASSERT_EQ(71, result);
    return (1);
}

// SHL-12
FT_TEST(test_system_utils_locale_environment_empty_name)
{
    const std::locale reference("C");
    locale_scope scope(scripted_locale);
    int32_t result = 71;
    FT_ASSERT_EQ(0, su_locale_compare("abc", "xyz", "", &result));
    FT_ASSERT_EQ(1U, selections);
    FT_ASSERT_EQ(reference_order(reference), result);
    return (1);
}

// SHL-13
FT_TEST(test_system_utils_locale_environment_fallback)
{
    locale_scope scope(reject_environment);
    int32_t result = 71;
    FT_ASSERT_EQ(0, su_locale_compare("abc", "xyz", "", &result));
    FT_ASSERT_EQ(1U, selections);
    FT_ASSERT_EQ(reference_order(std::locale::classic()), result);
    return (1);
}

static ft_bool check_cache(const char *name, int32_t expected)
{
    int32_t result = 0;
    ft_string folded;
    if (folded.initialize() != FT_ERR_SUCCESS)
        return (FT_FALSE);
    uint32_t index = 0U;
    while (index++ < 10U)
    {
        if (su_locale_compare("abc", "xyz", name, &result) != 0 || result != expected
            || su_locale_casefold("FoLD", name, folded) != 0 || folded != "fold")
            return (FT_FALSE);
    }
    return (selections == 1U);
}

// SHL-18
FT_TEST(test_system_utils_locale_distinct_thread_caches)
{
    ft_bool first = FT_FALSE;
    ft_bool second = FT_FALSE;
    std::thread worker([&]()
    {
        locale_scope outer(scripted_locale, "fixture_forward");
        const int32_t normal = reference_order(std::locale::classic());
        if (!check_cache("fixture_forward", normal))
            return ;
        std::thread other([&]()
        {
            locale_scope inner(scripted_locale, "fixture_second");
            const std::locale &reference = std::locale::classic();
            second = check_cache("fixture_second", reference_order(reference));
        });
        other.join();
        first = check_cache("fixture_forward", normal);
    });
    worker.join();
    FT_ASSERT(first && second);
    return (1);
}
