#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
constexpr int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
static_assert(m[0][rc::error_collate] == 2);
int f() CERASTES_ENSURES(r, r == 2) { return 2; }
