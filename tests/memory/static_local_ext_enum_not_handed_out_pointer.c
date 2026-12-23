// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands a local out, so an `int` beside a declared-only `enum color*` and an `enum color*` beside a declared-only `int**` refuse nothing
#include <cerastes.h>
#include <stddef.h>

enum color : int
{
  RED,
  GREEN
};

enum color* get_color(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int** get_ind(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int use(void)
{
  static int n;
  static enum color* p;
  enum color* e = get_color();
  int** pp = get_ind();
  n = 1;
  p = NULL;
  *e = RED;
  *pp = NULL;
  CERASTES_CHECK(n == 1);
  CERASTES_CHECK(p == NULL);
  return p != NULL || n < 0;
}
