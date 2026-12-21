// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 5, 6: a plain type grants nothing, so a call through it leaves the caller's memory as it was: an owned cell and a local whose address is passed
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void noop(void)
{
}

void ignore(int *p)
{
  (void)p;
}

void keep(void (*op)(void), int *p)
    CERASTES_REQUIRES(op != NULL && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 5)
{
  *p = 5;
  op();
}

int local(void)
    CERASTES_ENSURES(r, r == 1)
{
  void (*f)(int *) = ignore;
  int x = 1;
  f(&x);
  return x;
}

void use(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  keep(noop, p);
}
