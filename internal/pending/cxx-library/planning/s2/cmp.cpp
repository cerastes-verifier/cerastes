#include <string_view>
#include <string>
static_assert(std::string_view("c").compare("a") == 1, "cmp1");
static_assert(std::string_view("a").compare("c") == -1, "cmpm1");
static_assert(std::char_traits<char>::compare("c", "a", 1) == 1, "ct1");
static_assert(__builtin_memcmp("c", "a", 1) == 1, "bm1");
static_assert(__builtin_memcmp("c", "a", 1) == 2, "bm2");
static_assert(__builtin_strcmp("c", "a") == 1, "bs1");
static_assert(sizeof(std::string) == 32, "sz32");
static_assert(sizeof(std::string) == 24, "sz24");
