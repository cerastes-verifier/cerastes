#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) CERASTES_REQUIRES(x < INT_MAX) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
static int dec(int x) CERASTES_REQUIRES(x > INT_MIN) CERASTES_ENSURES(r, r == x - 1) { return x - 1; }
CERASTES_PURE bool f1(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i] == t[0]; }
CERASTES_PURE bool f2(int i, unop *t, int n) { return !(0 <= i && i < n) || (t[i] ? true : false); }
CERASTES_PURE bool f3(int i, unop *t, int n) { return !(0 <= i && i < n) || *t != NULL; }
CERASTES_PURE bool f4(int i, unop *t, int n) { return !(0 <= i && i < n) || !!t[i]; }
CERASTES_PURE bool f5(int i, unop *t, int n) { return !(0 <= i && i < n) || (i > 0 ? t[i] : t[0]) != NULL; }
CERASTES_PURE bool f6(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i] < t[0]; }
CERASTES_PURE bool f7(int i, unop *t, int n) { return !(0 <= i && i < n) || (long)t[i] != 0; }
CERASTES_PURE bool f8(int i, unop *t, int n) { unop p = t[i]; return !(0 <= i && i < n) || p != NULL; }
CERASTES_PURE bool f9(int i, unop *t, unop q) { return i != 0 || t[i] == q; }
CERASTES_PURE bool f10(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i] == inc; }
CERASTES_PURE bool f11(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i](1) == 2; }
CERASTES_PURE bool f12(int i, unop *t, unop *u) { return i != 0 || t == u; }
CERASTES_PURE bool f13(int i, unop *t, int n) { return !(0 <= i && i < n) || (t + i) != NULL; }
CERASTES_PURE bool f14(int i, unop *t, int n) { return !(0 <= i && i < n) || *(t + i) != NULL; }
static int run(unop *t, unop *u, unop q, int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(t, n) && cerastes_reads_range(u, n)
    && cerastes_forall(f1, t, n)
    && cerastes_forall(f2, t, n)
    && cerastes_forall(f3, t, n)
    && cerastes_forall(f4, t, n)
    && cerastes_forall(f5, t, n)
    && cerastes_forall(f6, t, n)
    && cerastes_forall(f7, t, n)
    && cerastes_forall(f8, t, n)
    && cerastes_forall(f9, t, q)
    && cerastes_forall(f10, t, n)
    && cerastes_forall(f11, t, n)
    && cerastes_forall(f12, t, u)
    && cerastes_forall(f13, t, n)
    && cerastes_forall(f14, t, n)
    ) CERASTES_ENSURES(cerastes_reads_range(t, n) && cerastes_reads_range(u, n))
{
  (void)q;
  return t[0] != NULL;
}
int main(void) { unop t[2] = {inc, dec}; unop u[2] = {inc, dec}; return run(t, u, inc, 2); }
