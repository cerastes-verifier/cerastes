// expect: rejected cerastes-unsupported_statement @ L17
// c-only: C++ makes a jump past an initialized declaration a front-end error
// twin: tests/memory/const_obj_local_exit_before.c
// Pins: a `goto` over the declaration of a frozen structure with an initializer
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int f(int n)
{
  if (n > 0) {
    goto in;  // <- here
  }
  const struct P p = {1, 2};
  return p.x;
in:
  return 0;
}
