#include <cerastes.h>
int g;
int aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g)) int aa(void), v;
int caller(void) CERASTES_REQUIRES(cerastes_owns(v)) CERASTES_ENSURES(cerastes_owns(v)) { v = 1; return v; }
