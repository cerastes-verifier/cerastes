// expect: rejected cerastes-unsupported_statement @ L18
// c-only: C++ makes a jump past an initialized declaration (or a `const` one without an initializer) a front-end error
// twin: tests/memory/const_obj_local_switch.c
// Pins: a frozen structure WITHOUT an initializer before the first `case` label of a `switch` body
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int f(int n)
{
  switch (n) {
    const struct P p;
  case 0:  // <- here
    (void)&p;
    return 1;
  default:
    return 0;
  }
}
