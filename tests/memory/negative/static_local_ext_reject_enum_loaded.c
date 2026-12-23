// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): the declared-only function hands over an `int` through a load (`owns(**r)`), which may be `&c` itself, converted and stored in the other unit's pointer
#include <cerastes.h>
#include <stddef.h>

enum color : int
{
  RED,
  GREEN
};

int** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

enum color* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static enum color c;  // <- here
  return &c;
}

int use(void)
{
  int** pp = get();
  **pp = 1;
  enum color* q = where();
  *q = RED;
  CERASTES_CHECK(**pp == 1);
  return 0;
}
