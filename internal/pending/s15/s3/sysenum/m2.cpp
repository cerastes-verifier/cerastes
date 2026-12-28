#include <regex>
#include <cerastes.h>
constexpr int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
int f() CERASTES_ENSURES(r, r == 2) { return m[0][std::regex_constants::error_collate]; }
