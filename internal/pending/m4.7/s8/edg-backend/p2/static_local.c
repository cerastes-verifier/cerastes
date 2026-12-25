#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef void K(void);

struct holder {
  K *cb;
};

static int n = 0;

static void count(void)
{
  static int c = 0;
  if (c < INT_MAX) {
    c = c + 1;
  }
}

CERASTES_PREDICATE bool is_count(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == count;
}

void other(void (*f)(void))
{
  int k = 0;
  count();
  if (f != NULL) {
    f();
  }
  (void)k;
}
