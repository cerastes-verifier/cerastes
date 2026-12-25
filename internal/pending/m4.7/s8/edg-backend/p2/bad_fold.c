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

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = dec;
  CERASTES_FOLD(is_inc(h));
  CERASTES_UNFOLD(is_inc(h));
  free(h);
  return 0;
}
