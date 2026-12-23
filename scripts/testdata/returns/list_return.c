// Source of list_return.vpr(+.map), a lint fixture of ReturnLandingTests (record 0038, Amended by S12, item 9a): a `return` inside a loop of a function whose `ensures` hands back a list (the fold on demand and the leak ghost land).
// The text is the emitter's own (record 0038, Amended by S12; `cerastes verify --std=c23 --keep-vpr` of this file from the repository root, run by the build of S12's lowering),
// copied unedited.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void spin(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      return;
    }
    i += 1;
  }
}
