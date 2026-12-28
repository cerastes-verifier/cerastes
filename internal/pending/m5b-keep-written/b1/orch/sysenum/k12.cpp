#include <cerastes.h>
#include <regex>
int g = 0;
int h1(int a) CERASTES_ENSURES(r, r == 1) { return 1; }
struct P { int* a; int* b; int n; };
#define EC std::regex_constants::error_collate
#define ES std::regex_constants::error_space
constexpr int* q[3] = {&g, nullptr, &g}; int f() CERASTES_ENSURES(r, r == 1) { if (q[EC] == nullptr) { return 1; } return 0; }
int main() { return f(); }
