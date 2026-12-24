#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <utility>
struct Y { int a; }; int k(int a) CERASTES_REQUIRES(sizeof(std::conditional_t<std::is_nothrow_swappable_v<Y>, char, int>) > 0 && a > 0); void swap(Y&, Y&); int g() CERASTES_ENSURES(r, r == 1) { return (int)sizeof(std::conditional_t<std::is_nothrow_swappable_v<Y>, char, int>); }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
