// expect: rejected cerastes-uninit_unmarked @ L16
// c-only: C++ requires an initializer of a `const` object
// verify-options: --strict-init
// twin: tests/memory/const_obj_local_struct.c
// Pins: under `--strict-init` a `const` structure without an initializer and without `CERASTES_UNINIT` is rejected, as a mutable one
// Pre-registered from record 0078 items 2 and 3 (objects still refused) and Audit L S2, before any run
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int f(void)
{
  const struct S s;  // <- here
  (void)&s;
  return 0;
}
