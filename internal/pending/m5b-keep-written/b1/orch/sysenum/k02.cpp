#include <cerastes.h>
#include <regex>
int g = 0;
int h1(int a) CERASTES_ENSURES(r, r == 1) { return 1; }
struct P { int* a; int* b; int n; };
#define EC std::regex_constants::error_collate
#define ES std::regex_constants::error_space
constexpr P T[3] = {{&g, &g, 0}, {&g, nullptr, 1}, {&g, &g, 2}}; int f() CERASTES_ENSURES(r, r == 1) { return T[EC].n; }
int main() { return f(); }
