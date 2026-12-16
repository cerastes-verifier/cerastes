// expect: error precondition @ L25
// mode: c23, c++20
// twin: tests/memory/char_forall_two_ranges.c
// Pins: 0061 item 6: the caller's two arrays differ at index 1, so the callee's requires cerastes_forall(same_at, a, b, n) fails at the call
// Pre-registered from record 0075 item 1 (Part A), before any run: precondition at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_at_c(int i, const char *a, const char *b, int n)
{
  return !(0 <= i && i < n) || a[i] == b[i];
}

int diff_c(const char *a, const char *b, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && n > 0 && cerastes_forall(same_at_c, a, b, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && r == 0)
{
  return a[n - 1] - b[n - 1];
}

int caller_c(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[3] = {1, 2, 3};
  char b[3] = {1, 9, 3};
  return diff_c(a, b, 3);  // <- here
}
