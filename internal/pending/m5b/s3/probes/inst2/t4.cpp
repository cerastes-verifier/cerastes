#include <cerastes.h>
#include <type_traits>
#include <concepts>
struct Y;
int k(int a) CERASTES_REQUIRES(a > 0 || std::is_constructible_v<Y, int>);
struct Y { int a; };
enum E { A = std::is_constructible_v<Y, int> ? 1 : 0 }; int g() CERASTES_ENSURES(r, r == 0) { return A; }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
