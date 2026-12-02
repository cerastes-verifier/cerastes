// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6: a loop that walks a local array with a pointer stepped each iteration and q == &a[i] in its invariant (the equality form: it needs no new fact; record item 13's walking pointers whose invariant is an ordering are open with the owner), reading nothing, and writing through it while i < n; the pointer ends one past the last element when n == 3
// Pre-registered from record 0065 item 6, before any run: verifies
#include <cerastes.h>

int walk(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, r == n)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(q == &a[i])
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q++;
    i += 1;
  }
  CERASTES_CHECK(q == &a[n]);
  return i;
}

int fill_ok(int n)
    CERASTES_REQUIRES(0 <= n && n <= 2)
    CERASTES_ENSURES(r, r == n)
{
  int a[2] = {1, 2};
  int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(q == &a[i])
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *q = 7;
    q++;
    i += 1;
  }
  return i;
}
