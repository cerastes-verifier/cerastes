#include <cerastes.h>
extern "C" int abs(int);
int f() CERASTES_ENSURES(r, r == 2) { if constexpr (noexcept(abs(1))) { return 1; } else { return 2; } }
