// expect: error precondition @ L24
// mode: c23, c++20
// twin: tests/memory/ptr_spec_forall_two_args_one_root.c
// Pins: 0065 item 10 (S52 (e)): `{1, 3, 2}` is not sorted: element 1 (3) is above element 2 (2), the second class's slot 0 shifted by one; the call's precondition fails ONLY when the tie reads the second argument's offset (dropped, the second class compares a[i] with a[i] and a false call verifies: the spike's mutant)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one precondition at the call
#include <cerastes.h>

CERASTES_PURE bool nondec(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}

int f01(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(nondec, p, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[0] <= p[1] ? 1 : 0;
}

int use_unsorted(void)
{
  int a[3] = {1, 3, 2};
  return f01(a, 3);  // <- here
}
