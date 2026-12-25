// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c23, c++20
// twin: tests/memory/const_obj_local_struct.c
// Pins: a `const` structure local with an array member of an enumeration stays refused
// Pre-registered from record 0078 items 2 and 3 (objects still refused) and Audit L S2, before any run
#include <cerastes.h>

enum E { X, Y };

struct S {
  enum E e[2];
};

int f(void)
{
  const struct S m = {{X, Y}};  // <- here
  return m.e[0] == X;
}
