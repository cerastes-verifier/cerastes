// expect: rejected cerastes-unsupported_statement @ L12
// c-only: C++ makes a jump past an initialized declaration a front-end error
// twin: tests/memory/const_obj_local_exit_before.c
// Pins: a `goto` over the declaration of a frozen array WITHOUT an initializer (today accepted: the declaration has no expression)
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

int f(int n)
{
  if (n > 0) {
    goto in;  // <- here
  }
  const int a[2];
  (void)a;
in:
  return 0;
}
