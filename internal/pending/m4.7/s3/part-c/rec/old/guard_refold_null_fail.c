#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef unsigned long long fp_t;

static int inc(int x)
    CERASTES_ENSURES(r, r == (x < 100 ? x + 1 : x))
{
  return x < 100 ? x + 1 : x;
}

int fnptr_ext_k(int x, fp_t fp)
    CERASTES_REQUIRES(true);

int fnptr_call_k(int x, fp_t fp)
    CERASTES_REQUIRES(fp != 0)
{
  if (fp == 1) {
    return inc(x);
  }
  return fnptr_ext_k(x, fp);
}

struct holder {
  fp_t cb;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return h == NULL || (cerastes_owns_block(h));
}

static int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  if (h == NULL) {
    return x;
  }
  CERASTES_UNFOLD(holder(h));
  int r = fnptr_call_k(x, h->cb);
  h->cb = 0;
  CERASTES_FOLD(holder(h));
  return r;
}

int main(void)
{
  struct holder *none = NULL;
  CERASTES_FOLD(holder(none));
  int a = run(none, 1);
  CERASTES_UNFOLD(holder(none));
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = 1;
  CERASTES_FOLD(holder(h));
  int b = run(h, 1);
  CERASTES_UNFOLD(holder(h));
  free(h);
  (void)a;
  (void)b;
  return 0;
}
