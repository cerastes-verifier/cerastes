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

struct holder {
  fp_t cb;
  int v;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE int holder_v(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->v);
}

struct holder *mk(fp_t cb)
    CERASTES_REQUIRES(cb != 0)
    CERASTES_ENSURES(r, holder(r) && holder_v(r) == 1)
{
  struct holder *p = (struct holder *)malloc(sizeof(struct holder));
  if (p == NULL) {
    abort();
  }
  p->cb = cb;
  p->v = 1;
  CERASTES_FOLD(holder(p));
  return p;
}

int fire(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h) && holder_v(h) == cerastes_old_value(holder_v(h)) && 7 <= r && r <= 200)
{
  CERASTES_UNFOLD(holder(h));
  int r = fnptr_call_k(7, h->cb);
  CERASTES_FOLD(holder(h));
  return r;
}

void destroy(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  CERASTES_UNFOLD(holder(h));
  free(h);
}

int main(void)
{
  struct holder *h = mk(1);
  int r = fire(h);
  CERASTES_CHECK(7 <= r && r <= 200);
  CERASTES_CHECK(holder_v(h) == 1);
  r = fire(h);
  destroy(h);
  (void)r;
  return 0;
}
