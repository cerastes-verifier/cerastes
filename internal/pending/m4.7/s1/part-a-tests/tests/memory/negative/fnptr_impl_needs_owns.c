// expect: error function-type @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_plain.c
// Pins: record 0076 item 5: an implementer that writes memory the type does not grant (`owns(*p)`)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 0;
}

void use(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  void (*f)(int *) = set;  // <- here
  f(q);
}
