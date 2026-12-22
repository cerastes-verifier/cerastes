// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), the accepted side: a handed-out `static` structure whose enumeration member is a scalar leaf the cover lists, beside a declared-only output of the enumeration's own type and no integer output
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

enum color
{
  RED,
  GREEN,
  BLUE
};

struct st
{
  enum color c;
  bool b;
};

enum color* get_color(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct st* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct st s;
  return &s;
}

int use_color(void)
{
  enum color* a = get_color();
  *a = GREEN;
  struct st* q = where();
  q->c = BLUE;
  CERASTES_CHECK(q->c == BLUE);
  return *a == RED;
}
