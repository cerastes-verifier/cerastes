#include <cerastes.h>
struct pos { int x; int y; };
struct item { bool used; int value; };
struct part { int val[4]; int n; };
struct table { int len; int val[4]; struct part in; struct table *next; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool zero_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
CERASTES_PURE bool item_ok(int i, const struct item *p, int n) { return !(0 <= i && i < n) || !p[i].used || p[i].value >= 0; }
CERASTES_PURE bool item_free(int i, const struct item *p, int n) { return !(0 <= i && i < n) || !p[i].used; }
CERASTES_PURE bool value_kept(int i, const struct item *p, int n) { return !(0 <= i && i < n) || p[i].value == cerastes_old(p[i].value); }
CERASTES_PURE bool elem_kept(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == cerastes_old(a[i]); }
struct table config;
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int least(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n) && cerastes_forall(ge_first, a, n))
{ return a[0]; }
int f(void) CERASTES_ENSURES(r, r == 0)
{ int s[4] = {0, 1, 2, 3};
  CERASTES_CHECK(least(s, 4) == 0); return 0; }
