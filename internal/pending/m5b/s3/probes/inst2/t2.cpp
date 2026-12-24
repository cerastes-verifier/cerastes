#include <cerastes.h>
#include <type_traits>
#include <concepts>
struct Y;
int k(int a) CERASTES_REQUIRES(a > 0 || std::is_constructible_v<Y, int>);
struct Y { int a; };
int g() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::conditional_t<std::is_constructible_v<Y, int>, char, int>); }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
