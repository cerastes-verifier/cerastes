#include <cerastes.h>
#include <type_traits>
#include <concepts>
struct Y;
int k(int a) CERASTES_REQUIRES(a > 0 || std::is_constructible_v<Y, int>);
struct Y { int a; };
int g() CERASTES_ENSURES(r, r == 0) { std::conditional_t<std::is_constructible_v<Y, int>, unsigned char, int> x = 256 * 0; int y = (int)sizeof(x); return y == 4 ? 0 : 1; }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
