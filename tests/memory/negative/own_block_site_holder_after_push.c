// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/own_deep_call_site_beside.c
// Pins: 0071 item 6 (question 1421): a node pushed onto a holder, both promised: the holder holds the node
// Written from Audit E's program p/b2_push_both.c (S14 session 2), which ran on the frozen build e1 before this file's first run; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void f(struct stack *s, struct node *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && q != NULL && cerastes_owns_block(q) && q->next == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && q != NULL && cerastes_owns_block(q))
{
  q->next = s->head;
  s->head = q;
  CERASTES_FOLD(cerastes_owns_block(q));
}
