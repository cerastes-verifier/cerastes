// expect: error function-type @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_plain.c
// Pins: record 0076 item 5: an implementer that needs more than the plain type gives (a value `requires`): `function-type` at the conversion
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int use(void)
{
  int (*p)(int) = pos;  // <- here
  return p(1);
}
