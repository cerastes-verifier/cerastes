// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands `d` out, so an enumeration without a fixed underlying type beside a declared-only `unsigned*`, or a pointer to another enumeration, refuses nothing
#include <cerastes.h>
#include <stddef.h>

enum shade
{
  DARK,
  LIGHT
};

enum color
{
  RED,
  GREEN
};

enum color* get_color(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

unsigned* get_uint(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int use(void)
{
  static enum shade d;
  unsigned* u = get_uint();
  enum color* e = get_color();
  d = LIGHT;
  *u = 0u;
  *e = RED;
  CERASTES_CHECK(d == LIGHT);
  return d == DARK;
}
