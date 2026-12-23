// expect: rejected cerastes-unsupported_declaration @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_other_type.c
// Pins: record 0076 item 8 (C) (M8), question 736: two contract types of one signature are one type to another file: the handed-out local is refused
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int second_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

second_fn **lookup(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

first_fn **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static first_fn *s;  // <- here
  return &s;
}

int use(void)
{
  second_fn ** p = lookup();
  return *p != NULL;
}
