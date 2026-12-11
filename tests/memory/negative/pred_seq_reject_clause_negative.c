// expect: rejected cerastes-sequence @ L28
// mode: c23, c++20
// twin: tests/memory/pred_seq_clause_len.c
// Pins: 0074 item 3 and the plan's section 1 (home M8, S-B4): the length against a negative constant (not a `size_t`) in a predicate's value clause is refused (a clause holds no operation with an obligation: 0070 item 1); once, at the predicate's line
// Pre-registered from record 0074 (Part B), before any run: one rejection: `sequence` at the predicate's definition line (edg-backend report 2, S-B4: a value clause that holds a sequence form it may not hold)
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

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cerastes_seq_len(node_values(n->next)) < -1);
}

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  (void)n;
}
