// expect: rejected cerastes-unsupported_statement @ L16
// c-only: C++ makes a jump past an initialized declaration (or a `const` one without an initializer) a front-end error
// twin: tests/memory/const_obj_local_switch.c
// Pins: a frozen array WITHOUT an initializer between two `case` labels (today accepted: nothing but the braces separates the sections)
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

int f(int n)
{
  switch (n) {
  case 0:;
    const int a[2];
    (void)a;
    break;
  case 1:  // <- here
    return 1;
  }
  return 0;
}
