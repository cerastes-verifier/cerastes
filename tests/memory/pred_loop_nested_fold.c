// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 item 11 (a `fold` in a nested loop: an outer loop that holds a `fold` or an `unfold` anywhere inside it, nested loops included, is a predicate loop, and so is the inner one): the inner loop folds, unfolds and frees a cell per iteration; no pointer is declared outside either loop
// Pre-registered from record 0070 item 11, before any run; verifies in both modes: both loops are predicate loops with no instance in their invariants, both leak rows hold at each back edge
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void churn2(int n, int m)
    CERASTES_REQUIRES(0 <= n && 0 <= m)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= m)
    CERASTES_DECREASES(m - j)
    while (j < m) {
      struct cell *c = (struct cell *)malloc(sizeof(struct cell));
      if (c == NULL) {
        abort();
      }
      c->x = j;
      CERASTES_FOLD(cell(c));
      CERASTES_UNFOLD(cell(c));
      free(c);
      j++;
    }
    i++;
  }
}

int main(void)
{
  churn2(2, 3);
  return 0;
}
