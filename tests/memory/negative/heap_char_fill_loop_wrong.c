// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/heap_char_fill_loop.c
// Pins: 0075 item 16 (b) (the wrong-value twin of heap_char_fill_loop.c): the loop's invariant says every slot is 7, so the claim that `p[n - 1]` is 8 after the loop fails at the check, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `check` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool is_seven_c(int k, const char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 7;
}

int fill_c(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 7)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_seven_c, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 7;
    i++;
  }
  int v = p[n - 1];
  CERASTES_CHECK(v == 8);  // <- here
  free(p);
  return v;
}
