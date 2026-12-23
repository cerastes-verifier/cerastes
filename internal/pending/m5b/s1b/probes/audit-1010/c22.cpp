#include <cerastes.h>
int g;
struct pt { int x; };
bool operator==(const pt &a, const pt &b);
int caller() CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { g = 1; pt a{1}; pt b{1}; bool e = (a == b); CERASTES_CHECK(g == 1); return e; }
