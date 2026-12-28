#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
struct P { int x; int y; };
constexpr P t[2] = {{rc::error_collate, 7}, {1, 2}};
int f() CERASTES_ENSURES(r, r == 1) { return t[0].x; }
