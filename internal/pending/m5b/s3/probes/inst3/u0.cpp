#include <cerastes.h>
#include <type_traits>
#include <concepts>
#include <utility>
struct Y { int a; }; using X = std::conditional_t<std::is_empty_v<Y>, char, int>; int g() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(X); }
#ifdef MAIN
#include <cstdio>
int main() { std::printf("%d\n", g()); }
#endif
