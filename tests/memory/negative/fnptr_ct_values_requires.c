// expect: error precondition @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_values.c
// Pins: record 0076 item 6: a call through a pointer breaks the type's `requires` by one (`x >= 0`, the argument -1): `precondition` at the call
#include <cerastes.h>
#include <stddef.h>

typedef bool int_predicate(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, !r || x < 100);

bool below(int_predicate *p)
    CERASTES_REQUIRES(p != NULL)
{
  return p(-1);  // <- here
}
