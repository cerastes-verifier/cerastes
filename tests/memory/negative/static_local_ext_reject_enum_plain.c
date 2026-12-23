// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_not_handed_out_plain.c
// Pins: record 0076 item 8 (C) (M8): an enumeration without a fixed underlying type, beside a declared-only `unsigned*`, the integer type of its width
#include <cerastes.h>
#include <stddef.h>

enum color
{
  RED,
  GREEN
};

unsigned* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

enum color* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static enum color c;  // <- here
  return &c;
}

int use(void)
{
  unsigned* a = get();
  *a = 1u;
  enum color* q = where();
  *q = RED;
  CERASTES_CHECK(*a == 1u);
  return 0;
}
