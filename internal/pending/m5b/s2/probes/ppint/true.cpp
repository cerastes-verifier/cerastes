#include <cerastes.h>
#if -(true << 31) == (true << 31)
#define V 2
#else
#define V 1
#endif
int h() CERASTES_ENSURES(r, r == 2) { return V; }
