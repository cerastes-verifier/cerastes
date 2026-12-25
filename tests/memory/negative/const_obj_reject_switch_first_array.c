// expect: rejected cerastes-unsupported_statement @ L13
// c-only: C++ makes a jump past an initialized declaration (or a `const` one without an initializer) a front-end error
// twin: tests/memory/const_obj_local_switch.c
// Pins: a frozen array WITHOUT an initializer before the first `case` label of a `switch` body
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

int f(int n)
{
  switch (n) {
    const int a[2];
  case 0:  // <- here
    (void)a;
    return 1;
  default:
    return 0;
  }
}
