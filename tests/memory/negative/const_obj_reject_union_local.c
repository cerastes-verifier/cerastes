// expect: rejected cerastes-unsupported_declaration @ L10
// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// twin: tests/memory/const_obj_local_struct.c
// Pins: a `const` union local stays refused
// Pre-registered from record 0078 item 3 (objects still refused at this commit), before any run
#include <cerastes.h>
#include <stddef.h>

union U {
  int i;
  unsigned u;
};

int f(void)
{
  const union U v = {1};  // <- here
  return v.i;
}
