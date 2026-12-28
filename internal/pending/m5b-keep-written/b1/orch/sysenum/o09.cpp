#include <cerastes.h>
#include <regex>
#define EC std::regex_constants::error_collate
int g = 0;
struct S { int n; int m; }; constexpr S T[3] = {{0, 0}, {1, 1}, {2, 2}}; static_assert(T[EC].n == 1 || T[EC].n == 0); int f() CERASTES_ENSURES(r, r == 1) { constexpr int x = T[EC].n; return x; }
int main() { return f(); }
