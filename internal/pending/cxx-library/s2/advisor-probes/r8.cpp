#include <cerastes.h>
extern "C" constexpr int abs(int x) { return x; }
int f() CERASTES_ENSURES(r, r == 2) { return noexcept(abs(1)) ? 1 : 2; }
