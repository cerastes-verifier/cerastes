#include <cerastes.h>
#include <type_traits>
#include <concepts>
struct Y;
int k(int a) CERASTES_REQUIRES(a > 0 || std::is_constructible_v<Y, int>);
struct Y { int a; };
std::conditional_t<std::is_constructible_v<Y, int>, unsigned, int> h(std::conditional_t<std::is_constructible_v<Y, int>, unsigned, int> x) CERASTES_ENSURES(r, r == x) { return x; } int g() CERASTES_ENSURES(r, r == 0) { return h(-1) < 0 ? 0 : 1; }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
