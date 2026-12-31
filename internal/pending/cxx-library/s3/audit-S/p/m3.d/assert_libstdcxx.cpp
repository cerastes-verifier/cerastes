#define _LIBCPP_ABI_NO_ITERATOR_BASES 1
#define _LIBCPP_HARDENING_MODE _LIBCPP_HARDENING_MODE_DEBUG
#define _LIBCPP_ABI_BOUNDED_ITERATORS 1
#define _LIBCPP_ABI_ALTERNATE_STRING_LAYOUT 1
#define _GLIBCXX_ASSERTIONS 1
#define _GLIBCXX_CONCEPT_CHECKS 1
#include <cerastes.h>
#include <string>
#include <vector>
#include <map>
#include <list>
#include <memory>
#include <span>
#include <optional>
#include <sstream>
#include <locale>
#include <ios>
static_assert((long long)sizeof(std::string) == 32, "");
static_assert((long long)alignof(std::string) == 8, "");
static_assert((long long)sizeof(std::vector<int>) == 24, "");
static_assert((long long)alignof(std::vector<int>) == 8, "");
static_assert((long long)sizeof(std::vector<int>::iterator) == 8, "");
static_assert((long long)alignof(std::vector<int>::iterator) == 8, "");
static_assert((long long)sizeof(std::map<int, int>) == 48, "");
static_assert((long long)alignof(std::map<int, int>) == 8, "");
static_assert((long long)sizeof(std::list<int>) == 24, "");
static_assert((long long)alignof(std::list<int>) == 8, "");
static_assert((long long)sizeof(std::shared_ptr<int>) == 16, "");
static_assert((long long)alignof(std::shared_ptr<int>) == 8, "");
static_assert((long long)sizeof(std::optional<std::string>) == 40, "");
static_assert((long long)alignof(std::optional<std::string>) == 8, "");
static_assert((long long)sizeof(std::stringstream) == 392, "");
static_assert((long long)alignof(std::stringstream) == 8, "");
static_assert((long long)sizeof(std::locale) == 8, "");
static_assert((long long)alignof(std::locale) == 8, "");
static_assert((long long)sizeof(std::ios_base) == 216, "");
static_assert((long long)alignof(std::ios_base) == 8, "");
static_assert((long long)sizeof(std::vector<bool>) == 40, "");
static_assert((long long)alignof(std::vector<bool>) == 8, "");
static_assert((long long)sizeof(std::string::iterator) == 8, "");
static_assert((long long)alignof(std::string::iterator) == 8, "");
static_assert((long long)sizeof(std::unique_ptr<int[]>) == 8, "");
static_assert((long long)alignof(std::unique_ptr<int[]>) == 8, "");
