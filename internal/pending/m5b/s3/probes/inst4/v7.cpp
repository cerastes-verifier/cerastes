#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <ranges>
struct Y { int a; }; int k(int a) CERASTES_REQUIRES(a > 0 || std::ranges::range<Y>); int *begin(Y y); int *end(Y y); int g() CERASTES_ENSURES(r, r == 0) { std::enable_if_t<!std::ranges::range<Y>, int> x = 0; return x; }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
