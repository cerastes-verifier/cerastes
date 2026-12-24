#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <utility>
struct Y { int a; }; void swap(Y&, Y&); int g() CERASTES_ENSURES(r, r == 4) { return 4; }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
