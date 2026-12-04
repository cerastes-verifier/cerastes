// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10 (audit round C-c, T2): a reading `pure` application at an offset in a `check`, the positives of every row: `first(a + 1, 3)`, `lastof(a + 1, 3)` and `first(&a[3], 1)` over a local array (the read class's interval moves with the offset), an array whose cell 0 is UNINITIALIZED (the flag row is the interval's), a pointer parameter whose range is held at `p + 1` (`first(p + 1, 2)`, `lastof(p + 1, 2)`, `first(p + 2, 1)`), and a pointer LOCAL `q = a + 1` offset again (`first(q + 1, 2)`, `lastof(q + 1, 2)`)
// Pre-registered from the auditor's probe b2_apply_check of round C-c, before any run in this file: verifies (its functions n_ok, n_u_ok, p_ok and p_local: verified in both modes)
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

int on_array(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(first(a + 1, 3) == 2);
  CERASTES_CHECK(lastof(a + 1, 3) == 4);
  CERASTES_CHECK(first(&a[3], 1) == 4);
  return a[0];
}

int uninit_below(void)
{
  int a[4];
  a[1] = 2;
  a[2] = 3;
  a[3] = 4;
  CERASTES_CHECK(lastof(a + 1, 3) == 4);
  return a[1];
}

int on_parameter(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{
  CERASTES_CHECK(first(p + 1, 2) == 5);
  CERASTES_CHECK(lastof(p + 1, 2) == 6);
  CERASTES_CHECK(first(p + 2, 1) == 6);
  (void)p;
  return 0;
}

int on_local_pointer(void)
{
  int a[4] = {1, 2, 3, 4};
  int *q = a + 1;
  CERASTES_CHECK(first(q + 1, 2) == 3);
  CERASTES_CHECK(lastof(q + 1, 2) == 4);
  *q = 0;
  return a[0];
}
