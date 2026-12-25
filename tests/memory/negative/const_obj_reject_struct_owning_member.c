// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c23, c++20
// twin: tests/memory/const_obj_local_struct.c
// Pins: a `const` structure local with an `owning` member stays refused
// Pre-registered from record 0078 item 3 (objects still refused at this commit), before any run
#include <cerastes.h>
#include <stddef.h>

struct B {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  const struct B b = {NULL, 0};  // <- here
  return b.n;
}
