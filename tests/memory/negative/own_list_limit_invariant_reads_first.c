// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 listed limit "a contract or invariant read inside a list it holds" (Audit D SF3, home M8): a CORRECT program that is reported (`n->value == n->value` is true whenever `n` is non-null): the loop invariant reads the FIRST node's `value` beside the list instance `n == NULL || cerastes_owns_block(n)`, but the loop holds the list closed, not `n`'s cells: `permission` at the invariant ("this loop invariant reads `n->value`, which this loop does not hold"); the same read in the loop body is fine (the unfold is inserted)
// Pre-registered from Audit D's probe p/c2_inv_reads_first.c (permission at the invariant), before any run in the suite; one error: `permission` at the invariant clause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(n == NULL || n->value == n->value)  // <- here
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
