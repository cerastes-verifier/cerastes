#include <cerastes.h>
extern "C" int abs(int x);
int f() CERASTES_ENSURES(r, r == 2) { return noexcept(noexcept(abs(1))) ? 1 : 2; }
template <bool> struct Q { int v; };
template <> struct Q<true> { char v; };
int g() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(Q<noexcept(abs(1))>); }
int h() noexcept(noexcept(abs(1)));
using U = decltype(h);
int k() CERASTES_ENSURES(r, r == 4) { char a[noexcept(abs(1)) + 1]; return (int)sizeof(a) + 3; }
