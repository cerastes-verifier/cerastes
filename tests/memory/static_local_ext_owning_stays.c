// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 (question 828), case (1): an `owning` `static` pointer whose value is used and whose own address never leaves, beside a declared-only function that carries its atom: nothing is refused, and a write through `t` does not reach `x`
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

int x;

void tick(void)
    CERASTES_ENSURES(1 == 1);

int* where(void)
    CERASTES_REQUIRES(cerastes_owns(x))
    CERASTES_ENSURES(r, r == NULL && cerastes_owns(x))
{
  CERASTES_OWNING static int* t = NULL;
  tick();
  if (t != NULL)
  {
    x = 5;
    *t = 3;
    CERASTES_CHECK(x == 5);
  }
  return NULL;
}
