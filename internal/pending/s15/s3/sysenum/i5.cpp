#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
constexpr int m[3] = {1, 2, 3};
constexpr int x = m[rc::error_collate];
int f() CERASTES_ENSURES(r, r == 2) { return x; }
