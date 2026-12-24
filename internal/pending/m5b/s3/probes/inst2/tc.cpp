#include <cerastes.h>
#include <type_traits>
#include <concepts>
struct Y;
int k(int a) CERASTES_REQUIRES(a > 0 || sizeof(std::conditional_t<std::is_constructible_v<Y, int>, char, int>) > 0);
struct Y { int a; };
using X = std::conditional_t<std::is_constructible_v<Y, int>, char, int>; int g() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(X); }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
