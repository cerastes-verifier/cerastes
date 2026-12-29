#include <cerastes.h>
extern "C" int abs(int);
constexpr int a = noexcept(abs(1)) ? 1 : 2;
int f() CERASTES_ENSURES(r, r == 2) { return a; }
