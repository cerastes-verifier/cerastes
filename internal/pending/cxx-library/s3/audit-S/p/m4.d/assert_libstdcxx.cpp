#define _GNU_SOURCE 1
#define _FORTIFY_SOURCE 3
#define NDEBUG 1
#define _REENTRANT 1
#define _FILE_OFFSET_BITS 64
#define _TIME_BITS 64
#define _GLIBCXX_SANITIZE_VECTOR 1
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
