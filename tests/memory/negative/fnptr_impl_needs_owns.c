// expect: error function-type:permission @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_plain.c
// Pins: record 0076 item 5: an implementer that writes memory the type does not grant (`owns(*p)`)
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
