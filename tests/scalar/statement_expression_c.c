// expect: verified
// expect: native-ok
// mode: c23
// c-only: a statement expression under `sizeof` is GNU C; C++ refuses it
// Pins: record 0020, question 1611 does not concern C: the statement expression under `sizeof` keeps its outcome
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(({ int q = 3; q; }));
  return n;
}
