// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c23, c++20
// twin: tests/memory/const_obj_local_struct.c
// Pins: a `const` structure local with a `ref_to_uninit` member stays refused
// Pre-registered from record 0078 items 2 and 3 (objects still refused) and Audit L S2, before any run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int *p CERASTES_REF_TO_UNINIT;
  int n;
};

int f(void)
{
  const struct S m = {NULL, 0};  // <- here
  return m.n;
}
