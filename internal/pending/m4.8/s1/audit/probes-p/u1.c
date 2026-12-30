#include <cerastes.h>
static int ga[4];
int inside(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p)) { return p >= ga; }
int inside2(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p)) { CERASTES_CHECK(!(p < ga)); return 0; }
int main(void) { return 0; }
