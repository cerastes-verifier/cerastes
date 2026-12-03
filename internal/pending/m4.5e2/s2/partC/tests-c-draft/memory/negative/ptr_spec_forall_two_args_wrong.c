// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_spec_forall_two_args_one_root.c
// Pins: 0065 item 10 (S52 (e)): the array is sorted (nondecreasing) so `p[1] <= p[0]` is not implied (equal elements make it true, a rise makes it false): the claim `r == 1` fails
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one postcondition at the return
#include <cerastes.h>

CERASTES_PURE bool nondec(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}

int wrong(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(nondec, p, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[1] <= p[0] ? 1 : 0;  // <- here
}
