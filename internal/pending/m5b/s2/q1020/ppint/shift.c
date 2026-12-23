#include <cerastes.h>
#if ('a' << 25) < 0
#define V 2
#else
#define V 1
#endif
int h(void) CERASTES_ENSURES(r, r == 2) { return V; }
