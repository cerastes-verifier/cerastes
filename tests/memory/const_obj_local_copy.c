// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a copy from a frozen structure into a mutable one reads it at the const share, and the copy is writable
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

struct T {
  struct S s;
  int a[2];
};

int use(void)
    CERASTES_ENSURES(r, r == 19)
{
  const struct S c = {1, 2};
  const struct T t = {{3, 4}, {5, 6}};
  struct S m = c;
  struct T u = t;
  m.x = 10;
  u.s.x = 0;
  u.a[0] = 1;
  CERASTES_CHECK(c.x == 1 && c.y == 2 && m.y == 2);
  CERASTES_CHECK(t.s.x == 3 && t.a[0] == 5);
  return m.x + c.x + c.y + u.a[1];
}
