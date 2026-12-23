#include <cerastes.h>
#if ((1 < 2) << 31) < 0
#define V 2
#else
#define V 1
#endif
int h() CERASTES_ENSURES(r, r == 2) { return V; }
