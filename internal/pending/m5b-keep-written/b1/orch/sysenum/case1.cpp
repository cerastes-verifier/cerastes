#include <cerastes.h>
#include <regex>
constexpr int T[3] = {7, 1, 7};
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 5) { switch (n) { case T[std::regex_constants::error_collate]: return 5; default: return 6; } }
int main() { return f(1); }
