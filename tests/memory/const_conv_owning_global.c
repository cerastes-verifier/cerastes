// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/reject_owning_global_const.c`: `owning` on a global pointer to `const`
#include <cerastes.h>
#include <stdlib.h>

CERASTES_OWNING const int *g = NULL;

int main(void)
{
  return 0;
}
