#include <cerastes.h>
int g(int a) CERASTES_REQUIRES(a > 0
#pragma pack(1)
) CERASTES_ENSURES(r, r == a) { return a; }
struct S { char c; int i; };
int f(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(struct S); }
