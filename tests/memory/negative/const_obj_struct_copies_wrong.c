// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/const_obj_struct_copies.c
// Pins: a `const` structure copied from a mutable one holds the values of the time of the copy, not the source's later ones
// Pre-registered from record 0078 item 2, before any run of this text
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

int use(void)
{
  struct S n = {6, 1};
  const struct S m = n;
  n.x = 0;
  CERASTES_CHECK(m.x == 0);  // <- here
  return n.x;
}
