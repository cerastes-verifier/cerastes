// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/const_obj_local_struct.c
// Pins: a `const` structure local with an array member of object pointers stays refused
// Pre-registered from record 0078 items 2 and 3 (objects still refused) and Audit L S2, before any run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int *p[2];
};

int f(void)
{
  const struct S m = {{NULL, NULL}};  // <- here
  return m.p[0] == NULL;
}
