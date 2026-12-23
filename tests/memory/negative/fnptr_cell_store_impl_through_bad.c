// expect: error function-type:precondition @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_store_impl.c
// Pins: record 0076 item 9: a store through `K **` of a function that does not meet the pointee's type: the destination is the cell's K
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int nat_fn(int x)
    CERASTES_REQUIRES(x >= 0);

static int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int use(void)
{
  nat_fn *p = NULL;
  nat_fn **pp = &p;
  *pp = pos;  // <- here
  return p != NULL;
}
