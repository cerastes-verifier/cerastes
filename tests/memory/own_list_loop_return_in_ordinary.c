// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `return` inside an ordinary loop that does not carry what the `ensures` hands back (the site over the list holder `s`): the return's end rows stand after the loop, where the site is held again (was the pinned false alarm of 0071 'Listed limits', D4)
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, flips F1 to F3, answer 1102), before the lowering changes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_probe(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= 3)
{
  (void)s;
  int i = 0;
  int found = 0;
  CERASTES_INVARIANT(0 <= i && i <= 10 && 0 <= found && found <= 3)
  CERASTES_DECREASES(10 - i)
  while (i < 10) {
    if (i == 3) {
      return found;
    }
    i++;
  }
  return found;
}
