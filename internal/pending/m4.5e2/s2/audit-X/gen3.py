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
# ---- G: gaps
files['g01_leaf_pass.c'] = PRE + '''struct H {
  struct P *q;
  int k;
};
void takes(struct H)
{
  (void)0;
}
void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  struct H h = {&p[n], 0};
  takes(h);
}
'''
files['g02_leaf_pass_literal.c'] = PRE + '''struct H {
  struct P *q;
  int k;
};
void takes(struct H)
{
  (void)0;
}
void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  takes((struct H){&p[n], 0});
}
'''
files['g03_leaf_return.c'] = PRE + '''struct H {
  struct P *q;
  int k;
};
struct H mk(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  struct H h = {&p[n], 0};
  return h;
}
'''
files['g04_leaf_ok.c'] = PRE + '''struct H {
  struct P *q;
  int k;
};
void takes(struct H)
{
  (void)0;
}
void f(struct P *p, int n)
''' + RNG1 + '''{
  (void)n;
  struct H h = {&p[0], 0};
  takes(h);
}
struct H mk(struct P *p, int n)
''' + RNG1 + '''{
  (void)n;
  struct H h = {&p[0], 0};
  return h;
}
'''
files['g05_member_int.c'] = PRE + '''void sinki(int *)
{
  (void)0;
}
void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  sinki(&p[n].x);
}
'''
files['g06_member_int_ret.c'] = PRE + '''int *f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  return &p[n].x;
}
'''
files['g07_member_struct.c'] = PRE + '''struct S {
  int a;
  struct P t;
};
void f(struct S *p, int n)
''' + RNG + '''{
  (void)n;
  sink(&p[n].t);
}
'''
files['g08_array_param.c'] = PRE + '''void sa(struct P a[])
{
  (void)a;
}
void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  sa(&p[n]);
}
'''
files['g09_array_param3.c'] = PRE + '''void sa(struct P a[3])
{
  (void)a;
}
void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  sa(&p[n]);
}
'''
files['g10_void_conv.c'] = PRE + '''void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  void *v = &p[n];
  sink(v);
}
'''
files['g11_cast.c'] = PRE + '''void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  sink((struct P *)&p[n]);
}
'''
files['g12_cast_void.c'] = PRE + '''void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  sink((struct P *)(void *)&p[n]);
}
'''
files['g12b_void_param_cast.c'] = PRE + '''void f(void *vp)
    CERASTES_REQUIRES(cerastes_live(vp))
    CERASTES_ENSURES(cerastes_live(vp))
{
  sink((struct P *)vp);
}
'''
files['g12c_void_param_implicit.c'] = PRE + '''void f(void *vp)
    CERASTES_REQUIRES(cerastes_live(vp))
    CERASTES_ENSURES(cerastes_live(vp))
{
  sink(vp);
}
'''
files['g12d_int_param_cast.c'] = PRE + '''void f(int *ip)
    CERASTES_REQUIRES(cerastes_owns(*ip))
    CERASTES_ENSURES(cerastes_owns(*ip))
{
  sink((struct P *)ip);
}
'''
files['g13_voidparam.c'] = PRE + '''void sinkv(void *)
{
  (void)0;
}
void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  sinkv(&p[n]);
}
'''
files['g14_pure_ok.c'] = PRE + '''CERASTES_PURE int getx(const struct P *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
{
  return q->x;
}
void f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  CERASTES_CHECK(getx(p) == p->x);
}
'''
files['g15_pure_code.c'] = PRE + '''CERASTES_PURE int getx(const struct P *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
{
  return q->x;
}
int f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  return getx(&p[n]);
}
'''
files['g15b_pure_noatom.c'] = PRE + '''CERASTES_PURE int zero(const struct P *q)
{
  (void)q;
  return 0;
}
int f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  int z = zero(&p[n]);
  CERASTES_CHECK(zero(p) == 0);
  return z;
}
'''
files['g16_funptr.c'] = PRE + '''void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  void (*fp)(struct P *) = sink;
  fp(&p[n]);
}
'''
files['g17_ptrptr.c'] = PRE + '''void spp(struct P **)
{
  (void)0;
}
void f(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  struct P *q = &p[n];
  spp(&q);
}
'''
files['g18_global.c'] = PRE + '''struct P *gp;
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns(gp))
{
  (void)n;
  gp = &p[n];
}
'''
files['g19_ret_atom_result.c'] = PRE + '''struct P *f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  return &p[1];
}
'''
files['g19b_ret_atom_result_ok.c'] = PRE + '''struct P *f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*r) && r == p)
{
  return p;
}
'''
files['g20_free_struct.c'] = '''#include <cerastes.h>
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
  free(h);
}
void g(struct P *p, int n)
''' + RNG + '''{
  (void)n;
  free(&p[n]);
}
'''
# ---- R: returns
files['r01_ret_cond_wrong.c'] = PRE + '''struct P *f(struct P *p, int n, int c)
''' + RNG1.replace('CERASTES_ENSURES(', 'CERASTES_ENSURES(r, ') + '''{
  return c ? &p[n] : p;
}
'''
files['r03_ret_comma_wrong.c'] = PRE + '''struct P *f(struct P *p, int n)
''' + RNG.replace('CERASTES_ENSURES(', 'CERASTES_ENSURES(r, ') + '''{
  return ((void)0, &p[n]);
}
'''
files['r04_ret_local_wrong.c'] = PRE + '''struct P *f(struct P *p, int n)
''' + RNG.replace('CERASTES_ENSURES(', 'CERASTES_ENSURES(r, ') + '''{
  struct P *q = &p[n];
  return q;
}
'''
files['r05_ret_loop_wrong.c'] = PRE + '''struct P *f(struct P *p, int n, int k)
''' + RNG.replace('CERASTES_ENSURES(', 'CERASTES_ENSURES(r, ') + '''{
  for (int i = 0; i < n; i++)
      CERASTES_INVARIANT(0 <= i && i <= n)
  {
    if (i == k) {
      return &p[i + 1];
    }
  }
  return NULL;
}
'''
files['r06_ret_switch_wrong.c'] = PRE + '''struct P *f(struct P *p, int n, int k)
''' + RNG1.replace('CERASTES_ENSURES(', 'CERASTES_ENSURES(r, ') + '''{
  switch (k) {
  case 0:
    return &p[0];
  case 1:
    return &p[n];
  default:
    return NULL;
  }
}
'''
files['r07_ret_ok.c'] = PRE + '''struct P *nul(void)
{
  return NULL;
}
struct P *self(struct P *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == p)
{
  return p;
}
struct P *via(struct P *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p))
{
  return self(p);
}
struct P *several(struct P *p, int n, int k)
''' + RNG1.replace('CERASTES_ENSURES(', 'CERASTES_ENSURES(r, ') + '''{
  if (k == 0) {
    return &p[0];
  } else if (k == 1) {
    return p;
  } else if (k == 2) {
    return k > 5 ? &p[0] : NULL;
  }
  switch (k) {
  case 3:
    return p + (n - 1);
  default:
    break;
  }
  for (int i = 0; i < n; i++)
      CERASTES_INVARIANT(0 <= i && i <= n)
  {
    if (i == k) {
      return &p[i];
    }
  }
  struct P *q = &p[0];
  return q;
}
'''
files['r08_ret_callee_wrong.c'] = PRE + '''struct P *past(struct P *p, int n)
''' + RNG.replace('CERASTES_ENSURES(', 'CERASTES_ENSURES(r, ') + ''';
struct P *via(struct P *p, int n)
''' + RNG.replace('CERASTES_ENSURES(', 'CERASTES_ENSURES(r, ') + '''{
  return past(p, n);
}
'''
for name, text in files.items():
    with open(os.path.join('p', name), 'w') as f:
        f.write(text)
print(len(files), 'files')
