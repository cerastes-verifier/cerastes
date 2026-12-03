import os
PRE = '''#include <cerastes.h>
#include <stddef.h>
struct P {
  int x;
  int y;
};
struct W {
  int n;
  int m[2][2];
};
struct A {
  int n;
  struct P e[2];
};
void gw(struct W *)
{
  (void)0;
}
int hw(struct W *)
{
  return 0;
}
void ga(struct A *)
{
  (void)0;
}
'''
files = {}
files['b01_matrix_ok.c'] = PRE + '''void f(void)
{
  struct W v[2];
  gw(&v[0]);
  gw(&v[1]);
  gw(v);
  gw(&v[2]);
  gw(v + 1);
}
'''
files['b02_matrix_loop.c'] = PRE + '''void f(void)
{
  struct W v[2];
  for (int i = 0; i < 2; i++)
      CERASTES_INVARIANT(0 <= i && i <= 2)
  {
    gw(&v[i]);
  }
}
'''
files['b03_matrix_two_calls.c'] = PRE + '''int f(void)
{
  struct W v[2];
  int z = (hw(&v[0]), hw(&v[1]));
  return z;
}
'''
files['b04_matrix_sum_calls.c'] = PRE + '''int f(void)
{
  struct W v[2];
  int y = hw(&v[0]) + hw(&v[1]);
  return y;
}
'''
files['b05_matrix_cond.c'] = PRE + '''int f(int c)
{
  struct W v[2];
  gw(c ? &v[0] : &v[1]);
  if (c && hw(&v[1])) {
    return 1;
  }
  int z = c ? hw(&v[0]) : hw(&v[1]);
  return z;
}
'''
files['b06_matrix_cell.c'] = PRE + '''struct HW {
  struct W *w;
};
void f(struct HW *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_live(h->w))
    CERASTES_ENSURES(cerastes_reads(*h) && cerastes_live(h->w))
{
  gw(h->w);
}
'''
files['b07_matrix_cell_noperm.c'] = PRE + '''struct HW {
  struct W *w;
};
void f(struct HW *h)
{
  gw(h->w);
}
'''
files['b08_plain_cell_noperm.c'] = PRE + '''struct HP {
  struct P *q;
};
void sink(struct P *)
{
  (void)0;
}
void f(struct HP *h)
{
  sink(h->q);
}
'''
files['b09_arrstruct_range.c'] = PRE + '''void gr(struct A *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && m == 1)
    CERASTES_ENSURES(cerastes_owns_range(q, m))
{
  (void)q;
  (void)m;
}
void f(void)
{
  struct A v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  gr(&v[1], 1);
  ga(&v[0]);
  ga(&v[1]);
}
'''
files['b10a_matrix_plus_wrong.c'] = PRE + '''void f(struct W *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  gw(p + 1);
}
'''
files['b10b_matrix_inc_wrong.c'] = PRE + '''void f(struct W *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  struct W *q = p;
  q++;
  gw(q);
}
'''
files['b10c_matrix_local_plus_wrong.c'] = PRE + '''void f(struct W *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  struct W *q = p + 1;
  gw(q);
}
'''
files['b10d_arrstruct_plus_wrong.c'] = PRE + '''void f(struct A *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  ga(p + 1);
}
'''
files['b10e_arrstruct_elem.c'] = PRE + '''void f(struct A *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  ga(&p[1]);
}
'''
files['b10f_matrix_cond_plus_wrong.c'] = PRE + '''void f(struct W *p, int c)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  gw(c ? p + 1 : p);
}
'''
files['b10g_matrix_ret_plus_wrong.c'] = PRE + '''struct W *f(struct W *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  return p + 1;
}
'''
files['b10h_matrix_param_ok.c'] = PRE + '''struct W *f(struct W *p, int c)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  gw(p);
  gw(c ? p : NULL);
  struct W *q = p + 1;
  gw(q - 1);
  return q - 1;
}
'''
files['b11_matrix_sideeffect.c'] = PRE + '''void f(int c)
    CERASTES_REQUIRES(0 <= c && c < 2)
{
  struct W v[2];
  int i = 0;
  gw(&v[i++]);
  gw((i = c, &v[i]));
  struct W *q = v;
  gw(q++);
  gw(q);
}
'''
files['b12_matrix_while_cond.c'] = PRE + '''int f(void)
{
  struct W v[2];
  int i = 0;
  while (i < 2 && hw(&v[i]) == 0)
      CERASTES_INVARIANT(0 <= i && i <= 2)
  {
    i++;
  }
  return i;
}
'''
for name, text in files.items():
    with open(os.path.join('p', name), 'w') as f:
        f.write(text)
print(len(files), 'files')
