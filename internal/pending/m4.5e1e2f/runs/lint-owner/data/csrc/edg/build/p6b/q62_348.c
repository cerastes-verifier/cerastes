#include <cerastes.h>
#include <stdlib.h>
struct U { int n; int m[2][3]; };
struct V { struct U u; int k; };
typedef struct U UU;
int f(struct V *p) CERASTES_REQUIRES(cerastes_reads(p->u.m)) CERASTES_ENSURES(r, cerastes_reads(p->u.m)) { return p->u.m[0][0]; }
