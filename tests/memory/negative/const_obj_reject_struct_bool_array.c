// expect: rejected cerastes-unsupported_declaration @ L15
// expect: rejected cerastes-unsupported_declaration @ L19
// mode: c23, c++20
// twin: tests/memory/const_obj_local_struct.c
// Pins: a `const` structure with an array member of `bool` stays refused, as a local and as a by-value parameter
// Pre-registered from record 0078 items 2 and 3 (objects still refused) and Audit L S2, before any run
#include <cerastes.h>

struct B {
  bool b[2];
};

int local(void)
{
  const struct B m = {{true, false}};  // <- here
  return m.b[0];
}

int param(const struct B m)  // <- here
{
  return m.b[0];
}
