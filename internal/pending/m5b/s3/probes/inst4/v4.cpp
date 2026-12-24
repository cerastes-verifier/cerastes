#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <ranges>
struct Y { int a; }; int k(int a) CERASTES_REQUIRES(a > 0 || std::ranges::range<Y>); int *begin(Y y); int *end(Y y); struct Z { std::conditional_t<std::ranges::range<Y>, unsigned char, int> m; }; int g() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(Z); }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
