// expect: error out-of-bounds @ L33
// mode: c23, c++20
// twin: tests/memory/heap_char_calloc_reads_zero.c
// Pins: 0075 item 16 (d) (the off-by-one twin of heap_char_calloc_reads_zero.c): the loop runs one step too far (`j <= n`, the invariant widened to `j <= n + 1`), so the last read is `p[n]`, one past the block of `n` slots: `out-of-bounds` at the read, one error; the zero row ranges over `[0, n)` only
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `out-of-bounds` at the marked line, one error; Corrected after the first run (question 160): the C++ run printed front-end warning #550-D (`v` set but never used, `(void)v` does not count as a use) so the read goes to `last`, which the function returns (its `ensures` is `r <= 127`, true for any char); the second run reported a `postcondition` at the return (the loop havocs `last`), so the invariant bounds `last` to the char range; the expect line is unchanged
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool is_zero_c(int k, const char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}

CERASTES_PURE bool is_zero_u(int k, const unsigned char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}

int read_all_c(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r <= 127)
{
  char *p = (char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  int j = 0;
  int last = 0;
  CERASTES_INVARIANT(0 <= j && j <= n + 1 && -128 <= last && last <= 127 && cerastes_forall(is_zero_c, p, n))
  CERASTES_DECREASES(n + 1 - j)
  while (j <= n) {
    last = p[j];  // <- here
    j++;
  }
  free(p);
  return last;
}
