// expect: rejected cerastes-unsupported_type @ L11
// mode: c23, c++20
// twin: tests/memory/const_obj_local_struct.c
// Pins: a `const` matrix local stays refused
// Pre-registered from record 0078 item 3 (objects still refused at this commit), before any run
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  const int m[2][2] = {{1, 2}, {3, 4}};  // <- here
  return m[1][0];
}
