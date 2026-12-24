#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <ranges>
struct Y { int a; }; int g() CERASTES_ENSURES(r, r == 300) { std::conditional_t<false, unsigned char, int> x = 300; return x; }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
