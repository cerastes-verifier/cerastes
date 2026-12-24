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
  { lim_fn *k = o.lim; r = use_lim(c, k); }
  { lim_fn *k = *pl; r = use_lim(c, k); }
  { lim_fn *k = o.tab[i]; r = use_lim(c, k); }
  { lim_fn *k = i ? o.lim : o.tab[0]; r = use_lim(c, k); }
  { lim_fn *k = i ? a : NULL; r = use_lim(c, k); }
  (void)pw;
  return r;
}
