// expect: error function-type @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_implicit_atoms.c
// Pins: record 0076 item 5, 7: an implementer with a `static` local and a value `requires`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int counted(int i)
    CERASTES_REQUIRES(i > 0)
{
  static int n = 0;
  if (n < 100) {
    n = n + 1;
  }
  return i < n ? i : n;
}

int use(void)
{
  int (*p)(int) = counted;  // <- here
  return p(1);
}
