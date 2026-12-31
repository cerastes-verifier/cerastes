#include <vector>
#include <string>
#include <cerastes.h>
using S = std::string; using W = std::basic_string<wchar_t>; using V = std::vector<S>; using C = std::vector<S::value_type>; using T = std::basic_string<char, std::char_traits<char>, std::allocator<char>>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
