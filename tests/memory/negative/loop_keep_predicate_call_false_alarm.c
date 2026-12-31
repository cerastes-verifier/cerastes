// expect: error check @ L55
// mode: c23, c++20
// twin: tests/memory/loop_keep_named_objects.c
// Pins: record 0085 item 5: a FALSE ALARM by design: a call of a function with a predicate instance in its contract makes every target of the loop unknown, so s.a[2] is lost though only s.n and a fresh heap block are written
#include <cerastes.h>
#include <stddef.h>

#include <stdlib.h>

struct S {
  int a[4];
  int n;
};

struct H {
  int v;
};

CERASTES_PREDICATE bool cell(struct H *h)
{
  return cerastes_owns_block(h);
}

struct H *mk(void)
    CERASTES_ENSURES(h, cell(h))
{
  struct H *h = (struct H *)malloc(sizeof(struct H));
  if (h == NULL) {
    abort();
  }
  h->v = 0;
  CERASTES_FOLD(cell(h));
  return h;
}

void drop(struct H *h)
    CERASTES_REQUIRES(cell(h))
{
  CERASTES_UNFOLD(cell(h));
  free(h);
}

int f(void)
{
  struct S s = {{1, 2, 3, 4}, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct H *h = mk();
    drop(h);
    s.n = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);  // <- here
  return s.a[0] * 0 + s.n * 0;
}
