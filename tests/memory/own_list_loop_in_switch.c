// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: Audit B's loop note (auditor-report-B-1, section 7: a `while` with a `switch` inside was refused naming Part C; the converse is the il-analyst's 'not examined') and 0071 items 8 and 10: a list loop inside a `switch` case (the attributes stand in the case's block) and the hand-over `nodes_dispose(n)` in the `default`: both paths dispose the list
// Pre-registered from record 0071 items 8 and 10, before any run; verifies in both modes once Part C lands (UNSURE: the loop's entry and exit inside a switch's CFG; the switch's `break` after the block)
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
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void dispose_by(struct node *n, int c)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  switch (c) {
    case 1:
      {
        CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
        while (n != NULL) {
          struct node *next = n->next;
          free(n);
          n = next;
        }
      }
      break;
    default:
      nodes_dispose(n);
      break;
  }
}
