#include <cerastes.h>
struct pt { int x; };
int g;
void touch(int *p CERASTES_REF_TO_UNINIT);
int caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { int a; g = 1; touch(&a); CERASTES_CHECK(g == 1); return 0; }
