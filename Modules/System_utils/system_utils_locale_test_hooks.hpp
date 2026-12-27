#ifndef SYSTEM_UTILS_LOCALE_TEST_HOOKS_HPP
# define SYSTEM_UTILS_LOCALE_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include <locale>

using su_locale_factory = std::locale (*)(const char *);
extern thread_local su_locale_factory su_locale_factory_for_test;
# endif
#endif
