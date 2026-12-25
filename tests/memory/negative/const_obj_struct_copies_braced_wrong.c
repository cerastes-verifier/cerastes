// expect: error check @ L24
// mode: c23
// c-only: C++ refuses a braced list with a structure object as a member (record 0044 item 15, M8)
// twin: tests/memory/const_obj_struct_copies_braced.c
// Pins: a member initialized from a `const` structure holds its values, not others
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
{
  const struct S c = {1, 2};
  struct T t = {c, 3};
  CERASTES_CHECK(t.s.y == 3);  // <- here
  return t.s.x;
}
