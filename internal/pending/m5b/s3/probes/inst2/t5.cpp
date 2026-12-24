#include <cerastes.h>
#include <type_traits>
#include <concepts>
struct Y;
int k(int a) CERASTES_REQUIRES(a > 0 || std::is_constructible_v<Y, int>);
struct Y { int a; };
int g() CERASTES_ENSURES(r, r == 8) { int a[std::is_constructible_v<Y, int> ? 1 : 2]; return (int)sizeof(a); }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
