// expect: rejected cerastes-unsupported_statement @ L12
// c-only: C++ makes a jump past an initialized declaration (or a `const` one without an initializer) a front-end error
// twin: tests/memory/const_obj_local_switch.c
// expect: frontend-warning initialization_not_reachable @ L12
// expect: frontend-warning declared_but_not_referenced @ L12
// Pins: a frozen array with an initializer before the first `case` label (already refused as unreachable); pre-registered from record 0078 item 2 (Part L)
#include <cerastes.h>
#include <stddef.h>
int f(int n)
{
  switch (n) {
    const int a[2] = {1, 2};  // <- here
  case 0:
    return 1;
  default:
    return 0;
  }
}
