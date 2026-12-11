// expect: rejected cerastes-sequence @ L26
// mode: c23, c++20
// twin: tests/memory/pred_seq_getter_list.c
// Pins: 0074 item 8 (home M8, S-B3): a sequence-valued getter's contract holds its instance and nothing else (the element range is proved from the predicate); a written `ensures` over its sequence result is refused
// Pre-registered from record 0074 (Part B), before any run: one rejection: `sequence` at the `ensures` clause (edg-backend report 2, S-B3)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PURE cerastes_seq(int) bad_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, cerastes_seq_len(r) < 5)  // <- here
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : bad_values(n->next));
}
