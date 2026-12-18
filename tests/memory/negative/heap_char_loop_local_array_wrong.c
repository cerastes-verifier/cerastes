// expect: error check @ L41
// mode: c23, c++20
// twin: tests/memory/heap_char_loop_local_array.c
// Pins: 0075 item 16 (f): the walk zeroes every byte of the local array, so the claim that `a[3]` is 1 after it fails at the check, one error (the wrong-value twin of heap_char_loop_local_array.c)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `check` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool zero_at(int k, const char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}

int heap_part(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 4 || r == -1)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[0] = 4;
  int w = p[0];
  free(p);
  return w;
}

int walk_local(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[4] = {1, 1, 1, 1};
  char *q = a;
  int i = 0;
  CERASTES_INVARIANT(q == a + i && 0 <= i && i <= 4 && cerastes_forall(zero_at, a, i))
  CERASTES_DECREASES(4 - i)
  for (; i < 4; i++, q++) {
    *q = 0;
  }
  int v = a[3];
  CERASTES_CHECK(v == 1);  // <- here
  return v;
}
