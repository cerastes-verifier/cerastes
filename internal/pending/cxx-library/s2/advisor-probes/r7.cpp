#include <cerastes.h>
extern "C" CERASTES_PURE int abs(int x) { return x; }
constexpr bool b = noexcept(abs(1));
int f() CERASTES_ENSURES(r, r == 2) { return b ? 1 : 2; }
