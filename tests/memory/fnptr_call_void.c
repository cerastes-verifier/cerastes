// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1, 6: a `void (*)(void)` pointer called as a statement
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void noop(void)
{
}

void run(void (*op)(void))
    CERASTES_REQUIRES(op != NULL)
{
  op();
}

void use(void)
{
  void (*p)(void) = noop;
  p();
  run(p);
}
