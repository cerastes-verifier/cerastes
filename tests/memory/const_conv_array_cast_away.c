// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/const_array_reject_cast_away_c.c`: a `static const` array read through `(int *)K`
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f(void)
{
  int *p = (int *)K;
  return p[0];
}
