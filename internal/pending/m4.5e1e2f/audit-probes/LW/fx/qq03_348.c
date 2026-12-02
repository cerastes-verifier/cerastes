#include <cerastes.h>
#include <stdlib.h>
struct U { int n; int m[2][3]; };
struct V { struct U u; int k; };
typedef struct U UU;
struct U *mk(void) CERASTES_ENSURES(r, cerastes_owns(r->n)); int g(void) { struct U *p = mk(); p->n = 1; return p->n; }
