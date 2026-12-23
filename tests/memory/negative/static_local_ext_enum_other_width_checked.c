// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_other_width.c
// Pins: record 0076 item 8: the declared-only function carries `c`'s atom, so the value stored before its call is unknown after it
#include <cerastes.h>
#include <stddef.h>

enum color : short
{
  RED,
  GREEN
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

enum color* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static enum color c;
  return &c;
}

int use(void)
{
  enum color* q = where();
  *q = GREEN;
  int* a = get();
  CERASTES_CHECK(*q == GREEN);  // <- here
  return *a < 0;
}
