#include <cerastes.h>
int g;
void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0);
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0) void aa(void), bb(void);
void bb(void) { }
