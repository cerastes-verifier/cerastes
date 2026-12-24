#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <utility>
struct Y { int a; }; int g() CERASTES_ENSURES(r, r == 4) { CERASTES_CHECK(std::is_nothrow_swappable_v<Y>); return 4; }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
