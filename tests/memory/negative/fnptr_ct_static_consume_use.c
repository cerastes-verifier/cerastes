// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_consume.c
// Pins: record 0076 item 8 (the lent amount) with a contract type: the lent amount does not give back what the type takes: a read of the block after the call
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef void dropper_fn(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p));

int dispose(dropper_fn *d, int *p)
    CERASTES_REQUIRES(d != NULL && cerastes_owns_block(p))
{
  static int calls = 0;
  if (calls < 100) {
    calls = calls + 1;
  }
  d(p);
  return *p;  // <- here
}
