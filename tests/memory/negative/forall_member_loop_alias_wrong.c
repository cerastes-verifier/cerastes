// expect: error invariant-entry @ L24
// mode: c23, c++20
// twin: tests/memory/forall_member_code.c
// Pins: 0082 item 11 (F2), the carrier of a member array's part inside the quantifier of a pointer that points into it, in a loop invariant: the lint does not judge a narrowed test of the member's place there, which would read the dummy for the -1 that the array holds
// Pre-registered from record 0082 item 6 (F2), before the run
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int through_pointer(void)
{
  struct table s = {4, {1, -1, 3, 4}};
  [[maybe_unused]] const int *p = s.val;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(nonneg, p, 4)) // <- loop
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  return s.len;
}
