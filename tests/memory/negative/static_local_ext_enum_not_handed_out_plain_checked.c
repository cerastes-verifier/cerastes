// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_not_handed_out_plain.c
// Pins: record 0076 item 8: the declared-only function carries `d`'s atom, so the value set before its call is unknown after it
#include <cerastes.h>
#include <stddef.h>

enum shade
{
  DARK,
  LIGHT
};

unsigned* get_uint(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int use(void)
{
  static enum shade d;
  d = LIGHT;
  unsigned* u = get_uint();
  CERASTES_CHECK(d == LIGHT);  // <- here
  return *u > 0u || d == DARK;
}
