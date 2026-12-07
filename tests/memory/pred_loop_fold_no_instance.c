// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 item 11 (a loop that holds a `fold` and an `unfold` and has NO instance in its invariant is a predicate loop; every pointer it uses is declared inside it): each iteration allocates a cell, folds `cell(c)`, unfolds it and frees it; both leak rows stand at the back edge (exemption `false`) and hold
// Pre-registered from record 0070 item 11, before any run; verifies in both modes: `c` is declared in the body, so there is no variable to refuse; the token and the instance are consumed in the iteration
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void churn(int n)
    CERASTES_REQUIRES(0 <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct cell *c = (struct cell *)malloc(sizeof(struct cell));
    if (c == NULL) {
      abort();
    }
    c->x = i;
    CERASTES_FOLD(cell(c));
    CERASTES_UNFOLD(cell(c));
    free(c);
    i++;
  }
}

int main(void)
{
  churn(3);
  return 0;
}
