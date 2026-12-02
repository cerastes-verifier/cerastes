#include <cerastes.h>
#include <stdlib.h>
struct U { int n; int m[2][3]; };
struct V { struct U u; int k; };
typedef struct U UU;
int f(struct V *p) CERASTES_REQUIRES(cerastes_owns(p->u)) CERASTES_ENSURES(r, cerastes_owns(p->u)) { return p->u.n; }
