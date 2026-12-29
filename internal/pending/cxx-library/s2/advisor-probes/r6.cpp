#include <cerastes.h>
extern "C" int abs(int);
struct S { int x = abs(1); };
int f() CERASTES_ENSURES(r, r == 0) { return noexcept(S()); }
