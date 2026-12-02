// LW lowering probe: which heads get which entries (record 0064 item 17, "Which formals, results and globals")
#include <cerastes.h>
#include <stddef.h>

struct S {
  int n;
  int a[2];
};

struct T {
  int k;
};

struct H {
  struct S *q;
  int z;
};

typedef struct S S_t;
typedef struct S *SP;
typedef const struct S *CSP;

static struct T gt = {3};
static struct S gs[2];
static struct S *gp;

int f_const(const struct S *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->a[1])
{
  return p->a[1];
}

int f_tdptr(SP p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->n)
{
  return p->n;
}

int f_tdstruct(S_t *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->n)
{
  return p->n;
}

int f_tdconst(CSP p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->a[0])
{
  return p->a[0];
}

struct S *f_res(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*r) && r == p)
{
  return p;
}

int f_pp(struct S **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_reads(**pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_reads(**pp) && r == (*pp)->n)
{
  return (*pp)->n;
}

int f_ip(int *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*q) && r == *q)
{
  return *q;
}

int f_decl(struct S *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->n);

int f_byval(struct H h)
    CERASTES_REQUIRES(cerastes_reads(*h.q))
    CERASTES_ENSURES(r, cerastes_reads(*h.q) && r == h.q->n)
{
  return h.q->n;
}

int f_tptr(struct T *t)
    CERASTES_REQUIRES(cerastes_reads(*t))
    CERASTES_ENSURES(r, cerastes_reads(*t) && r == t->k)
{
  return t->k;
}

int counter(void)
{
  static struct S sl[2];
  static struct T st;
  sl[1].a[1] += 1;
  st.k += 1;
  return sl[1].a[1] + st.k;
}

int main(void)
{
  struct S s = {1, {2, 3}};
  struct S *ps = &s;
  int a = f_const(&s) + f_tdptr(&s) + f_tdstruct(&s) + f_tdconst(&s) + f_pp(&ps) + f_decl(&s);
  struct H h = {&s, 0};
  a += f_byval(h);
  a += f_tptr(&gt);
  (void)f_res(&s);
  if (gp != NULL) { a = 1; }

  a += counter();
  return a == 0 ? gs[0].n : 0;
}
