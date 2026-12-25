// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/own_block_site_result_list.c
// Pins: 0071 item 6 (question 1421): a holder and its first node, which is the result, the holder first
// Written from Audit E's program p/b2_holder_first_result.c (S14 session 2), which ran on the frozen build e1 before this file's first run; the line is that of the `return`, set after the first run on e2
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct node *f(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(q, cerastes_owns_block(s) && q != NULL && cerastes_owns_block(q))
{
  return s->head;
}
