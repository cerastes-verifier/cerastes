// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 8 and 9 at a loop's entry (the listed limit "more than one node open at a hand-over is `permission` until a written `fold` closes it"): `n->next` opens `n`, `m->value` opens `m`, the written `CERASTES_FOLD(cerastes_owns_block(m))` closes `m` over the list `m->next` owns, so the entry's fold on demand closes `n` one node deep over `m`'s list (a `m == NULL` path has the null instance below `n`)
// Pre-registered from record 0071 items 8 and 9, before any run; verifies in both modes once Part C lands (UNSURE: S58 (a)'s `s58_a_two_nodes_fold.vpr` is the call/return shape, not a loop's entry)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int nodes_second_then_dispose(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  struct node *m = n->next;
  int v = 0;
  if (m != NULL) {
    v = m->value;
    CERASTES_FOLD(cerastes_owns_block(m));
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  return v;
}

