// expect: error leak @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_static_owning_member.c
// Pins: record 0076 item 8: the member of the `static` structure may hold a block on entry: overwriting it drops it
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S
{
  CERASTES_OWNING int* q;
  int n;
};

int keep(void)
{
  static struct S s;
  s.n = 1;
  s.q = NULL;  // <- here
  return s.n;
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}
