// expect: error check @ L39
// mode: c23, c++20
// twin: tests/memory/heap_char_borrow_range.c
// Pins: 0075 item 16 (b): the callee leaves `q[n - 1] == 9`, so the caller's claim that the slot holds 8 after the call fails at the check, one error (the wrong-value twin of heap_char_borrow_range.c)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `check` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool zero_at(int k, const char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}

void bump(char *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(q, n) && q[n - 1] == 9)
{
  q[n - 1] = 9;
}

int borrow_then_free(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 9 || r == -1)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(zero_at, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i = i + 1;
  }
  bump(p, n);
  int v = p[n - 1];
  CERASTES_CHECK(v == 8);  // <- here
  free(p);
  return v;
}
