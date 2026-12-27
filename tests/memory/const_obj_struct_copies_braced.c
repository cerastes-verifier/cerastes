// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ refuses a braced list with a structure object as a member (record 0044 item 15, M8)
// Pins: record 0078 item 2: a member of a braced list initialized from a `const` structure: the copy is writable and the source keeps its values. C only: the same list is refused in C++ (record 0044 item 15, M8)
// Pre-registered from record 0078 item 2, before any run of this text
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

struct T {
  struct S s;
  int n;
};

int use(void)
    CERASTES_ENSURES(r, r == 5)
{
  const struct S c = {1, 2};
  struct T t = {c, 3};
  t.s.x = 3;
  CERASTES_CHECK(c.x == 1 && t.s.y == 2 && t.n == 3);
  return t.s.x + c.y;
}
