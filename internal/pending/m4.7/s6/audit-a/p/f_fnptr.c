#include "pre.h"
typedef int lim_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1);
typedef int wide_fn(int x)
    CERASTES_REQUIRES(-5 <= x && x < 5)
    CERASTES_ENSURES(r, r == x - 1);
typedef int plain_fn(int x);
struct ops {
  lim_fn *lim;
  wide_fn *wide;
  plain_fn *plain;
  lim_fn *tab[2];
};
int use_lim(struct cell *c, lim_fn *k)
    CERASTES_REQUIRES(cell(c) && k != NULL)
    CERASTES_ENSURES(r, cell(c) && r == 51)
{
  return k(50);
}
int t(struct cell *c, lim_fn *a, wide_fn *b, plain_fn *p, int i)
    CERASTES_REQUIRES(cell(c) && a != NULL && b != NULL && p != NULL && 0 <= i && i < 2)
    CERASTES_ENSURES(r, cell(c))
{
  struct ops o;
  o.lim = a;
  o.wide = b;
  o.plain = p;
  o.tab[0] = a;
  o.tab[1] = a;
  lim_fn *la = a;
  wide_fn *lb = b;
  lim_fn **pl = &la;
  wide_fn **pw = &lb;
  int r = 0;
  r = use_lim(c, o.lim);                 /* L37 */
  r = use_lim(c, o.wide);                /* L38 */
  r = use_lim(c, o.plain);               /* L39 */
  r = use_lim(c, *pl);                   /* L40 */
  r = use_lim(c, *pw);                   /* L41 */
  r = use_lim(c, o.tab[i]);              /* L42 */
  r = use_lim(c, i ? o.lim : o.wide);    /* L43 */
  r = use_lim(c, i ? o.wide : o.wide);   /* L44 */
  r = use_lim(c, (lim_fn *)o.wide);      /* L45 */
  r = use_lim(c, i ? o.lim : o.tab[0]);  /* L46 */
  r = use_lim(c, b);                     /* L47 */
  r = use_lim(c, i ? a : NULL);          /* L48 */
  r = use_lim(c, o.lim + 0);             /* L49 */
  r = use_lim(c, *o.lim);                /* L50 */
  r = use_lim(c, &*o.lim);               /* L51 */
  r = use_lim(c, i ? b : NULL);          /* L52 */
  r = use_lim(c, i ? o.wide : NULL);     /* L53 */
  r = use_lim(c, i ? NULL : o.wide);     /* L54 */
  r = use_lim(c, i ? (i ? o.wide : NULL) : NULL);  /* L55 */
  r = use_lim(c, i ? o.lim : (i ? NULL : o.wide));  /* L56 */
  return r;
}
