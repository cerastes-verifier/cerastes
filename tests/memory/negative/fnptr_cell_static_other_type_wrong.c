// expect: error null-dereference @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_other_type.c
// Pins: record 0076 item 8 (C) (M8), question 736: a handed-out `static` pointer's value is unknown to the holder of the block: a call through it needs a null test
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop(int x);

unop **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int (*s)(int);
  return &s;
}

int use(void)
{
  int (**p)(int) = where();
  return (*p)(1);  // <- here
}
