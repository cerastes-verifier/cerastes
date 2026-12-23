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

void set_up(struct s *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s) && s->cb != 0 && s->v == 3)
{
  s->cb = 1;
  s->v = 3;
}

int fire(struct s *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->cb != 0 && 0 <= s->v && s->v <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*s) && 0 <= r && r <= 200)
{
  return fnptr_call_k(s->v, s->cb);
}

int main(void)
{
  struct s a = {0, 3};
  set_up(&a);
  int r = fire(&a);
  CERASTES_CHECK(0 <= r && r <= 200);
  (void)r;
  return 0;
}
