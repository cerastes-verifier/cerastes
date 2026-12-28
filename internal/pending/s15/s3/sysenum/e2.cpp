#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
constexpr int a[2][2] = {{rc::error_collate, 7}, {1, 2}};
int f() CERASTES_ENSURES(r, r == 1) { return a[0][0]; }
