// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b) with 0065 item 17 ("A borrow of the block is no new rule", heap_array_borrow.c for `char`): a filled `malloc(n)` block lent to a callee that requires and ensures `cerastes_owns_range(q, n)`, and to one that reads it (`cerastes_reads_range`); the token stays with the caller, who reads the slot the first callee wrote and frees the whole block
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: (a) the fill loop's quantified invariant giving every slot a value so that the plain range parameters are accepted at the calls, (b) `reads_range` of a block that the caller still owns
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

int look(const char *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(q, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(q, n))
{
  (void)n;
  return q[0];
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
  int seen = look(p, n);
  (void)seen;
  int v = p[n - 1];
  free(p);
  return v;
}
