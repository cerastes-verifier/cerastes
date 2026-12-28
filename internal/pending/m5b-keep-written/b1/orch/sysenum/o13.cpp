#include <cerastes.h>
#include <regex>
#define EC std::regex_constants::error_collate
int g = 0;
constexpr int m[2][3] = {{0, 1, 2}, {3, 4, 5}}; int f() CERASTES_ENSURES(r, r == 1) { constexpr int x = m[0][EC]; return x; }
int main() { return f(); }
