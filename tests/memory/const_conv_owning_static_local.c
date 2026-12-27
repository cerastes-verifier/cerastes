// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/reject_owning_static_local_const.c`: `owning` on a `static` local pointer to `const`
#include <cerastes.h>
#include <stdlib.h>

int f(void)
{
  CERASTES_OWNING static const int *s = NULL;
  return s == NULL;
}
