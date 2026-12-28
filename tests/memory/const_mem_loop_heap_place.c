// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a heap place through a pointer to a structure that is itself a `const` member, declared before the owner: no value row for it
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct in {
  int x;
};

struct outer {
  const struct in k;
  int m;
};

struct outer *mk(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

static void f(struct outer *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->m = 0;
}

// a heap operation: without one in the program the loop holds no permission of the block (so without `const` too, and on the base)
void hp(void)
{
  int *h = (int *)malloc(sizeof(int));
  free(h);
}

void g(void)
{
  const struct in *q;
  struct outer *o = mk();
  if (o == NULL) {
    return;
  }
  q = &o->k;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    f(o);
    if (q->x == 7) {
      i = 2;
    }
    i++;
  }
}
