#include <regex>
#include <cerastes.h>
struct S { int n; int a[3]; };
constexpr S b = {7, {1, 2, 3}};
constexpr int x = b.a[std::regex_constants::error_collate];
int f() CERASTES_ENSURES(r, r == 2) { return x; }
