// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: F18 (iii-a) and (iii-d) (question 2209): a pointer local that the loop reassigns, then read through: after the assignment in the body (`*pk`, `pk[i]`), and before it, where the invariant says where `pk` points
// Pre-registered (M4.8 session 2) from the outcomes of the probes internal/pending/s20/f18/f18_iii_a.c and f18_iii_d.c on this session's build, both modes, before this file's first run: verifies
#include <cerastes.h>

int reassigned_then_read(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *pk = a;
  int i = 0;
  int last = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && last == i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    pk = &a[0];
    CERASTES_CHECK(*pk == 1);
    last = pk[i];
    i++;
  }
  return last;
}

int read_before_reassigned(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *pk = a;
  int i = 0;
  int last = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && last == i && pk == &a[0])
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    CERASTES_CHECK(*pk == 1);
    last = pk[i];
    pk = &a[0];
    i++;
  }
  return last;
}
