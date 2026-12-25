// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/reject_owning_const_local.c`: `owning` on a local of pointer-to-`const` type
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  CERASTES_OWNING const int *p = NULL;
  return p == NULL ? 0 : 1;
}
