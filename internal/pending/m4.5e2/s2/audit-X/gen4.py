import os
PRE = '''#include <cerastes.h>
#include <stddef.h>
struct P {
  int x;
  int y;
};
void sink(struct P *)
{
  (void)0;
}
'''
RNG = '''    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
'''
RNG1 = '''    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
'''
files = {}
# ---- C: calls, verified forms
files['c01_null_cond_ok.c'] = PRE + '''void f(struct P *p, int n, int c)
''' + RNG1 + '''{
  (void)n;
  sink(NULL);
  sink(c ? p : NULL);
  sink(c ? &p[0] : p);
  sink(((void)0, p));
}
'''
files['c02_nested_ok.c'] = PRE + '''struct S {
  int a;
  struct P t;
};
struct A {
  int n;
  struct P e[2];
};
void sinks(struct S *)
{
  (void)0;
}
void sinka(struct A *)
{
  (void)0;
}
void f(void)
{
  struct S s = {1, {2, 3}};
  sink(&s.t);
  sinks(&s);
  struct A a = {0, {{1, 2}, {3, 4}}};
  sinka(&a);
  sink(&a.e[0]);
  sink(&a.e[1]);
  sink(&a.e[2]);
  sink(a.e);
}
void g(struct S *q, struct A *r, int i)
    CERASTES_REQUIRES(cerastes_owns(*q) && cerastes_owns(*r) && 0 <= i && i < 2)
    CERASTES_ENSURES(cerastes_owns(*q) && cerastes_owns(*r))
{
  sink(&q->t);
  sinks(q);
  sinka(r);
  sink(&r->e[i]);
}
'''
files['c03_global_ok.c'] = PRE + '''struct P g;
struct P ga[3];
void f(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  sink(&g);
  sink(&ga[i]);
  sink(ga);
  sink(&ga[3]);
}
'''
files['c04_local_array_ok.c'] = PRE + '''void f(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
{
  struct P v[3] = {{0, 0}, {0, 0}, {0, 0}};
  sink(&v[1]);
  sink(v + 2);
  sink(v + 3);
  sink(&v[3]);
  sink(&v[i]);
  sink(v + i);
  struct P *q = v + 3;
  sink(q - 1);
  sink(q - i);
  q--;
  sink(q);
}
'''
files['c05_range_arith_ok.c'] = PRE + '''void f(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  sink(p + i);
  sink(&p[i]);
  struct P *q = p + n;
  sink(q - 1);
  sink(q - (n - i));
  struct P *w = p;
  w += i;
  sink(w);
}
'''
files['c06_heap_ok.c'] = '''#include <cerastes.h>
#include <stdlib.h>
struct P {
  int x;
  int y;
};
void sink(struct P *)
{
  (void)0;
}
void f(void)
{
  struct P *h = malloc(sizeof(struct P));
  if (h == NULL) {
    return;
  }
  sink(h);
  h->x = 1;
  sink(h);
  free(h);
}
void k(void)
{
  struct P *h = calloc(1, sizeof(struct P));
  sink(h);
  free(h);
}
'''
files['c07_misc_ok.c'] = PRE + '''int cnt(struct P *)
{
  return 0;
}
void ext(struct P *q)
    CERASTES_REQUIRES(cerastes_live(q))
    CERASTES_ENSURES(cerastes_live(q));
void rec(struct P *q, int n)
    CERASTES_REQUIRES(cerastes_live(q) && 0 <= n)
    CERASTES_ENSURES(cerastes_live(q))
    CERASTES_DECREASES(n)
{
  if (n > 0) {
    rec(q, n - 1);
  }
}
int f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int z = cnt(&p[0]) + p[0].x % 2;
  ext(&p[n - 1]);
  rec(p, 3);
  return z;
}
'''
# wrong twins
files['c11_arith_wrong.c'] = PRE + '''void f(struct P *p, int n)
''' + RNG + '''{
  sink(p + n);
}
'''
files['c12_arith_local_wrong.c'] = PRE + '''void f(struct P *p, int n)
''' + RNG + '''{
  struct P *q = p;
  q += n;
  sink(q);
}
'''
files['c13_cond_wrong.c'] = PRE + '''void f(struct P *p, int n, int c)
''' + RNG1 + '''{
  sink(c ? &p[n] : p);
}
'''
files['c14_comma_wrong.c'] = PRE + '''void f(struct P *p, int n)
''' + RNG + '''{
  sink(((void)0, &p[n]));
}
'''
files['c15_expr_wrong.c'] = PRE + '''int cnt(struct P *)
{
  return 0;
}
int f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int z = cnt(&p[n]) + p[0].x % 2;
  return z;
}
'''
files['c16_rec_wrong.c'] = PRE + '''void walk(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
    CERASTES_DECREASES(n)
{
  if (n > 0) {
    walk(&p[1], n - 1);
  }
}
'''
files['c16b_rec_ok.c'] = PRE + '''void walk(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
    CERASTES_DECREASES(n)
{
  if (n > 1) {
    walk(&p[1], n - 1);
  }
}
'''
files['c17_bodiless_wrong.c'] = PRE + '''void ext(struct P *q);
void f(struct P *p, int n)
''' + RNG + '''{
  ext(&p[n]);
}
'''
files['c18_sub_wrong.c'] = PRE + '''void f(struct P *p, int n)
''' + RNG1 + '''{
  struct P *q = p + 1;
  sink(q - 1);
  sink(q + (n - 1));
}
'''
# ---- D: double reports
files['d01_owns_callee.c'] = PRE + '''void own(struct P *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  q->x = 1;
}
void f(struct P *p, int n)
''' + RNG + '''{
  own(&p[n]);
}
'''
files['d02_reads_callee.c'] = PRE + '''int rd(struct P *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*q))
{
  return q->x;
}
int f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return rd(&p[n]);
}
'''
files['d03_range_callee.c'] = PRE + '''void one(struct P *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && m == 1)
    CERASTES_ENSURES(cerastes_owns_range(q, m))
{
  (void)q;
  (void)m;
}
void f(struct P *p, int n)
''' + RNG + '''{
  one(&p[n], 1);
}
'''
files['d04_uninit.c'] = PRE + '''void f(void)
{
  struct P *q;
  sink(q);
}
'''
files['d05_freed.c'] = '''#include <cerastes.h>
#include <stdlib.h>
struct P {
  int x;
  int y;
};
void sink(struct P *)
{
  (void)0;
}
void f(void)
{
  struct P *h = malloc(sizeof(struct P));
  if (h == NULL) {
    return;
  }
  free(h);
  sink(h);
}
'''
files['d06_scope.c'] = PRE + '''void f(void)
{
  struct P *q = NULL;
  {
    struct P s = {0, 0};
    q = &s;
  }
  sink(q);
}
'''
files['d07_cell_owns_callee.c'] = PRE + '''void own(struct P *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  q->x = 1;
}
void f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  own(&p[1]);
}
'''
files['d08_noatom_param.c'] = PRE + '''void f(struct P *p)
{
  sink(p);
}
'''
# ---- T: texts
files['t01_macro.c'] = PRE + '''#define LAST(p, n) (&(p)[n])
#define PASS(q) sink(q)
void f(struct P *p, int n)
''' + RNG + '''{
  sink(LAST(p, n));
}
void g(struct P *p, int n)
''' + RNG + '''{
  PASS(&p[n]);
}
struct P *h(struct P *p, int n)
''' + RNG.replace('CERASTES_ENSURES(', 'CERASTES_ENSURES(r, ') + '''{
  return LAST(p, n);
}
'''
for name, text in files.items():
    with open(os.path.join('p', name), 'w') as f:
        f.write(text)
print(len(files), 'files')
