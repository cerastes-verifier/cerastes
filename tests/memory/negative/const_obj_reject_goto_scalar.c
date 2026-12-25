// expect: rejected cerastes-unsupported_statement @ L12
// c-only: C++ makes a jump past an initialized declaration a front-end error
// twin: tests/memory/const_obj_local_exit_before.c
// Pins: a `goto` over the declaration of a frozen scalar whose address is taken
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

int f(int n)
{
  if (n > 0) {
    goto in;  // <- here
  }
  const int k = 5;
  const int *q = &k;
  return *q;
in:
  return 0;
}
