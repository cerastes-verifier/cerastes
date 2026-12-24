#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <utility>
struct Y; int k(int a) CERASTES_REQUIRES(a > 0 || std::equality_comparable<Y>); struct Y { int a; bool operator==(const Y&) const = default; }; using X = std::conditional_t<std::equality_comparable<Y>, char, int>; int g() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(X); }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
