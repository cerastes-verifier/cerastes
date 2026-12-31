#pragma once
#include <type_traits>
struct third { const int c; };
typedef std::common_type_t<std::is_trivial<third>, std::true_type, char> third_t;
