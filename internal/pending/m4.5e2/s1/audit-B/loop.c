// audit B probe: loops that step pointers
#include <cerastes.h>
#include <stddef.h>

int l1_no_relation(void)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += *q;
    q++;
    i++;
  }
  return s;
}

int l2_off_by_one(void)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && q == &a[i])
  CERASTES_DECREASES(4 - i)
  while (i <= 3) {
    s += *q;
    q++;
    i++;
  }
  return s;
}

int l3_ok(void)
    CERASTES_ENSURES(r, r == 6)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && q == &a[i] && s == (i >= 1 ? 1 : 0) + (i >= 2 ? 2 : 0) + (i >= 3 ? 3 : 0))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += *q;
    q++;
    i++;
  }
  return s;
}

int l4_wrong_sum(void)
    CERASTES_ENSURES(r, r == 7)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && q == &a[i] && s == (i >= 1 ? 1 : 0) + (i >= 2 ? 2 : 0) + (i >= 3 ? 3 : 0))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += *q;
    q++;
    i++;
  }
  return s;
}

int l5_param_walk(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  int c = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (*p == 0) {
      c++;
    }
    p++;
    i++;
  }
  return c;
}

int l6_param_walk_past(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  int c = 0;
  CERASTES_INVARIANT(0 <= i && i <= n + 1)
  CERASTES_DECREASES(n + 1 - i)
  while (i <= n) {
    if (*p == 0) {
      c++;
    }
    p++;
    i++;
  }
  return c;
}

int l7_param_step_after_loop(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2 && p[0] == 5 && p[1] == 6)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 5)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i++;
  }
  p++;
  return *p;
}
