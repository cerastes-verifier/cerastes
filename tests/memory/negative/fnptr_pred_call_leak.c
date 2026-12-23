// expect: error leak @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_call.c
// Pins: record 0076 item 9 (question 722, the owner's (b)): an instance with a value clause held at a function's end is reported as any instance is (record 0069 item 7)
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

static void drop(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
}  // <- here

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  h->k = 0;
  CERASTES_FOLD(holder(h));
  drop(h);
  return 0;
}
