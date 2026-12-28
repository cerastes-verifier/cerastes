// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 2 and 4 (F1b): a member read under a binder in a check and in a loop invariant over a parameter's range (the two functions that session 2 pinned as refused in negative/forall_struct_reject_code.c)
// Pre-registered from record 0082 item 1 and question 1980, before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

void in_check(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
{
  (void)p;
  (void)n;
  CERASTES_CHECK(cerastes_forall(x_pos, p, n));
}

void in_loop(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n && cerastes_forall(x_pos, p, n))
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_pos, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
