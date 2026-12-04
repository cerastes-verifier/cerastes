// audit C-d item 1: control for x15a_inv.c: the same callee and invariant with bare arguments (expected: verified)
#include <cerastes.h>
CERASTES_PURE bool gidx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b]; }
CERASTES_PURE int mi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gidx, a, b, n)) { return a[0]; }
int f(void) { int a[3] = {5, 6, 7}; int b[2] = {5, 5}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && mi(a, b, 3) == 5) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0] + b[0]; }
int g(void) { int a[3] = {5, 6, 7}; int b[2] = {5, 6}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && mi(a, b, 3) == 5) /*W: a != b, so b[0] = 5 is read: right; made wrong by b[0] below*/ CERASTES_DECREASES(3 - i) while (i < 3) { b[0] = 6; i++; }
  return a[0] + b[0]; }
