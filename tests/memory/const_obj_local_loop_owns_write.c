// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2, the ways out of its listed limit (`const_obj_limit_loop_reads_write{,_guard}.c`): the same loops with
// `cerastes_owns(*c)`, and with the two objects `c` can be at named beside `cerastes_reads(*c)`; the `const` local keeps its value
#include <cerastes.h>
#include <stddef.h>

int two_owns(int n)
    CERASTES_REQUIRES(0 <= n && n <= 8)
    CERASTES_ENSURES(r, r == 2)
{
  const int k = 2;
  const int *kp = &k;
  int x = 1;
  int y = 1;
  int *c = &x;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns(*c))
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    *c = i;
    c = &y;
  }
  x = 3;
  return *kp;
}

int two_named(int n)
    CERASTES_REQUIRES(0 <= n && n <= 8)
    CERASTES_ENSURES(r, r == 2)
{
  const int k = 2;
  const int *kp = &k;
  int x = 1;
  int y = 1;
  int *c = &x;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_reads(*c) && (c == &x || c == &y))
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    *c = i;
    c = &y;
  }
  x = 3;
  return *kp;
}

int two_owns_guard(int n)
    CERASTES_REQUIRES(0 <= n && n <= 8)
    CERASTES_ENSURES(r, r == 2)
{
  const int k = 2;
  const int *kp = &k;
  int x = 1;
  int y = 1;
  int *c = &x;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns(*c))
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    if (c != kp) {
      *c = i;
    }
    c = &y;
  }
  x = 3;
  return *kp;
}

int two_named_guard(int n)
    CERASTES_REQUIRES(0 <= n && n <= 8)
    CERASTES_ENSURES(r, r == 2)
{
  const int k = 2;
  const int *kp = &k;
  int x = 1;
  int y = 1;
  int *c = &x;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_reads(*c) && (c == &x || c == &y))
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    if (c != kp) {
      *c = i;
    }
    c = &y;
  }
  x = 3;
  return *kp;
}
