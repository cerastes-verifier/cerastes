#include <cerastes.h>
extern "C" int abs(int);
struct S { int x = abs(1); };
constexpr bool b = noexcept(S());
int f() CERASTES_ENSURES(r, r == 2) { return b ? 1 : 2; }
