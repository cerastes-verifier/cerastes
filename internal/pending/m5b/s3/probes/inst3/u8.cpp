#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <utility>
struct Y { int a; }; int k(int a) CERASTES_REQUIRES(a > 0 || std::is_nothrow_swappable_v<Y>);  int g() CERASTES_ENSURES(r, r == 4) { return 4; }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
