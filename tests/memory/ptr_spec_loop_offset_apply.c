// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10 (audit round C-c, T2; the auditor's note N2: ONE application per invariant, two over one local array do not finish in 300 s): a READING `pure` application at an offset in a LOOP INVARIANT: `first(a + 1, 3)` over a local array, `lastof(a + 1, 3)` over an array whose cell 0 is uninitialized (the flag rows are the interval's), `first(p + 1, n - 1)` over a parameter's owned range while the body writes `p[0]` (below the interval). (A callee with a quantified clause at `a + 1`, `firstnn(a + 1, 3)`, was the fourth function; since question 543 it is rejected at the application: negative/ptr_spec_reject_apply_quantified_callee.c)
// Pre-registered from the auditor's probes of round C-c, before any run in this file: verifies (probes b3o_n_ok1, b3s_n_uninit_ok, b3s_p_write0_ok, three of the four functions; the fourth moved to the rejection pin: verified in both modes; about 8 to 10 s each)
#include <cerastes.h>

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[0];
}

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int local_first(void)
{
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && first(a + 1, 3) == 2)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}

int local_uninit_below(void)
{
  int a[4];
  int i = 0;
  a[1] = 2;
  a[2] = 3;
  a[3] = 4;
  CERASTES_INVARIANT(0 <= i && i <= 3 && lastof(a + 1, 3) == 4)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[1];
}

int param_write_below(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && p[1] == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && first(p + 1, n - 1) == 3)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[0] = 4;
    i++;
  }
  return 0;
}
