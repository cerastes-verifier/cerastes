// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3, "Sums" (and record 0075 item 11 (e)): a branch that equates two distinct declared objects adds their const shares to `write` at one receiver, so the store in it verifies; no conforming execution reaches the branch
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  const int a = 1;
  const int b = 2;
  const int *p = &a;
  const int *q = &b;
  // no conforming execution takes this branch: `a` and `b` are two objects
  if (p == q) {
    *(int *)p = 5;
  }
  return a;
}
