// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (the lent amount) with a contract type: a call through a pointer that takes a block for good, beside a `static` counter of an exported function: no false `permission`
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef void dropper_fn(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p));

void drop(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  free(p);
}

int dispose(dropper_fn *d, int *p)
    CERASTES_REQUIRES(d != NULL && cerastes_owns_block(p))
{
  static int calls = 0;
  if (calls < 100) {
    calls = calls + 1;
  }
  d(p);
  return calls;
}

void use(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  dispose(drop, p);
}
