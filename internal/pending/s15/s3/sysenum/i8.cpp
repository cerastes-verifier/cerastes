#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
struct P { int x; int y; };
constexpr P t[2] = {{1, 2}, {3, 4}};
int f() CERASTES_ENSURES(r, r == 3) { switch (3) { case t[rc::error_collate].x: return 3; default: return 0; } }
