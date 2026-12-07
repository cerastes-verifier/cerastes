// expect: error leak @ L41
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 12 (the leak rows of a unit with two block sites): a function that keeps a stack and a node as its two sites, makes a one-node stack and frees its header: the node's list is left behind with no block of its own, so the list row of the unit (its two-site form) reports the single `leak` at the closing brace
// Pre-registered from the null fold's change (il-analyst report 9; probes build/m4.5f4/s1/fa/diag/A.c, As.c, B.c), before any run on the rebuilt binary and report 9 section 3; one error: `leak` at the closing brace (the list row; UNSURE: `free(t)` may instead be refused or report a second row)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *make_one(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head != NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = value;
  s->head = n;
  return s;
}

void keep_both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && cerastes_owns_block(n) && n->next == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n))
{
  struct stack *t = make_one(1);
  free(t);
}  // <- here
