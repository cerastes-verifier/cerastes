// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_not_handed_out_pointer.c
// Pins: record 0076 item 8 (C) (M8): the types are read as one at any pointer depth: the handed-out `p` is an `enum color*` and the declared-only function hands over an `int*`
#include <cerastes.h>
#include <stddef.h>

enum color : int
{
  RED,
  GREEN
};

int** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

enum color** where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static enum color* p;  // <- here
  return &p;
}

int use(void)
{
  int** a = get();
  *a = NULL;
  enum color** q = where();
  *q = NULL;
  CERASTES_CHECK(*a == NULL);
  return 0;
}
