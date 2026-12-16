// expect: rejected cerastes-unsupported_annotation @ L18
// mode: c23, c++20
// twin: tests/memory/char_forall_copy_loop.c
// Pins: Audit A's should-fix 1 (isolates the F1 predicate): ONE conversion over the later class's read, the explicit narrowing (int)b[k] of a long (no cast of a cast); the refusal stays (record 0075 item 1: a conversion that is not value-preserving over a later class's read, in a loop invariant; question 261): unsupported_annotation at the forall
// Pre-registered from record 0075 item 1's exception F1 (Part A), before any run: rejected cerastes-unsupported_annotation at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_il(int k, const int *a, const long *b, int n)
{
  return !(0 <= k && k < n) || a[k] == (int)b[k];
}

void copy(int *dst, const long *src, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same_il, dst, src, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}
