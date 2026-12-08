// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 'Loops' (Audit CL B1): a loop whose ONLY list statement is a hand-over: `consume(m)` in `f`'s loop hands the list over a bare variable `m` (NULL here, so the null instance) to a callee whose `requires` is the list instance `n == NULL || cerastes_owns_block(n)`; the loop is a predicate loop because it holds that hand-over (a call, not a loop over the list), so the entry and the back edge fold on demand over the variable and the exit leaves nothing held; the hand-over over a bare variable stays accepted inside a loop (the fold on demand over a loaded leaf is the refused form: negative/own_list_reject_loop_site_handover.c)
// Pre-registered from record 0071 item 8 and the Audit CL B1 probe (c1_consume_null.c verified), before any run in the tests tree; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void consume(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void f(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct node *m = NULL;
    consume(m);
    i++;
  }
}
