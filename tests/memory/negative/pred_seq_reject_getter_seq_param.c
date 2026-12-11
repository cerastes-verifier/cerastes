// expect: rejected cerastes-sequence @ L24
// mode: c23, c++20
// twin: tests/memory/pred_seq_getter_list.c
// Pins: 0074 item 8 (home M8, S-B1): a getter's parameter is the pointer of its instance; a second parameter, of sequence type, is refused
// Pre-registered from record 0074 (Part B), before any run: one rejection: `sequence` at the getter's line (edg-backend report 2, S-B1)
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

CERASTES_PURE cerastes_seq(int) with_param(struct node *n, cerastes_seq(int) s)  // <- here
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), s);
}
