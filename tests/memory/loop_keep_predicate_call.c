// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 5: a loop that calls functions with a predicate instance keeps nothing by itself; the invariant states s.a[2]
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
  CERASTES_INVARIANT(0 <= i && i <= 3 && s.a[2] == 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct H *h = mk();
    drop(h);
    s.n = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);
  return s.a[0] * 0 + s.n * 0;
}

int main(void)
{
  return f();
}
