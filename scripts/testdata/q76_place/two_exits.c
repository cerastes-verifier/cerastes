// expect: verified
//
// A method with two `goto l_end` and the fall-through, over an instance over a
// place: `scripts/testdata/q76_place/two_exits.vpr` is this file's emission.
//
#include <cerastes.h>

struct box {
  int value;
};

CERASTES_PREDICATE bool boxed(struct box *b)
{
  return cerastes_owns_block(b);
}

void touch(struct box **p)
    CERASTES_REQUIRES(cerastes_owns(*p) && boxed(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && boxed(*p))
{
}

void twice(struct box **p, int v)
    CERASTES_REQUIRES(cerastes_owns(*p) && boxed(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && boxed(*p))
{
  if (v == 0) {
    touch(p);
    return;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == v) {
      return;
    }
    i++;
  }
  touch(p);
}
