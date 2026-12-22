// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a value fact of *r where a cell covers beside two structures with one leaf each: the fact is about *r
// Pre-registered from record 0055 item 3, "The read of a covered place" (the same holds for every read of *r in the ensures) before any run with the fix: verified; on the frozen base predicted a false check
#include <cerastes.h>
#include <stdlib.h>

struct one {
  int x;
};

int *make(CERASTES_OWNING int *p, CERASTES_OWNING struct one *s, CERASTES_OWNING struct one *t)
    CERASTES_REQUIRES(p != NULL && s != NULL && t != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

void use(void)
{
  int c = 0;
  struct one v = {0};
  struct one w = {0};
  int *q = make(&c, &v, &w);
  if (q == &c) {
    CERASTES_CHECK(*q == 5);
  }
}
