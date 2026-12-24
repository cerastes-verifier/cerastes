#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
static int gx;
_Noreturn inline void stop(void) { for (;;) CERASTES_DECREASES(0) { } }
int main(void) { gx = 1; if (gx == 2) { stop(); } CERASTES_CHECK(gx == 1); return 0; }
