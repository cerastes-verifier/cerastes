#include <cerastes.h>
int g;
struct pt { int x; ~pt(); };
int caller() CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { g = 1; { pt a{1}; } CERASTES_CHECK(g == 1); return 0; }
