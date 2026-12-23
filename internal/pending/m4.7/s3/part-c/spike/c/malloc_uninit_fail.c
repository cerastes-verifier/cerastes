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

int run_malloc(void)
    CERASTES_ENSURES(r, 1 <= r && r <= 200)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    abort();
  }
  p->v = 1;
  int z = 0;
  if (p->cb != 0) {
    z = 1;
  }
  (void)z;
  p->cb = 2;
  int r = 1;
  if (p->cb != 0) {
    r = fnptr_call_k(p->v, p->cb);
  }
  free(p);
  return r;
}
