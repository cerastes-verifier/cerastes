#include <cerastes.h>
#include <stdlib.h>
struct board { int n; int m[2][2]; };
int f(struct board v) CERASTES_REQUIRES(v.m[1][1] == 3) CERASTES_ENSURES(r, r == 3)
{ return v.m[1][1]; }
