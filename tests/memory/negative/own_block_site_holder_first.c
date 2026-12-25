// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/own_deep_call_site_beside.c
// Pins: 0071 item 6 (question 1421): a holder and its own first node as two sites, the holder first
// Written from Audit E's program p/b2_holder_first.c (S14 session 2), which ran on the frozen build e1 before this file's first run; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void f([[maybe_unused]] struct stack *s, [[maybe_unused]] struct node *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == q && q != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && q != NULL && cerastes_owns_block(q))
{
}
