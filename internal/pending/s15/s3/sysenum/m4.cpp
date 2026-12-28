#include <regex>
#include <cerastes.h>
struct P { int x; int y; };
constexpr P t[2] = {{1, 2}, {3, 4}};
constexpr int x = t[std::regex_constants::error_collate].x;
int f() CERASTES_ENSURES(r, r == 3) { return x; }
