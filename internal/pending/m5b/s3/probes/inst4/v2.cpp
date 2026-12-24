#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <ranges>
struct Y { int a; }; int k(int a) CERASTES_REQUIRES(a > 0 || std::ranges::range<Y>); int *begin(Y y); int *end(Y y); using X = std::conditional_t<std::ranges::range<Y>, short, int>; int g() CERASTES_ENSURES(r, r == 0) { X x = 100000; return x == 100000 ? 0 : 1; }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
