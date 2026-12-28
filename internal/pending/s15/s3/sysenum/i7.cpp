#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
constexpr int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
constexpr int x = m[0][sizeof(std::string) - 23];
int f() CERASTES_ENSURES(r, r == 2) { return x; }
