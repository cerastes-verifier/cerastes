// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 6, 8 and 9: a reader two nodes deep: `n->next` opens `n`, `m->value` opens `m` (each by an inserted `unfold`); the written `CERASTES_FOLD(cerastes_owns_block(m))` closes `m` over the list `m->next` owns, and the return's fold on demand then closes `n` one node deep over `m`'s list (a `m == NULL` path returns with the null instance below `n`)
// Pre-registered from record 0071 items 6, 8 and 9, before any run; verifies in both modes once Part B builds items 6 and 9
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_second(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  int v = m->value;
  CERASTES_FOLD(cerastes_owns_block(m));
  return v;
}
