#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
constexpr int k = rc::error_collate;
constexpr int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
constexpr int x = m[0][k];
int f() CERASTES_ENSURES(r, r == 2) { return x; }
