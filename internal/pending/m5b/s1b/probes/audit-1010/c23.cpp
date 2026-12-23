#include <cerastes.h>
int g;
struct pt { int x; };
int deflt(pt *p = nullptr);
int user(int v = deflt()) CERASTES_ENSURES(true);
int caller() CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { g = 1; int r = user(); CERASTES_CHECK(g == 1); return r; }
