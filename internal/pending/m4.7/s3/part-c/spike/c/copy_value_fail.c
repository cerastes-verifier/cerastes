#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef unsigned long long fp_t;

static int f1(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

static int f2(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 2)
{
  return x + 2;
}

int fnptr_ext_k(int x, fp_t fp)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, x <= r && r <= 200);

int fnptr_call_k(int x, fp_t fp)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(r, x <= r && r <= 200)
{
  if (fp == 1) {
    return f1(x);
  }
  if (fp == 2) {
    return f2(x);
  }
  return fnptr_ext_k(x, fp);
}

struct s {
  fp_t cb;
  int v;
};

int copy(struct s *p, struct s *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(*q) && 0 <= p->v && p->v <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_owns(*q) && q->cb == p->cb && 0 <= r && r <= 200)
{
  struct s b = *p;
  *q = *p;
  CERASTES_CHECK(b.cb == p->cb);
  int r = 0;
  if (b.cb != 0) {
    r = fnptr_call_k(b.v, b.cb);
    r = fnptr_call_k(q->v, q->cb);
  }
  return r;
}

int main(void)
{
  struct s a = {1, 3};
  struct s c;
  c = a;
  CERASTES_CHECK(c.cb == 1);
  int r = fnptr_call_k(c.v, c.cb);
  r = copy(&a, &c);
  CERASTES_CHECK(c.cb == 2);
  (void)r;
  return 0;
}
