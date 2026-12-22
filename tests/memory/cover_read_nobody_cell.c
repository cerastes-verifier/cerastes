// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a value fact of *r in a contract without a body, where a cell (an owning int *) covers beside a structure with two leaves: the fact is about *r, so the caller knows *q where q is its own cell
// Pre-registered from record 0055 item 3, "The read of a covered place" (the same holds for every read of *r in the ensures) before any run with the fix: verified; on the frozen base and on frozen/a1 a false check
#include <cerastes.h>
#include <stdlib.h>

struct two {
  int a;
  int b;
};

int *make(CERASTES_OWNING int *p, CERASTES_OWNING struct two *s)
    CERASTES_REQUIRES(p != NULL && s != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

void use(void)
{
  int c = 0;
  struct two v = {0, 0};
  int *q = make(&c, &v);
  if (q == &c) {
    CERASTES_CHECK(*q == 5);
  }
}
