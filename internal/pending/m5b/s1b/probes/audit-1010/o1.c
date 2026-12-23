#include <cerastes.h>
int g;
void aa(void) CERASTES_REQUIRES(g > 0);
CERASTES_REQUIRES(g > 0) void aa(void), bb(void) CERASTES_ENSURES(1);
CERASTES_REQUIRES(g > 0) void bb(void) CERASTES_ENSURES(1);
void caller(void) { bb(); }
