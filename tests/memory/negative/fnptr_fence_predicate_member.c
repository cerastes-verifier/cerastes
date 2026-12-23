// expect: rejected cerastes-predicate @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_self_struct.c
// Pins: record 0076 item 9, question 746: a fence of this row, refused until the predicate's commit: a user predicate over a structure with a callback (a program that commit accepts)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

CERASTES_PREDICATE bool holder(struct holder *h)  // <- here
{
  return h == NULL || (cerastes_owns_block(h) && h->cb != NULL);
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  if (h == NULL) {
    return x;
  }
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(x);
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
  h->cb = inc;
  CERASTES_FOLD(holder(h));
  int b = run(h, 1);
  CERASTES_UNFOLD(holder(h));
  free(h);
  return a > 0 || b > 0;
}
