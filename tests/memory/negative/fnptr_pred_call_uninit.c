// expect: error fold @ L34
// expect: error uninitialized @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_call.c
// Pins: record 0076 item 9 (question 722, the owner's (b)): `fold` of a block whose member was never written: `uninitialized` (record 0069 item 6); a clause over it is not read from an unwritten cell
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
  int k;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->k = inc(0);
  CERASTES_FOLD(holder(h));  // <- here
  CERASTES_UNFOLD(holder(h));
  free(h);
  return 0;
}
