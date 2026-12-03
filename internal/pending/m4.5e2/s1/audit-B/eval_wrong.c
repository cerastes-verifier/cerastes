// audit B probe: where an update is (not) evaluated; each function claims the true value (each should fail its postcondition)
#include <cerastes.h>
#include <stddef.h>

int e1_sizeof(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  size_t s = sizeof(p++);
  (void)s;
  return *p;
}

int e2_generic(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int k = _Generic(p++, int *: 1, default: 0);
  (void)k;
  return *p;
}

int e3_and(int f)
    CERASTES_REQUIRES(f == 0 || f == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  if (f && p++) {
  }
  return *p;
}

int e4_cond(int f)
    CERASTES_REQUIRES(f == 0 || f == 1)
    CERASTES_ENSURES(r, r == (f ? 22 : 23))
{
  int a[3] = {1, 2, 3};
  int *p = &a[1];
  int *q = f ? p++ : p--;
  return *q * 10 + (f ? *p : *p + 2);
}

int e5_while_cond(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[4] = {1, 1, 0, 9};
  int *p = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && p == &a[i])
  CERASTES_DECREASES(3 - i)
  while (*p++ != 0) {
    i++;
  }
  return (int)(p - a);
}
