// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/const_obj_local_struct.c
// Pins: a `const` structure local with a member that is an array of structures stays refused
// Pre-registered from record 0078 item 3 (objects still refused at this commit), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct A {
  struct P e[2];
  int n;
};

int f(void)
{
  const struct A a = {{{1, 2}, {3, 4}}, 2};  // <- here
  return a.n;
}
