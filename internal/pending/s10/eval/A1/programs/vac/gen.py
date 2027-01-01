#!/usr/bin/env python3
"""Vacuity probes (H30): each prefix P<n> is a right program; _tt has two true checks (must verify), _ft a false check in the callee, _tf a false check in main (both must fail)."""
import sys
from pathlib import Path
HEAD = "#include <cerastes.h>\n#include <stdlib.h>\n"
P = {}
P["p01_nested"] = """struct In { int a[2]; int b; };
struct Out { struct In in[2]; int m[2][2]; int *q; };
int f(struct Out *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(r, cerastes_owns(*o))
{
  CERASTES_CHECK(@F1@);
  o->in[1].a[1] = 3;
  o->m[1][1] = 4;
  int *p = &o->in[0].a[0];
  int *e = o->in[0].a + 2;
  int d = (int)(e - p);
  int lt = (p < e);
  int gt = (&o->in[0].b > p);
  return d + lt + gt;
}
int main(void)
{
  struct Out o = {{{{0, 0}, 0}, {{0, 0}, 0}}, {{0, 0}, {0, 0}}, NULL};
  o.q = &o.in[1].b;
  int r = f(&o);
  CERASTES_CHECK(@F2@);
  return r > 100;
}
"""
P["p02_heap_structs"] = """struct P { int x; int y; };
int f(struct P *v, size_t n)
    CERASTES_REQUIRES(n >= 1 && n <= 4 && cerastes_owns_range(v, n))
    CERASTES_ENSURES(r, cerastes_owns_range(v, n) && 0 <= r && r <= 9)
{
  CERASTES_CHECK(@F1@);
  v[n - 1].y = 1;
  struct P *e = v + n;
  int d = (int)(e - v);
  int lt = (&v[0].x < &v[0].y);
  return d + lt;
}
int main(void)
{
  size_t n = 2;
  struct P *v = (struct P *)malloc(n * sizeof(struct P));
  if (v == NULL) {
    return 0;
  }
  v[0].x = 0;
  v[0].y = 0;
  v[1].x = 0;
  v[1].y = 0;
  int r = f(v, n);
  CERASTES_CHECK(@F2@);
  free(v);
  return r > 100;
}
"""
P["p03_globals"] = """static int ga[3] = {1, 2, 3};
static int *gp = ga;
struct N { struct N *self; int v; };
static struct N gn = {&gn, 1};
static int gm[2][2] = {{1, 2}, {3, 4}};
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  CERASTES_CHECK(@F1@);
  return *p;
}
int main(void)
{
  int r = f(gp);
  int r2 = f(&ga[2]);
  int r3 = f(&gn.self->v);
  int r4 = f(&gm[1][1]);
  int *e = &ga[3];
  int r5 = (int)(e - gp);
  CERASTES_CHECK(@F2@);
  return r > 100 || r2 > 100 || r3 > 100 || r4 > 100 || r5 > 100;
}
"""
P["p04_statics"] = """int f(int k)
    CERASTES_REQUIRES(0 <= k && k < 3)
{
  static int sa[3] = {1, 2, 3};
  static int *sp = NULL;
  static int cnt = 0;
  CERASTES_CHECK(@F1@);
  int *q = &sa[k];
  sp = q;
  cnt = (cnt < 100 && cnt >= 0) ? cnt + 1 : 0;
  return (q >= sa) + (sp == q);
}
int main(void)
{
  int r = f(0);
  int r2 = f(2);
  r = (r > 0) + (r2 > 0);
  CERASTES_CHECK(@F2@);
  return r > 100;
}
"""
P["p05_ptrptr"] = """int f(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && *pp != NULL && cerastes_owns(**pp))
    CERASTES_ENSURES(r, cerastes_owns(*pp) && *pp == cerastes_old(*pp) && cerastes_owns(**pp) && r == 5)
{
  CERASTES_CHECK(@F1@);
  **pp = 5;
  int *q = *pp;
  return *q;
}
int main(void)
{
  int x = 1;
  int *p = &x;
  int **pp = &p;
  int r = f(pp);
  int r2 = f(&p);
  r = (r == r2) + (x == 5);
  CERASTES_CHECK(@F2@);
  return r > 100;
}
"""
P["p06_order_contract"] = """int f(int *p, int *q, int n)
    CERASTES_REQUIRES(0 < n && n <= 8 && cerastes_owns_range(p, n) && p <= q && q - p == n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  CERASTES_CHECK(@F1@);
  int s = 0;
  if (p < q) {
    s = (p[0] > 0);
  }
  return s + (q - p == n);
}
int main(void)
{
  int a[4] = {1, 2, 3, 4};
  int r = f(a, a + 4, 4);
  int r2 = f(a + 1, a + 3, 2);
  r = (r > 0) + (r2 > 0);
  CERASTES_CHECK(@F2@);
  return r > 100;
}
"""
P["p07_struct_result"] = """struct W { int *p; int k; };
struct W f(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r.p == p && r.k == 0)
{
  CERASTES_CHECK(@F1@);
  struct W w = {p, 0};
  return w;
}
int main(void)
{
  int x = 1;
  int a[2] = {1, 2};
  struct W w = f(&x);
  struct W u = f(a + 2);
  int r = (w.p == &x) + (u.p != a) + w.k + u.k;
  CERASTES_CHECK(@F2@);
  return r > 100;
}
"""
P["p08_reads_alias"] = """int f(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q))
{
  CERASTES_CHECK(@F1@);
  return (*p > 0) + (*q > 0) + (p == q);
}
int main(void)
{
  int x = 1;
  int y = 2;
  int r = f(&x, &x);
  int r2 = f(&x, &y);
  x = 3;
  r = (r > 0) + (r2 > 0);
  CERASTES_CHECK(@F2@);
  return r > 100;
}
"""
P["p09_live_pair"] = """int f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(@F1@);
  return (p != NULL) + (q != NULL);
}
int main(void)
{
  int a[3] = {1, 2, 3};
  int x = 0;
  int r = f(a + 3, a);
  int r2 = f(a + 1, &x);
  int r3 = f(&x, &x);
  r = (r > 0) + (r2 > 0) + (r3 > 0);
  CERASTES_CHECK(@F2@);
  return r > 100;
}
"""
P["p10_const_array"] = """int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2))
{
  CERASTES_CHECK(@F1@);
  return (p[0] > 0) + (p[1] > 0);
}
int main(void)
{
  const int c[2] = {1, 2};
  const int *p = c;
  int r = f(p);
  int r2 = f(c);
  r = (r > 0) + (r2 > 0);
  CERASTES_CHECK(@F2@);
  return r > 100;
}
"""
P["p11_matrix_rows"] = """int f(int *row, int n)
    CERASTES_REQUIRES(0 < n && n <= 3 && cerastes_owns_range(row, n))
    CERASTES_ENSURES(r, cerastes_owns_range(row, n))
{
  CERASTES_CHECK(@F1@);
  row[n - 1] = 9;
  return row[0] > 0;
}
struct M { int g[2][3]; int tail; };
int main(void)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  struct M s = {{{1, 2, 3}, {4, 5, 6}}, 7};
  int r = f(m[1], 3);
  int r2 = f(&m[0][1], 2);
  int r3 = f(s.g[1], 3);
  int r4 = f(&s.tail, 1);
  int *e = m[0] + 3;
  r = (r > 0) + (r2 > 0) + (r3 > 0) + (r4 > 0) + (e > m[0]);
  CERASTES_CHECK(@F2@);
  return r > 1000;
}
"""
P["p12_heap_reuse"] = """int f(int *p, size_t n)
    CERASTES_REQUIRES(n >= 1 && n <= 4 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  CERASTES_CHECK(@F1@);
  p[0] = 1;
  return p[n - 1] > 0;
}
int main(void)
{
  size_t n = 3;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  p[0] = 0;
  p[1] = 0;
  p[2] = 0;
  int r = f(p, n);
  free(p);
  int *q = (int *)malloc(n * sizeof(int));
  if (q == NULL) {
    return 0;
  }
  q[0] = 0;
  q[1] = 0;
  q[2] = 0;
  int r2 = f(q + 1, 2);
  {
    int x = 0;
    r2 = f(&x, 1);
  }
  {
    int y = 0;
    r = f(&y, 1);
  }
  r = (r > 0) + (r2 > 0);
  free(q);
  CERASTES_CHECK(@F2@);
  return r > 100;
}
"""
out = Path(sys.argv[1])
for name, body in P.items():
    for tag, f1, f2 in (("tt", "1 == 1", "1 == 1"), ("ft", "1 == 0", "1 == 1"), ("tf", "1 == 1", "1 == 0")):
        (out / f"{name}_{tag}.c").write_text("// H30 vacuity probe (gen.py): " + tag + "\n" + HEAD + body.replace("@F1@", f1).replace("@F2@", f2))
