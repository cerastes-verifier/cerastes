#include <cerastes.h>
int f(int x) CERASTES_REQUIRES(x > 0
#pragma pack(1)
) { return x; }
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(struct Y); }
