#include "pre.h"
struct bits {
  unsigned a : 3;
  int b;
};
struct vol {
  volatile int v;
  int w;
};
volatile int gv;
_Atomic int ga;
int gi;
#ifdef __cplusplus
int &gr = gi;
#endif
void t(struct cell *c, int i, struct vol *pv)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(cell(c))
{
  struct bits bf;
  bf.b = 1;
  cell_set(c, bf.a);        /* L22 bit-field */
  cell_set(c, gv);          /* L23 volatile global */
  cell_set(c, pv->v);       /* L24 volatile member */
  cell_set(c, ga);          /* L25 atomic */
  volatile int lv = 3;
  cell_set(c, lv + 1);      /* L27 volatile local under + */
  const volatile int *q = &gv;
  cell_set(c, *q);          /* L29 */
#ifdef __cplusplus
  cell_set(c, gr);          /* L31 reference */
  int &lr = i;
  cell_set(c, lr + 1);      /* L33 */
#endif
  double d = 1.5;
  cell_set(c, i < d);       /* L36 */
  cell_set(c, (int)d);      /* L37 */
  cell_set(c, i + (int)d);  /* L38 */
  float fl = 2.0f;
  cell_set(c, fl == fl);    /* L40 */
  cell_set(c, !d);          /* L41 */
  cell_set(c, d ? 1 : 2);   /* L42 */
  cell_set(c, d && i);      /* L43 */
}
