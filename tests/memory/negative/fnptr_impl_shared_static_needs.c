// expect: error function-type:precondition @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_shared_static.c
// Pins: record 0076 item 7: one atom taken twice would make the dispatcher's `requires` infeasible and this proof vacuous: the implementer that needs a value still fails
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int shared(void)
{
  static int n = 0;
  n = n < 9 ? n + 1 : 0;
  return n;
}

int first(int x)
{
  (void)x;
  return shared();
}

int second(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x > 0 ? shared() : 0;
}

int run(int (*f)(int))
    CERASTES_REQUIRES(f == first || f == second)  // <- here
{
  return f(1);
}
