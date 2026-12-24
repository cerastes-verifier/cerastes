#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <utility>
struct Y { int a; }; int k(int a) CERASTES_REQUIRES(a > 0 || std::is_nothrow_swappable_v<Y>); void swap(Y&, Y&); using X = std::conditional_t<std::is_nothrow_swappable_v<Y>, char, int>; int g() CERASTES_ENSURES(r, r == 1) { return (int)sizeof(X); }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
