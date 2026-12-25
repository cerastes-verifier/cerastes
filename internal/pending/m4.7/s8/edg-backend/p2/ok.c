#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

CERASTES_PREDICATE bool is_inc(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}

CERASTES_PREDICATE bool not_dec(struct holder *h)
{
  return cerastes_owns_block(h) && &dec != h->cb;
}

static struct holder *create(void)
    CERASTES_ENSURES(r, is_inc(r))
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  CERASTES_FOLD(is_inc(h));
  return h;
}

int main(void)
{
  struct holder *h = create();
  CERASTES_UNFOLD(is_inc(h));
  CERASTES_CHECK(h->cb == inc);
  int r = h->cb(1);
  CERASTES_FOLD(not_dec(h));
  CERASTES_UNFOLD(not_dec(h));
  CERASTES_CHECK(h->cb != dec);
  free(h);
  return r > 0;
}
