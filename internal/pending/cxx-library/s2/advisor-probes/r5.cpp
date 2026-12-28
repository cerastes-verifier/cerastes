#include <cerastes.h>
extern "C" int abs(int);
int g(int) noexcept(noexcept(abs(1)));
constexpr bool b = noexcept(g(1));
int f() CERASTES_ENSURES(r, r == 2) { return b ? 1 : 2; }
